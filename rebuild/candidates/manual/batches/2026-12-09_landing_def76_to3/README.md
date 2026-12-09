# Landing def76_to3 (2026-12-09, account A, agent DEF76)

Seven rows, selves unchanged, bytes unchanged (0x00614080, 0x00614290, 0x006C7960, 0x006C78F0, 0x006D3880, 0x00755A30, 0x00405A10): part 3 of 4
of the 0x009E2560 family, same respell as part 2. Landed after part 2, whose rows bound the same table line.
- Table: 1 delete (`?TransferOutLong@@YIXPAVCPersistContext@@PAVCCharString@@PAJ@Z`, witness 0x00405A10). No tracker move, no queue line change.
- Tests shipped for 0x006C78F0, 0x006D3880, 0x00755A30 (linked tests, callee definition respelled, same body).
- After all four parts one stand-in line stays at 0x009E2560: three CPersistContext::TransferMap rows (0x00463334, 0x00475026, 0x0047550F) are
  held because T3 nf291 names 0x00475026 as a live binder (RN75-3); their respelled sources are kept by the agent. T3 nf303 0x009E2560 is not
  fully resolved.
