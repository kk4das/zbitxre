// SPDX-License-Identifier: GPL-3.0-or-later
//
// qrz_page.c — the page the owner's login at QRZ.com is typed on, as KK4DAS asked
// on 27 December 2026, and the key for HamQTH.com, as he asked on 2 January 2027.
// It is a page of the logbook's window, logbook_window.c, which opens it with the
// button SETUP, and whose styles it uses. Each of the two has a row, with
// its own SAVE AND TEST and FORGET.
//
// QRZ
//
// The row has two boxes, QRZ USER and PASSWORD, each typed into on the full keyboard after
// a tap, or on one plugged in. The password is dots. SHOW, a tick box beside it,
// shows it as it is typed, as the owner asked after the first trial; it is not
// ticked when the page opens. The password that was kept is never shown: a tap on
// the box begins it anew, and it stays as it was if nothing is then typed.
//
// SAVE AND TEST keeps the login, qrz_settings.c, and looks the owner's own
// callsign up with it. What QRZ said is under the buttons: that the login is
// good, what it knows of the station, and until when the subscription runs, or
// why it would not. FORGET deletes the login from the disk. BACK goes back to the
// logbook, and drops what was typed and not saved.
//
// HAMQTH
//
// The user makes the key in his account there, hamqth.c, and copies it. It has 68
// signs, which nobody should have to type, so PASTE, or Ctrl+V, puts what was
// copied in the box, if it looks like a key. It can be typed as well. It is shown
// as it is until it is saved, to be checked, and from then on as dots.

#include <stdio.h>
#include <string.h>

#include "hamqth.h"
#include "keyboard.h"
#include "qrz.h"
#include "qrz_ft8.h"
#include "qrz_page.h"
#include "qrz_settings.h"

#define SAID_ROOM 512
#define DOT "\u2022"
// as many dots for what is kept, whatever its length
#define DOTS_KEPT 8
#define USER 0
#define PASSWORD 1
#define KEY 2
#define FIELDS 3
#define NOT_EDITING (-1)
#define NO_KEYS "none"
#define FULL "full"
#define ANY_STATION "W1AW"
#define TEXT_WIDTH 40
// of the buttons at the end of a row
#define GAP 4

static const char *const names[FIELDS] = { "QRZ USER", "PASSWORD", "HAMQTH KEY" };
static const size_t rooms[FIELDS] = { QRZ_LOGIN_ROOM, QRZ_LOGIN_ROOM, HAMQTH_KEY_ROOM };
static void (*close_page)(void);
static const char *(*callsign_of_owner)(void);
static GtkWidget *boxes[FIELDS];
static GtkWidget *shown[FIELDS];
static GtkWidget *show_tick;
static GtkWidget *keys;
static GtkWidget *test_button;
static GtkWidget *forget_button;
static GtkWidget *key_test_button;
static GtkWidget *key_forget_button;
static GtkWidget *back_button;
static GtkWidget *said;
// said and BACK, which make room for the keyboard while there is typing
static GtkWidget *last_row;
static char typed[FIELDS][HAMQTH_KEY_ROOM];
static int editing = NOT_EDITING;
// counts the tests, so that only the last one's answer is shown
static int test_number;

static void set_class(GtkWidget *widget, const char *name, int on) {
	GtkStyleContext *style = gtk_widget_get_style_context(widget);

	if (on)
		gtk_style_context_add_class(style, name);
	else
		gtk_style_context_remove_class(style, name);
}

static void say(const char *text, int is_refused) {
	gtk_label_set_text(GTK_LABEL(said), text);
	set_class(said, "log-refused", is_refused);
}

static void add_dots(GString *text, size_t count) {
	size_t i;

	for (i = 0; i < count; i++)
		g_string_append(text, DOT);
}

static void show_fields(void) {
	GString *text = g_string_new(NULL);
	int is_shown = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(show_tick));
	size_t dots = strlen(typed[PASSWORD]);
	int i;

	if (dots == 0 && editing != PASSWORD && qrz_has_login())
		dots = DOTS_KEPT;
	if (is_shown && typed[PASSWORD][0] != 0)
		g_string_append(text, typed[PASSWORD]);
	else
		add_dots(text, dots);
	if (editing == PASSWORD)
		g_string_append_c(text, '_');
	gtk_label_set_text(GTK_LABEL(shown[PASSWORD]), text->str);
	g_string_assign(text, typed[USER]);
	if (editing == USER)
		g_string_append_c(text, '_');
	gtk_label_set_text(GTK_LABEL(shown[USER]), text->str);
	g_string_assign(text, typed[KEY]);
	if (editing == KEY)
		g_string_append_c(text, '_');
	else if (typed[KEY][0] == 0 && hamqth_has_key())
		add_dots(text, DOTS_KEPT);
	gtk_label_set_text(GTK_LABEL(shown[KEY]), text->str);
	g_string_free(text, TRUE);
	for (i = 0; i < FIELDS; i++)
		set_class(boxes[i], "log-editing", editing == i);
	gtk_widget_set_sensitive(forget_button, qrz_has_login());
	gtk_widget_set_sensitive(key_forget_button, hamqth_has_key());
}

/* typing */

static void done_editing(void) {
	editing = NOT_EDITING;
	gtk_stack_set_visible_child_name(GTK_STACK(keys), NO_KEYS);
	gtk_widget_show(last_row);
	show_fields();
}

static void begin_editing(int which) {
	if (which == editing)
		return;
	editing = which;
	if (which == PASSWORD || which == KEY)
		typed[which][0] = 0;
	gtk_stack_set_visible_child_name(GTK_STACK(keys), FULL);
	gtk_widget_hide(last_row);
	say("", 0);
	show_fields();
}

static void on_key_pressed(char key) {
	size_t length;

	if (editing == NOT_EDITING)
		return;
	length = strlen(typed[editing]);
	if (key == KEYBOARD_CLOSE) {
		done_editing();
		return;
	}
	if (key == KEYBOARD_RUB_OUT && length > 0) {
		typed[editing][length - 1] = 0;
	} else if (key != KEYBOARD_RUB_OUT && length + 1 < rooms[editing]) {
		typed[editing][length] = key;
		typed[editing][length + 1] = 0;
	}
	show_fields();
}

static void on_field_tapped(GtkGestureMultiPress *gesture, gint presses, gdouble x,
		gdouble y, gpointer which) {
	(void)gesture;
	(void)presses;
	(void)x;
	(void)y;
	begin_editing(GPOINTER_TO_INT(which));
}

static void on_show_toggled(GtkToggleButton *tick, gpointer unused) {
	(void)tick;
	(void)unused;
	show_fields();
}

/* what was copied */

static void on_copied_text(GtkClipboard *clipboard, const char *text, gpointer which) {
	int field = GPOINTER_TO_INT(which);
	char *copy;
	int is_taken;

	(void)clipboard;
	// the page was left, or another box begun, before it came
	if (!gtk_widget_get_mapped(boxes[KEY]) || (field != KEY && field != editing))
		return;
	if (text == NULL) {
		done_editing();
		say("nothing was copied", 1);
		return;
	}
	copy = g_strstrip(g_strdup(text));
	is_taken = strlen(copy) < rooms[field] && g_str_is_ascii(copy)
		&& strpbrk(copy, "\r\n\t") == NULL;
	if (field == KEY)
		is_taken = hamqth_is_key(copy);
	if (is_taken) {
		g_strlcpy(typed[field], copy, rooms[field]);
		say("", 0);
	} else if (field == KEY) {
		say("what was copied is not a HamQTH key; one begins with hqk_", 1);
	} else {
		say("what was copied does not fit here", 1);
	}
	g_free(copy);
	// what is said can be read only when the keyboard is gone
	if (field == KEY || !is_taken)
		done_editing();
	else
		show_fields();
}

static void paste(int which) {
	gtk_clipboard_request_text(gtk_clipboard_get(GDK_SELECTION_CLIPBOARD), on_copied_text,
		GINT_TO_POINTER(which));
}

static void on_paste_pressed(GtkButton *button, gpointer unused) {
	(void)button;
	(void)unused;
	paste(KEY);
}

/* the buttons of QRZ */

static void on_tested(enum qrz_result result, const struct qrz_answer *answer,
		const char *why, void *number) {
	struct qrz_details details;
	char text[2 * SAID_ROOM];
	char subscription[SAID_ROOM / 2];

	if (GPOINTER_TO_INT(number) != test_number)
		return;
	if (result == QRZ_REFUSED || result == QRZ_NO_LOGIN || result == QRZ_FAILED) {
		say(why, 1);
		return;
	}
	g_strlcpy(subscription, "The account has no subscription, and QRZ leaves some details "
		"out without one.", sizeof(subscription));
	if (qrz_answer_is_subscribed(answer))
		snprintf(subscription, sizeof(subscription), "It is subscribed until %s.",
			answer->subscribed_until);
	if (result == QRZ_NOT_FOUND) {
		snprintf(text, sizeof(text), "The login is good. %s\n%s.", subscription, why);
		say(text, 0);
		return;
	}
	qrz_answer_details(answer, answer->call, "", &details);
	snprintf(text, sizeof(text), "The login is good. %s\n%s: %s, %s %s %s", subscription,
		answer->call, details.name, details.qth, details.state, details.grid);
	say(text, 0);
}

static void on_test_pressed(GtkButton *button, gpointer unused) {
	const char *password = typed[PASSWORD];
	char callsign[QRZ_CALL_ROOM];
	int is_kept;

	(void)button;
	(void)unused;
	g_strstrip(typed[USER]);
	done_editing();
	if (password[0] == 0 && qrz_has_login())
		password = NULL;
	if (typed[USER][0] == 0 || (password != NULL && password[0] == 0)) {
		say("a user name and a password are needed", 1);
		return;
	}
	is_kept = qrz_set_login(typed[USER], password);
	memset(typed[PASSWORD], 0, sizeof(typed[PASSWORD]));
	show_fields();
	if (is_kept)
		say("asking QRZ", 0);
	else
		say("asking QRZ; the login could not be kept, and is used until the window closes",
			1);
	if (!qrz_home_call(callsign_of_owner(), callsign, sizeof(callsign)))
		g_strlcpy(callsign, ANY_STATION, sizeof(callsign));
	test_number++;
	qrz_look_up(callsign, on_tested, GINT_TO_POINTER(test_number));
}

static void on_forget_pressed(GtkButton *button, gpointer unused) {
	(void)button;
	(void)unused;
	test_number++;
	memset(typed[USER], 0, sizeof(typed[USER]));
	memset(typed[PASSWORD], 0, sizeof(typed[PASSWORD]));
	if (qrz_forget_login())
		say("the login is forgotten", 0);
	else
		say("the login could not be deleted from the disk", 1);
	done_editing();
}

/* the buttons of HamQTH */

static void on_key_tested(enum qrz_result result, const struct qrz_answer *answer,
		const char *why, void *number) {
	struct qrz_details details;
	char text[SAID_ROOM];

	if (GPOINTER_TO_INT(number) != test_number)
		return;
	if (result == QRZ_NOT_FOUND) {
		snprintf(text, sizeof(text), "The key is good. %s.", why);
		say(text, 0);
		return;
	}
	if (result != QRZ_FOUND) {
		say(why, 1);
		return;
	}
	qrz_answer_details(answer, answer->call, "", &details);
	snprintf(text, sizeof(text), "The key is good. Data provided by HamQTH.com:\n"
		"%s: %s, %s %s %s", answer->call, details.name, details.qth, details.state,
		details.grid);
	say(text, 0);
}

static void on_key_test_pressed(GtkButton *button, gpointer unused) {
	char callsign[QRZ_CALL_ROOM];
	int is_kept = 1;

	(void)button;
	(void)unused;
	done_editing();
	if (typed[KEY][0] == 0 && !hamqth_has_key()) {
		say("a key is needed: make one in your account at HamQTH.com, and copy it", 1);
		return;
	}
	if (typed[KEY][0] != 0 && !hamqth_is_key(typed[KEY])) {
		say("that is not a HamQTH key; one begins with hqk_", 1);
		return;
	}
	if (typed[KEY][0] != 0)
		is_kept = hamqth_set_key(typed[KEY]);
	memset(typed[KEY], 0, sizeof(typed[KEY]));
	show_fields();
	if (is_kept)
		say("asking HamQTH", 0);
	else
		say("asking HamQTH; the key could not be kept, and is used until the window closes",
			1);
	if (!qrz_home_call(callsign_of_owner(), callsign, sizeof(callsign)))
		g_strlcpy(callsign, ANY_STATION, sizeof(callsign));
	test_number++;
	hamqth_look_up(callsign, on_key_tested, GINT_TO_POINTER(test_number));
}

static void on_key_forget_pressed(GtkButton *button, gpointer unused) {
	(void)button;
	(void)unused;
	test_number++;
	memset(typed[KEY], 0, sizeof(typed[KEY]));
	if (hamqth_forget_key())
		say("the key is forgotten here; it can be taken back in your account at HamQTH.com",
			0);
	else
		say("the key could not be deleted from the disk", 1);
	done_editing();
}

static void leave(void) {
	memset(typed, 0, sizeof(typed));
	test_number++;
	done_editing();
	close_page();
}

static void on_close_pressed(GtkButton *button, gpointer unused) {
	(void)button;
	(void)unused;
	leave();
}

/* what the window has to say */

void qrz_page_open(void) {
	char text[SAID_ROOM];

	memset(typed, 0, sizeof(typed));
	g_strlcpy(typed[USER], qrz_user(), rooms[USER]);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(show_tick), FALSE);
	done_editing();
	say("Your login at QRZ.com, or a key you make in your account at HamQTH.com, which is "
		"free: under Apps and API keys. They are kept on this computer only, and each is "
		"given to nobody but its own site.", 0);
	if (qrz_ft8_waiting() > 0) {
		snprintf(text, sizeof(text), "FT8 contacts waiting to be looked up: %d",
			qrz_ft8_waiting());
		say(text, 0);
	}
}

// the knob is pressed
void qrz_page_pressed(void) {
	if (editing != NOT_EDITING)
		done_editing();
	else
		leave();
}

// a key of a keyboard plugged in: 1 if the page has a use for it
int qrz_page_key(GdkEventKey *event) {
	guint32 character = gdk_keyval_to_unicode(event->keyval);
	int is_enter = event->keyval == GDK_KEY_Return || event->keyval == GDK_KEY_KP_Enter;

	if (event->state & GDK_CONTROL_MASK) {
		if (gdk_keyval_to_lower(event->keyval) != GDK_KEY_v)
			return 0;
		if (editing == NOT_EDITING)
			paste(KEY);
		else
			paste(editing);
		return 1;
	}
	if (editing == NOT_EDITING) {
		if (event->keyval != GDK_KEY_Escape)
			return 0;
		leave();
		return 1;
	}
	if (is_enter || event->keyval == GDK_KEY_Escape)
		done_editing();
	else if (event->keyval == GDK_KEY_Tab)
		begin_editing((editing + 1) % FIELDS);
	else if (event->keyval == GDK_KEY_BackSpace)
		on_key_pressed(KEYBOARD_RUB_OUT);
	else if (character >= ' ' && character <= '~')
		on_key_pressed((char)character);
	return 1;
}

/* making the page */

static GtkWidget *button_new(const char *text, GCallback pressed) {
	GtkWidget *button = gtk_button_new_with_label(text);

	set_class(button, "log-button", 1);
	gtk_widget_set_can_focus(button, FALSE);
	g_signal_connect(button, "clicked", pressed, NULL);
	return button;
}

static void create_a_field(int which) {
	GtkWidget *inside = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
	GtkWidget *name = gtk_label_new(names[which]);
	GtkGesture *gesture;

	set_class(name, "log-name", 1);
	shown[which] = gtk_label_new("");
	set_class(shown[which], "log-value", 1);
	gtk_label_set_xalign(GTK_LABEL(shown[which]), 0);
	gtk_label_set_ellipsize(GTK_LABEL(shown[which]), PANGO_ELLIPSIZE_START);
	gtk_box_pack_start(GTK_BOX(inside), name, FALSE, FALSE, 4);
	gtk_box_pack_start(GTK_BOX(inside), shown[which], TRUE, TRUE, 0);
	boxes[which] = gtk_event_box_new();
	set_class(boxes[which], "log-field", 1);
	gtk_container_add(GTK_CONTAINER(boxes[which]), inside);
	gtk_widget_add_events(boxes[which], GDK_BUTTON_PRESS_MASK | GDK_BUTTON_RELEASE_MASK
		| GDK_TOUCH_MASK);
	gesture = gtk_gesture_multi_press_new(boxes[which]);
	g_signal_connect(gesture, "released", G_CALLBACK(on_field_tapped),
		GINT_TO_POINTER(which));
	g_object_set_data_full(G_OBJECT(boxes[which]), "tap", gesture, g_object_unref);
}

static GtkWidget *create_show_tick(void) {
	show_tick = gtk_check_button_new_with_label("SHOW");
	set_class(show_tick, "log-tick", 1);
	gtk_widget_set_can_focus(show_tick, FALSE);
	g_signal_connect(show_tick, "toggled", G_CALLBACK(on_show_toggled), NULL);
	return show_tick;
}

GtkWidget *qrz_page_new(void (*close)(void), const char *(*own_callsign)(void)) {
	GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
	GtkWidget *login = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
	GtkWidget *login_boxes = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
	GtkWidget *key_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
	int i;

	last_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
	close_page = close;
	callsign_of_owner = own_callsign;
	for (i = 0; i < FIELDS; i++)
		create_a_field(i);
	test_button = button_new("SAVE AND TEST", G_CALLBACK(on_test_pressed));
	forget_button = button_new("FORGET", G_CALLBACK(on_forget_pressed));
	key_test_button = button_new("SAVE AND TEST", G_CALLBACK(on_key_test_pressed));
	key_forget_button = button_new("FORGET", G_CALLBACK(on_key_forget_pressed));
	gtk_box_set_homogeneous(GTK_BOX(login_boxes), TRUE);
	gtk_box_pack_start(GTK_BOX(login_boxes), boxes[USER], TRUE, TRUE, 0);
	gtk_box_pack_start(GTK_BOX(login_boxes), boxes[PASSWORD], TRUE, TRUE, 0);
	gtk_box_pack_start(GTK_BOX(login), login_boxes, TRUE, TRUE, 0);
	gtk_box_pack_start(GTK_BOX(login), create_show_tick(), FALSE, FALSE, GAP);
	gtk_box_pack_start(GTK_BOX(login), test_button, FALSE, FALSE, 0);
	gtk_box_pack_start(GTK_BOX(login), forget_button, FALSE, FALSE, 0);
	gtk_box_pack_start(GTK_BOX(key_row), boxes[KEY], TRUE, TRUE, 0);
	gtk_box_pack_start(GTK_BOX(key_row), button_new("PASTE", G_CALLBACK(on_paste_pressed)),
		FALSE, FALSE, 0);
	gtk_box_pack_start(GTK_BOX(key_row), key_test_button, FALSE, FALSE, 0);
	gtk_box_pack_start(GTK_BOX(key_row), key_forget_button, FALSE, FALSE, 0);
	said = gtk_label_new("");
	set_class(said, "log-said", 1);
	gtk_label_set_xalign(GTK_LABEL(said), 0);
	gtk_label_set_line_wrap(GTK_LABEL(said), TRUE);
	gtk_label_set_max_width_chars(GTK_LABEL(said), TEXT_WIDTH);
	back_button = button_new("BACK", G_CALLBACK(on_close_pressed));
	gtk_widget_set_valign(back_button, GTK_ALIGN_START);
	gtk_box_pack_start(GTK_BOX(last_row), said, TRUE, TRUE, GAP);
	gtk_box_pack_start(GTK_BOX(last_row), back_button, FALSE, FALSE, 0);
	keys = gtk_stack_new();
	gtk_stack_add_named(GTK_STACK(keys), gtk_box_new(GTK_ORIENTATION_VERTICAL, 0), NO_KEYS);
	gtk_stack_add_named(GTK_STACK(keys), keyboard_new_full("log-key", on_key_pressed), FULL);
	gtk_box_pack_start(GTK_BOX(page), login, FALSE, FALSE, 0);
	gtk_box_pack_start(GTK_BOX(page), key_row, FALSE, FALSE, 0);
	gtk_box_pack_start(GTK_BOX(page), last_row, FALSE, FALSE, 0);
	gtk_box_pack_start(GTK_BOX(page), keys, TRUE, TRUE, 0);
	return page;
}

void qrz_page_set_sizes(int field_height, int button_height) {
	int i;

	for (i = 0; i < FIELDS; i++)
		gtk_widget_set_size_request(boxes[i], -1, field_height);
	gtk_widget_set_size_request(back_button, -1, button_height);
}
