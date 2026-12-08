/*
 * app.c -- acquisition, stream scheduling and command execution.
 *
 * Loop (one thread):
 *   wait for the AFE data-ready line (FIFO watermark, 10 frames) or 10 ms
 *   -> run queued commands
 *   -> drain the AFE main FIFO -> decode frames -> pack -> notify 514 B
 *   -> every second: battery, die temperature, RSSI, LEDs
 *   -> status-only 16 B frame when no full frame went out for a period
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include "app.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/poweroff.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/reboot.h>

#include "afe1594.h"
#include "ble_link.h"
#include "bp_afe.h"
#include "bp_cmd.h"
#include "bp_packet.h"
#include "bp_stream.h"
#include "gauge.h"

LOG_MODULE_REGISTER(app, LOG_LEVEL_INF);

#define CMD_MAX 64

struct cmd_msg {
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Rights to this code are reserved by the author and the client.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (509 of 565 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
	char d[200];

	bp_montage_describe(&mont, d, sizeof(d));
	LOG_INF("%s", d);

	k_thread_create(&app_thr, app_stack, K_THREAD_STACK_SIZEOF(app_stack), app_thread, NULL,
			NULL, NULL, 5, 0, K_NO_WAIT);
	k_thread_name_set(&app_thr, "app");

	if (IS_ENABLED(CONFIG_APP_AUTOSTART) && st.afe_present) {
		static const uint8_t b = 'b';

		app_post_cmd(&b, 1, false);
	}
	return 0;
}
