// SPDX-License-Identifier: GPL-3.0-or-later
//
// hamqth.h — stations looked up on HamQTH.com. See hamqth.c.

#pragma once

#include "qrz.h"

#define HAMQTH_KEY_ROOM 128

void hamqth_begin(const char *settings_path);
int hamqth_is_key(const char *text);
int hamqth_has_key(void);
int hamqth_set_key(const char *key);
int hamqth_forget_key(void);
void hamqth_look_up(const char *callsign, qrz_done_fn done, void *data);
