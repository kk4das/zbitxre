// SPDX-License-Identifier: GPL-3.0-or-later
//
// hamqth.c — stations looked up on HamQTH.com, for those who have no account at
// QRZ.com, as KK4DAS asked on 2 January 2027. HamQTH is free to all who register.
//
// THE KEY
//
// HamQTH has two ways to ask it. The older takes the user's name and password, in
// the address asked for. This is the newer, version 2, with a key that the user
// makes for the radio in his account there, under "Apps and API keys". It begins
// with hqk_, does not run out, and can be taken back there without a new password.
// So there is no login to do first, and no password is ever typed here.
//
// It is kept in a file of its own, ~/.config/zbitx/hamqth.ini:
//
//     [hamqth]
//     key=hqk_...
//
// written as QRZ's is, qrz_settings.c, so that the owner's account alone can read
// it. It is never printed, or sent to the radio. What does not look like a key is
// not taken, so that something else that was copied is not sent to HamQTH.
//
// HOW IT IS ASKED
//
// By curl, as QRZ is, and qrz.c says why. The key is given to curl on its standard
// input, where no other program can read it. curl does not go where an answer
// sends it on to, so the key reaches no other place.
//
// The answers are told apart by HTTP's number, which curl writes after the answer:
//
//     200  the station, in XML
//     401  the key is not good, or no more
//     404  HamQTH does not know the callsign
//     422  it is no callsign to HamQTH, which comes to the same
//
// A 404 is also what any web server says of a page that is not there. So 404 and
// 422 are believed only if the answer has the number in it as HamQTH writes it;
// else, should HamQTH move its pages, every station would seem unknown.
//
// A key that was refused is not tried again until there is another. What is told
// to whoever asked is as for QRZ, enum qrz_result.

#include <errno.h>
#include <gio/gio.h>
#include <glib/gstdio.h>
#include <stdlib.h>
#include <string.h>

#include "hamqth.h"
#include "hamqth_answer.h"
#include "private_file.h"

#define ADDRESS "https://www.hamqth.com/api/v2/callbook/"
// the name is for HamQTH's count of who asks
#define ASKING_FOR "?format=xml&app=zbitxre"
#define CONNECTS_WITHIN_S "10"
#define ANSWERS_WITHIN_S "20"
#define LARGEST_ANSWER "262144"
#define GROUP "hamqth"
#define KEY "key"
#define KEY_BEGINS "hqk_"
#define ONLY_THE_OWNERS_FOLDER 0700
#define SAID_ROOM 192
#define FOUND 200
#define KEY_REFUSED 401
#define NOT_KNOWN 404
#define NO_CALLSIGN 422
#define TOO_OFTEN 429

struct asked {
	char callsign[QRZ_CALL_ROOM];
	qrz_done_fn done;
	void *data;
	int key_number;
};

static char *path;
static char key[HAMQTH_KEY_ROOM];
// counts the keys, so that an answer to the one before is told from this one's
static int key_number;
static int is_key_refused;

static void ask(struct asked *asked);

/* the key */

int hamqth_is_key(const char *text) {
	size_t length = strlen(text);
	size_t i;

	if (!g_str_has_prefix(text, KEY_BEGINS) || length == strlen(KEY_BEGINS)
			|| length >= HAMQTH_KEY_ROOM)
		return 0;
	for (i = 0; i < length; i++) {
		if (!g_ascii_isalnum(text[i]) && text[i] != '_' && text[i] != '-')
			return 0;
	}
	return 1;
}

static void begin_with_key(const char *text) {
	g_strlcpy(key, text, sizeof(key));
	key_number++;
	is_key_refused = 0;
}

void hamqth_begin(const char *settings_path) {
	GKeyFile *file = g_key_file_new();
	char *text = NULL;

	g_free(path);
	path = g_strdup(settings_path);
	begin_with_key("");
	if (g_key_file_load_from_file(file, path, G_KEY_FILE_NONE, NULL))
		text = g_key_file_get_string(file, GROUP, KEY, NULL);
	if (text != NULL && hamqth_is_key(text))
		begin_with_key(text);
	g_free(text);
	g_key_file_free(file);
}

int hamqth_has_key(void) {
	return key[0] != 0;
}

// the key is used from now on; whether it could be kept as well
int hamqth_set_key(const char *text) {
	GKeyFile *file = g_key_file_new();
	char *folder = g_path_get_dirname(path);
	char *lines;
	gsize length;
	int is_saved;

	begin_with_key(text);
	g_key_file_set_string(file, GROUP, KEY, key);
	lines = g_key_file_to_data(file, &length, NULL);
	g_mkdir_with_parents(folder, ONLY_THE_OWNERS_FOLDER);
	is_saved = private_file_save(path, lines, length);
	g_free(lines);
	g_free(folder);
	g_key_file_free(file);
	return is_saved;
}

// whether there is now no file
int hamqth_forget_key(void) {
	memset(key, 0, sizeof(key));
	begin_with_key("");
	return g_unlink(path) == 0 || errno == ENOENT;
}

/* the answer is given to whoever asked */

static void finish(struct asked *asked, enum qrz_result result,
		const struct qrz_answer *answer, const char *said) {
	asked->done(result, answer, said, asked->data);
	g_free(asked);
}

static int is_hamqths_own(const char *text, int number) {
	char *wanted = g_strdup_printf("\"status\":%d", number);
	int is_so = strstr(text, wanted) != NULL;

	g_free(wanted);
	return is_so;
}

static void take_answer(struct asked *asked, const char *text, int number) {
	struct qrz_answer answer;
	char said[SAID_ROOM];

	memset(&answer, 0, sizeof(answer));
	if (number == FOUND && hamqth_answer_read(text, (long)strlen(text), &answer)) {
		finish(asked, QRZ_FOUND, &answer, "");
		return;
	}
	if ((number == NOT_KNOWN || number == NO_CALLSIGN) && is_hamqths_own(text, number)) {
		g_snprintf(said, sizeof(said), "HamQTH does not know %s", asked->callsign);
		finish(asked, QRZ_NOT_FOUND, &answer, said);
		return;
	}
	if (number == KEY_REFUSED) {
		is_key_refused = 1;
		finish(asked, QRZ_REFUSED, &answer,
			"HamQTH refused the key. Make a new one in your account there");
		return;
	}
	g_snprintf(said, sizeof(said), "HamQTH gave an error, number %d", number);
	if (number == FOUND)
		g_strlcpy(said, "HamQTH's answer could not be read", sizeof(said));
	else if (number == TOO_OFTEN)
		g_strlcpy(said, "HamQTH was asked too often, and wants a rest", sizeof(said));
	finish(asked, QRZ_FAILED, &answer, said);
}

/* curl */

static void on_curl_done(GObject *source, GAsyncResult *result, gpointer data) {
	GSubprocess *curl = G_SUBPROCESS(source);
	struct asked *asked = data;
	struct qrz_answer none;
	GBytes *out = NULL;
	char *text = NULL;
	char *number = NULL;
	int is_answered;

	memset(&none, 0, sizeof(none));
	is_answered = g_subprocess_communicate_finish(curl, result, &out, NULL, NULL)
		&& g_subprocess_get_successful(curl) && out != NULL;
	if (is_answered) {
		text = g_strndup(g_bytes_get_data(out, NULL), g_bytes_get_size(out));
		number = strrchr(text, '\n');
	}
	if (asked->key_number != key_number) {
		// the key was changed while it was asked
		ask(asked);
	} else if (number == NULL) {
		finish(asked, QRZ_FAILED, &none, "HamQTH could not be reached");
	} else {
		*number = 0;
		take_answer(asked, text, atoi(number + 1));
	}
	g_free(text);
	if (out != NULL)
		g_bytes_unref(out);
	g_object_unref(curl);
}

static void ask(struct asked *asked) {
	static const char *const command[] = {
		"curl", "--disable", "--silent", "--proto", "=https",
		"--connect-timeout", CONNECTS_WITHIN_S, "--max-time", ANSWERS_WITHIN_S,
		"--max-filesize", LARGEST_ANSWER, "--write-out", "\\n%{http_code}",
		"--config", "-", NULL,
	};
	struct qrz_answer none;
	char *callsign;
	char *settings;
	GSubprocess *curl;
	GBytes *in;

	memset(&none, 0, sizeof(none));
	if (!hamqth_has_key()) {
		finish(asked, QRZ_NO_LOGIN, &none, "there is no HamQTH key");
		return;
	}
	if (is_key_refused) {
		finish(asked, QRZ_REFUSED, &none, "HamQTH refused the key");
		return;
	}
	curl = g_subprocess_newv(command, G_SUBPROCESS_FLAGS_STDIN_PIPE
		| G_SUBPROCESS_FLAGS_STDOUT_PIPE | G_SUBPROCESS_FLAGS_STDERR_SILENCE, NULL);
	if (curl == NULL) {
		finish(asked, QRZ_FAILED, &none, "HamQTH is asked by curl, which is not installed");
		return;
	}
	asked->key_number = key_number;
	callsign = g_uri_escape_string(asked->callsign, NULL, FALSE);
	settings = g_strdup_printf("url = \"" ADDRESS "%s" ASKING_FOR "\"\n"
		"header = \"Authorization: Bearer %s\"\n", callsign, key);
	in = g_bytes_new_take(settings, strlen(settings));
	g_subprocess_communicate_async(curl, in, NULL, on_curl_done, asked);
	g_bytes_unref(in);
	g_free(callsign);
}

static gboolean on_time_to_ask(gpointer asked) {
	ask(asked);
	return G_SOURCE_REMOVE;
}

// the station is looked up, and done told of it later, never before this returns
void hamqth_look_up(const char *callsign, qrz_done_fn done, void *data) {
	struct asked *asked = g_new0(struct asked, 1);

	g_strlcpy(asked->callsign, callsign, sizeof(asked->callsign));
	asked->done = done;
	asked->data = data;
	g_idle_add(on_time_to_ask, asked);
}
