/*
 * bp_cmd.c -- ASCII command parser.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include "bp_cmd.h"

#include <string.h>

void bp_cmd_init(bp_cmd_parser_t *p)
{
	memset(p, 0, sizeof(*p));
}

static int hexval(char c)
{
	if (c >= '0' && c <= '9') {
		return c - '0';
	}
	if (c >= 'A' && c <= 'F') {
		return c - 'A' + 10;
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Rights to this code are reserved by the author and the client.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (261 of 290 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
			p->nfield = 0;
			p->started_ms = now_ms;
			continue;
		}
		single(&s, c);
	}
	return s.n;
}
