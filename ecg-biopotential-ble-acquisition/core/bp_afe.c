/*
 * bp_afe.c -- AFE159RP4 FIFO decoder, montages and register sequence.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include "bp_afe.h"

#include <stdio.h>
#include <string.h>

#include "bp_packet.h"

/* ------------------------------ FIFO decoder ------------------------------ */

static bool is_tag(uint32_t w)
{
	return (w >> 20) == 0xC && (w & 1u) == 0;
}

static int32_t sext24(uint32_t w)
{
	return (w & 0x800000u) ? (int32_t)(w | 0xFF000000u) : (int32_t)w;
}

void bp_fifo_init(bp_fifo_dec_t *d)
{
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Rights to this code are reserved by the author and the client.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (322 of 358 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
		mux_txt(c->mux_p, p, sizeof(p));
		mux_txt(c->mux_n, q, sizeof(q));
		n += snprintf(buf + n, size - (size_t)n, "; CH%d %s-%s x%s%s", i + 1, p, q,
			      gain_txt[c->gain & 7], c->slot == 1 ? " [A]" : c->slot == 2 ? " [B]" : "");
	}
	if (m->test_active && n > 0 && (size_t)n < size) {
		n += snprintf(buf + n, size - (size_t)n, "; TEST: %s", test_txt[m->test]);
	}
	return n < 0 ? 0 : ((size_t)n < size ? (size_t)n : size - 1);
}
