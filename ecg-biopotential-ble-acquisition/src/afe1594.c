/*
 * afe1594.c -- AFE159RP4 SPI driver.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include "afe1594.h"

#include <string.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

LOG_MODULE_REGISTER(afe, LOG_LEVEL_INF);

#define AFE_NODE  DT_NODELABEL(afe1594)
#define USER_NODE DT_PATH(zephyr_user)

#define REG0_SPI_REG_READ BIT(0)
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Rights to this code are reserved by the author and the client.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (266 of 296 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
							      : GPIO_INT_DISABLE);
}

void afe_get_stats(struct afe_stats *out)
{
	k_mutex_lock(&lock, K_FOREVER);
	*out = stats;
	k_mutex_unlock(&lock);
}
