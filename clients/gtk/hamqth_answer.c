// SPDX-License-Identifier: GPL-3.0-or-later
//
// hamqth_answer.c — what HamQTH.com answers, read. Nothing here asks HamQTH for
// anything; hamqth.c does.
//
// An answer is XML, by version 2 of HamQTH's interface, which is described at
// https://www.hamqth.com/developers:
//
//     <callbook>
//       <callsign>OK2CQR</callsign> <nick>Petr</nick> <name>Petr Hlozek</name>
//       <qth>Neratovice</qth> ...
//       <location> <grid>JO70GG</grid> ... </location>
//       <address> <name>Petr Hlozek</name> <city>Neratovice</city> ... </address>
//       <region> <usState>CT</usState> ... </region>
//     </callbook>
//
// It is put in the same form as an answer of QRZ's, struct qrz_answer, so that
// what goes into the logbook, and what does not since the station may be away
// from home, is settled in one place for both: qrz_answer.c. What is not known
// here is passed over. Of the two towns it is the station's that is taken, and
// not the address's.
//
// The name is the whole of it, in first_name. A station that gives none has its
// nick taken, the name it uses on the air.
//
// HamQTH does not say where a grid is from, as QRZ does, so all are believed.

#include <glib.h>
#include <string.h>

#include "hamqth_answer.h"

#define STATION "callbook"

struct part {
	const char *of;
	const char *name;
	size_t at;
};

#define PART(of, name, member) { of, name, offsetof(struct qrz_answer, member) }

static const struct part parts[] = {
	PART(STATION, "callsign", call), PART(STATION, "name", first_name),
	PART(STATION, "qth", town), PART("location", "grid", grid),
	PART("region", "usState", state),
};
#define PARTS ((int)(sizeof(parts) / sizeof(parts[0])))

struct reading {
	struct qrz_answer *answer;
	char nick[QRZ_TEXT_ROOM];
};

static void keep(const char *text, gsize length, char *to) {
	char *copy = g_strstrip(g_strndup(text, length));
	const char *end;

	// one too long for its room is cut, though not within a character
	if (strlen(copy) >= QRZ_TEXT_ROOM) {
		end = g_utf8_find_prev_char(copy, copy + QRZ_TEXT_ROOM);
		copy[end - copy] = 0;
	}
	g_strlcpy(to, copy, QRZ_TEXT_ROOM);
	g_free(copy);
}

static void on_text(GMarkupParseContext *context, const char *text, gsize length,
		gpointer data, GError **error) {
	struct reading *reading = data;
	const GSList *inside = g_markup_parse_context_get_element_stack(context);
	const char *name;
	const char *of;
	int i;

	(void)error;
	if (inside == NULL || inside->next == NULL)
		return;
	name = inside->data;
	of = inside->next->data;
	if (!strcmp(of, STATION) && !strcmp(name, "nick"))
		keep(text, length, reading->nick);
	for (i = 0; i < PARTS; i++) {
		if (!strcmp(parts[i].name, name) && !strcmp(parts[i].of, of))
			keep(text, length, (char *)reading->answer + parts[i].at);
	}
}

// whether it is of a station at all, and not some other page
int hamqth_answer_read(const char *text, long length, struct qrz_answer *answer) {
	static const GMarkupParser parser = { .text = on_text };
	struct reading reading = { .answer = answer };
	GMarkupParseContext *context;
	int is_read;

	memset(answer, 0, sizeof(*answer));
	if (length <= 0 || !g_utf8_validate(text, length, NULL))
		return 0;
	context = g_markup_parse_context_new(&parser, 0, &reading, NULL);
	is_read = g_markup_parse_context_parse(context, text, length, NULL)
		&& g_markup_parse_context_end_parse(context, NULL);
	g_markup_parse_context_free(context);
	if (answer->first_name[0] == 0)
		g_strlcpy(answer->first_name, reading.nick, sizeof(answer->first_name));
	return is_read && answer->call[0] != 0;
}
