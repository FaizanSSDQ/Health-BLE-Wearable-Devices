/*
 * bp_packet.h -- BLE packets of the biopotential acquisition node.
 *
 * Two binary frames go out on the TX (notify) characteristic. The receiver
 * tells them apart by length first; every other length is ASCII text
 * (command replies, register dumps).
 *
 *   16 bytes   status-only frame: sent while the electrodes are off the
 *              skin, the AFE is missing or its data-ready stream is unhealthy
 *  514 bytes   full frame: the same 16-byte status prefix, then 50 samples
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Rights to this code are reserved by the author and the client.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (116 of 129 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
int32_t bp_get24(const uint8_t *p);

#endif /* BP_PACKET_H_ */
