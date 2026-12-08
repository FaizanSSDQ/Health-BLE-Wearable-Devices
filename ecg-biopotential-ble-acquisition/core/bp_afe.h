/*
 * bp_afe.h -- AFE159RP4 (TI AFE1594) logic that needs no hardware:
 * main-FIFO frame decoder, montages (electrode sets) and the register
 * sequence that programs them.
 *
 * FIFO frame (FORMAT_MAIN_FIFO 0x184 = 0x080003), 7 words of 24 bits:
 *   TAG_WORD | TIMESTAMP | ECG1 | ECG2 | ECG3 | ECG4 | CHECKSUM
 *   TAG_WORD   D23..D20 = 0xC, D18 ECG saturation, D16..D13 AC lead CH4..CH1,
 *              D12..D7 DC lead-off E6..E1, D6 RLD, D1 CM
 *   TIMESTAMP  22-bit frame counter in D23..D2, D1..D0 = 01
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Rights to this code are reserved by the author and the client.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (124 of 138 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
/* Text form for 'D' and the boot report */
size_t bp_montage_describe(const bp_montage_t *m, char *buf, size_t size);

#endif /* BP_AFE_H_ */
