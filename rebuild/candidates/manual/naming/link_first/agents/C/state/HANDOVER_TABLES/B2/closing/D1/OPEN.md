# Open points of D1, 2026-12-25

**CTC tables** (list: HANDOVER_TABLES/CB3/LEFT_TABLES.tsv; C_CTCTAB_4 and C_CTCPHYS_1 have landed)
- Not worked on here: what LEFT_TABLES.tsv gives as open after the landed C_CTCTAB kits. The list was not measured again at the present head.
- 0x007E8590 was claimed for C_CTCTAB_4 and is not in the kit; it can be released.

**SCRIPT tables, order 1:** the 31 tables are in C_SCRIPTSLOTS_1 (gates passed, `kits/C_SCRIPTSLOTS_1`).
- Tried and failed before the final form of 0x00E1BC70: shared classes with `while (screamer.IsAlive())` gave 728 of 751 bytes, the same with the out-of-line destructor switch of the handle 631. `while (!screamer.IsDead())` is right.
- 0x00F081E0 needs `#pragma inline_depth(1)`; without it the function has 512 bytes in place of 440 (marker `Revisit: inline-depth`).

**SCRIPT tables, order 3:** 96 tables, 120 rows, plus 3 tables in no list. Not started. Same cure as order 1: rows on the shared script header, constructor as opt-in, deleting destructor as thin row of `Alloc`. Watch: a header can hold the missing functions behind a `..._VIRTUALS` switch; `CQ_WaspBossScript` has its header under `NScript_CQ_WaspBossScript.h`; a member handle needs its out-of-line constructor and destructor switches.

**Resting name kits** (state/RESCUE/CB3/in): no row of them was checked at the present head. Every draft source differs from HEAD, so each needs a rebase before use. C_NONAME_1 and _2: wrong names of 0x00F35B40 and of functions without a home. C_SPAWNEDHDR_2 to _4: used copies of `~CSpawnedFuncBase`.

**Left as at HEAD:** one unused copy of `~CIsThingAlive` (home 0x00E241B0) differs in 0x00D8F6D0 and 0x00E1BC70.
