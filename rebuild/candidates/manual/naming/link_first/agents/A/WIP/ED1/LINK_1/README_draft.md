# E1_LINK_1: retail functions that shared a name with another address

Built at BASE with `respell_batch.py prep / build --headers` (edits: `logs/edits.patch`). No function byte changes and no header changes.

**Problem.** Each of these rows carried the name of another address, so one name stood for two or three retail functions. The linker can keep only one of them.

**A. ROWSA rows take a generated link-only name** (owner decision 2026-12-21). `samecode.py` compared the retail code of every row with that of the address that keeps the name, with all call targets resolved: 20 are the same instruction for instruction. 0x00755C60 differs from 0x004B8330 in one call: it copies a CCharString, the other a CWideString. No call, jump or pointer in Fable.exe leads to any of these rows, so no caller can name them. Each name is the present name or what the code does, plus the address.

**B. Five rows take a proven name** from the retail code around them (last rows of the table).

**Not in this kit.** 0x009E23A0 and 0x0040EC50 stand in the same list as "no caller", but retail calls both (0x0085CBD0, 0x00E7FD50); they keep their names.

