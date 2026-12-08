/*
 * test_core.c -- host tests for the portable core (packets, commands, AFE
 * FIFO decoder, montages, stream scheduler) plus an end-to-end run:
 * simulated AFE FIFO -> decoder -> scheduler -> BLE frames -> receiver.
 *
 *   make test
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bp_afe.h"
#include "bp_cmd.h"
#include "bp_packet.h"
#include "bp_stream.h"

static int checks, failures;

#define CHECK(c) do { checks++; if (!(c)) { failures++; \
	printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

/* --------------------------------- packets -------------------------------- */

static bp_status_t sample_status(void)
{
	bp_status_t st = {
		.contact = true, .soc = 87, .current_ma = -42, .mcu_temp_q2 = 4 * 31 + 1,
		.lead_status = BP_LEAD_OFF_E(3) | BP_LEAD_RLD, .rssi = -61,
		.fw_major = 1, .fw_minor = 2, .fw_patch = 3,
		.afe_present = true, .gauge_present = false, .drdy_ok = true,
	};
	return st;
}

static void test_crc8(void)
{
	/* CRC-8/SMBUS (poly 0x07, init 0): check value of "123456789" is 0xF4 */
	CHECK(bp_crc8((const uint8_t *)"123456789", 9) == 0xF4);
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Rights to this code are reserved by the author and the client.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (518 of 576 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
	bp_montage_default(&m, BP_MONTAGE_BIPOLAR);
	bp_stream_init(&s, bp_rate_sps(&m), 0);
	CHECK(bp_stream_period_ms(&s) == 50);
}

int main(void)
{
	test_crc8();
	test_status();
	test_full();
	test_commands();
	test_fifo();
	test_montages();
	test_end_to_end();
	printf("%d checks, %d failures\n", checks, failures);
	return failures ? 1 : 0;
}
