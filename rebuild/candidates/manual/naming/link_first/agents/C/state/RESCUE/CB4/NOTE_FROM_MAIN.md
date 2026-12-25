- engine/CConsoleCommandLine.h: CB4's C_R3HDR_0 adds a switch (FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING); your later C_CONSOLE_1 edits the same header: whoever comes second starts from the landed text (main, 24 Dec 12:14)
- Before a build run python3 $S/research/overlap.py: rows that stand in open kits of two builders. As of 24 Dec 12:25 yours go first in all of them; CB1 and CB3 have the list (main)

main, 09:08 UTC 25 Dec: 0x009236C0 goes with CB2's C_ACTION_1; leave it out of C_SIG_3. Nothing of C_SIG_3 or C_SIG_4 is built before CB2 says which rows are left.

main, 09:14 UTC 25 Dec: CB2 takes 0097fa00 00843c10 (C_SIG_3), 008ccd70 008df510 008e06e0 (C_SIG_4) and 00915890 (C_SIG_5) into C_ACTION_9 and _10. Leave them out of the SIG kits.

main, 09:18 UTC 25 Dec, C_SHADERTAB_1: 0x00BDF720 is NOT ??_GCMovableResource (its landed name). Its only reference is slot 0 of 0x012A7DB0, CLocalDetailPrimitiveBase (RTTI; FableWin.pdb ??_GCLocalDetailPrimitiveBase in the same object). Give it that name and bind ??_GCMovableResource to 0x009D5110 alone (A, 25 Dec).

main, 09:42 UTC 25 Dec: CB1 takes the tables 0x0129D264 (LHA::CAllocator: 00a3e290 00a3f9c0 00a3f9e0) and 0x0129D2C4 / 0x0129D2B4 (CSoundManagerLH, CLHFileManager: 00a3ede0 00a3ef00 00a41a50). They leave your OTHER group.
