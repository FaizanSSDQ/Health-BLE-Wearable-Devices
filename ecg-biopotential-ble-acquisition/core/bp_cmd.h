/*
 * bp_cmd.h -- ASCII command parser (BLE RX characteristic and UART console).
 *
 * Commands are case-sensitive and carry no terminator. One BLE write may hold
 * one multi-character token ("sp", "lead0", "rt", ...) or a run of
 * single-character commands ("b", "1234", "!@"). Two multi-byte commands
 * collect their fields until their terminator, across writes if needed, with
 * a 10 s limit:
 *
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Rights to this code are reserved by the author and the client.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (110 of 122 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
const char *bp_cmd_decode_x(const char f[7], bp_ch_cfg_t *cfg);

#endif /* BP_CMD_H_ */
