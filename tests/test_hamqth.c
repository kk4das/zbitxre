// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_hamqth.c — stations looked up on HamQTH.com: the key's file, the answers,
// and the asking.
//
// HamQTH is never contacted. A script named curl, put first on the PATH, stands for
// curl and HamQTH both: it writes down what it was given and answers from a file,
// with HTTP's number after it. The answers are made up, in the form HamQTH's own
// description of version 2 gives; the refusal is as it came from there on 2 January
// 2027, to a key that was made up.

#include <glib.h>
#include <glib/gstdio.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#include "hamqth.h"
#include "hamqth_answer.h"

// long, since a key is put on the disk before it is used, and a busy disk takes its time
#define PATIENCE_MS 30000
#define KEY "hqk_0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
#define OTHER_KEY "hqk_other"

static const char stand_in[] =
	"#!/bin/sh\n"
	"cd \"$(dirname \"$0\")\"\n"
	"echo \"$@\" > args\n"
	"cat > given\n"
	"echo x >> asked\n"
	"[ -f broken ] && exit 6\n"
	"[ -f slow ] && sleep 1\n"
	"cat answer; printf '\\n'; cat number\n";

#define STATION "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" \
	"<callbook><callsign>W1AW</callsign><nick>Hiram</nick>" \
	"<name>Hiram P Maxim &amp; Co</name><qth>Newington</qth><dxcc>291</dxcc>" \
	"<location><lat>41.7</lat><lon>-72.7</lon><grid>FN31PR</grid></location>" \
	"<address><name>ARRL</name><street>225 Main St</street><city>Hartford</city></address>" \
	"<region><district/><usState>CT</usState></region><iota/><new><qth>x</qth></new>" \
	"</callbook>\n"
#define PROBLEM(number, detail) "{\"type\":\"https:\\/\\/tools.ietf.org\\/html\"," \
	"\"title\":\"x\",\"status\":" number ",\"detail\":\"" detail "\"}"

static int checks_failed;
static char *folder;
static enum qrz_result last_result;
static struct qrz_answer last_answer;
static char last_said[256];
static int answers;

static void expect(int ok, const char *what) {
	if (ok) {
		printf("  ok      %s\n", what);
		return;
	}
	printf("  FAILED  %s\n", what);
	checks_failed++;
}

static void put(const char *name, const char *text) {
	char *path = g_build_filename(folder, name, NULL);

	g_file_set_contents(path, text, -1, NULL);
	g_free(path);
}

static void drop(const char *name) {
	char *path = g_build_filename(folder, name, NULL);

	g_unlink(path);
	g_free(path);
}

static int has(const char *name, const char *wanted) {
	char *path = g_build_filename(folder, name, NULL);
	char *text = NULL;
	int is_so;

	if (!g_file_get_contents(path, &text, NULL, NULL))
		text = g_strdup("");
	is_so = strstr(text, wanted) != NULL;
	g_free(text);
	g_free(path);
	return is_so;
}

static void answer_with(const char *number, const char *text) {
	put("answer", text);
	put("number", number);
}

/* the key and its file */

static void test_key(void) {
	char *path = g_build_filename(folder, "deeper", "hamqth.ini", NULL);
	struct stat about = { 0 };
	char *longest = g_strnfill(HAMQTH_KEY_ROOM, 'a');

	memcpy(longest, "hqk_", 4);
	expect(hamqth_is_key(KEY), "a key is known");
	expect(!hamqth_is_key("") && !hamqth_is_key("hqk_") && !hamqth_is_key("my password")
		&& !hamqth_is_key("hqk_ab cd") && !hamqth_is_key("hqk_ab\"\nurl = x")
		&& !hamqth_is_key(longest), "and what is none");
	hamqth_begin(path);
	expect(!hamqth_has_key(), "without a file there is no key");
	expect(hamqth_set_key(KEY) && hamqth_has_key(), "a key is saved");
	stat(path, &about);
	expect((about.st_mode & 0777) == 0600, "only the owner can read the file");
	hamqth_begin(path);
	expect(hamqth_has_key(), "and it is read again");
	g_file_set_contents(path, "[hamqth]\nkey=something else\n", -1, NULL);
	hamqth_begin(path);
	expect(!hamqth_has_key(), "what is no key is not taken from the file");
	g_file_set_contents(path, "\0\0\0\0\0\0", 6, NULL);
	hamqth_begin(path);
	expect(!hamqth_has_key(), "nor is a file of zeros");
	expect(hamqth_forget_key() && !g_file_test(path, G_FILE_TEST_EXISTS), "it is forgotten");
	expect(hamqth_forget_key(), "and may be so twice");
	g_free(longest);
	g_free(path);
}

/* the answers */

static int reads(const char *text, struct qrz_answer *answer) {
	return hamqth_answer_read(text, (long)strlen(text), answer);
}

static void test_answers(void) {
	struct qrz_answer a;
	struct qrz_details d;
	char *longest = g_strnfill(QRZ_TEXT_ROOM - 2, 'x');
	char *text = g_strconcat("<callbook><callsign>W1AW</callsign><qth>", longest,
		"ééé</qth></callbook>", NULL);

	expect(reads(STATION, &a) && !strcmp(a.call, "W1AW"), "an answer is read");
	expect(qrz_answer_details(&a, "W1AW", "", &d) == 1 && !strcmp(d.grid, "FN31pr")
		&& !strcmp(d.state, "CT") && !strcmp(d.qth, "Newington")
		&& !strcmp(d.name, "Hiram P Maxim & Co"),
		"the station's own details go into the logbook, and not the address's");
	expect(qrz_answer_details(&a, "W1AW", "EM34", &d) == 0 && d.grid[0] == 0
		&& d.name[0] != 0, "with another grid heard only the name does");
	expect(reads("<callbook><callsign>OK2CQR</callsign><nick>Petr</nick><name/>"
		"<location><grid/></location></callbook>", &a) && !strcmp(a.first_name, "Petr")
		&& a.grid[0] == 0, "the nick is taken where there is no name");
	expect(reads(text, &a) && g_utf8_validate(a.town, -1, NULL)
		&& strlen(a.town) < QRZ_TEXT_ROOM, "a long one is cut between two letters");
	expect(!reads("", &a) && !reads("<html><body>Busy</body></html>", &a)
		&& !reads("<callbook><callsign>W1AW</callsign>", &a)
		&& !reads("<callbook></callbook>", &a) && !reads("{\"callsign\":\"W1AW\"}", &a),
		"what is no answer is told");
	g_free(text);
	g_free(longest);
}

/* the asking */

static void on_done(enum qrz_result result, const struct qrz_answer *answer, const char *said,
		void *data) {
	(void)data;
	last_result = result;
	last_answer = *answer;
	g_strlcpy(last_said, said, sizeof(last_said));
	answers++;
}

static void wait_for_answer(int before) {
	gint64 until = g_get_monotonic_time() + PATIENCE_MS * 1000;

	while (answers == before && g_get_monotonic_time() < until) {
		if (!g_main_context_iteration(NULL, FALSE))
			g_usleep(2000);
	}
}

static void look_up(const char *callsign) {
	int before = answers;

	drop("asked");
	hamqth_look_up(callsign, on_done, NULL);
	expect(answers == before, "  nothing is told before it returns");
	wait_for_answer(before);
}

static void test_key_changed_meanwhile(void) {
	int before = answers;
	gint64 until = g_get_monotonic_time() + PATIENCE_MS * 1000;

	answer_with("200", STATION);
	put("slow", "");
	drop("asked");
	hamqth_look_up("W1AW", on_done, NULL);
	while (!has("asked", "x") && g_get_monotonic_time() < until)
		g_main_context_iteration(NULL, FALSE);
	hamqth_set_key(OTHER_KEY);
	drop("slow");
	wait_for_answer(before);
	expect(last_result == QRZ_FOUND && has("asked", "x\nx\n") && has("given", OTHER_KEY),
		"with a key changed meanwhile it is asked again");
}

static void test_asking(void) {
	char *path = g_build_filename(folder, "hamqth.ini", NULL);

	hamqth_begin(path);
	look_up("W1AW");
	expect(last_result == QRZ_NO_LOGIN && !has("asked", "x"), "without a key nothing is asked");
	hamqth_set_key(KEY);
	answer_with("200", STATION);
	look_up("W1AW");
	expect(last_result == QRZ_FOUND && !strcmp(last_answer.call, "W1AW")
		&& last_said[0] == 0, "a station is found");
	expect(has("given", "url = \"https://www.hamqth.com/api/v2/callbook/W1AW?format=xml"
		"&app=zbitxre\"\n") && has("given", "header = \"Authorization: Bearer " KEY "\"\n"),
		"it is asked as HamQTH wants it");
	expect(!has("args", "hqk_") && !has("args", "W1AW") && has("args", "--proto =https")
		&& !has("args", "--location"), "with nothing of it on the command line, over https alone");
	answer_with("404", PROBLEM("404", "Callsign X1X not found."));
	look_up("X1X");
	expect(last_result == QRZ_NOT_FOUND && !strcmp(last_said, "HamQTH does not know X1X"),
		"an unknown callsign is told");
	answer_with("422", PROBLEM("422", "callsign: This value is not valid."));
	look_up("X1X");
	expect(last_result == QRZ_NOT_FOUND, "and what is none to HamQTH");
	answer_with("404", "<html><body>Not Found</body></html>");
	look_up("W1AW");
	expect(last_result == QRZ_FAILED, "but a page that is gone is no unknown callsign");
	answer_with("200", "<html><body>Busy</body></html>");
	look_up("W1AW");
	expect(last_result == QRZ_FAILED && strstr(last_said, "could not be read") != NULL,
		"an answer that is none is told");
	answer_with("429", PROBLEM("429", "x"));
	look_up("W1AW");
	expect(last_result == QRZ_FAILED && strstr(last_said, "too often") != NULL,
		"and that it was asked too often");
	answer_with("500", "");
	look_up("W1AW");
	expect(last_result == QRZ_FAILED && strstr(last_said, "500") != NULL, "and another error");
	put("broken", "");
	look_up("W1AW");
	expect(last_result == QRZ_FAILED && !strcmp(last_said, "HamQTH could not be reached"),
		"and that it cannot be reached");
	drop("broken");
	answer_with("401", PROBLEM("401", "Invalid or expired token, or a revoked API key."));
	look_up("W1AW");
	expect(last_result == QRZ_REFUSED && has("asked", "x"), "a key that is refused is told");
	look_up("W1AW");
	expect(last_result == QRZ_REFUSED && !has("asked", "x"), "and not tried again");
	hamqth_set_key(KEY);
	answer_with("200", STATION);
	look_up("W1AW");
	expect(last_result == QRZ_FOUND, "until one is given");
	test_key_changed_meanwhile();
	hamqth_forget_key();
	look_up("W1AW");
	expect(last_result == QRZ_NO_LOGIN, "one that is forgotten is not used");
	g_free(path);
}

static void remove_folder(void) {
	static const char *const files[] = { "curl", "args", "given", "asked", "answer",
		"number", "broken", "slow" };
	char *deeper = g_build_filename(folder, "deeper", NULL);
	int i;

	for (i = 0; i < (int)G_N_ELEMENTS(files); i++)
		drop(files[i]);
	g_rmdir(deeper);
	g_rmdir(folder);
	g_free(deeper);
}

int main(void) {
	char *curl;
	char *places;

	folder = g_dir_make_tmp("zbitxre_hamqth_XXXXXX", NULL);
	curl = g_build_filename(folder, "curl", NULL);
	places = g_strconcat(folder, ":", g_getenv("PATH"), NULL);
	put("curl", stand_in);
	g_chmod(curl, 0700);
	g_setenv("PATH", places, TRUE);

	printf("hamqth:\n");
	test_key();
	test_answers();
	test_asking();
	remove_folder();
	g_free(curl);
	g_free(places);
	g_free(folder);
	if (checks_failed > 0) {
		printf("%d checks FAILED\n", checks_failed);
		return 1;
	}
	printf("all checks passed\n");
	return 0;
}
