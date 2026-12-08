#!/usr/bin/env python3
"""
biopot_receiver.py -- local BLE receiver for the biopotential acquisition node.

Connects to the node (name BIOPOT-NODE or the service UUID), enables
notifications, classifies every notification by its length and

  16 bytes   status-only frame  -> electrode contact, battery, health flags
  514 bytes  full frame         -> CRC-8 check, 50 samples x 2 channels
  other      ASCII reply        -> printed

Samples go to a CSV file in microvolts. Commands typed on stdin are written
to the RX characteristic exactly as typed ("b", "s", "c2", "x1062111X" ...).

  pip install bleak
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Rights to this code are reserved by the author and the client.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (192 of 213 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()
