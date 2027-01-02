// SPDX-License-Identifier: GPL-3.0-or-later
//
// hamqth_answer.h — what HamQTH.com answers, read. See hamqth_answer.c.

#pragma once

#include "qrz_answer.h"

int hamqth_answer_read(const char *text, long length, struct qrz_answer *answer);
