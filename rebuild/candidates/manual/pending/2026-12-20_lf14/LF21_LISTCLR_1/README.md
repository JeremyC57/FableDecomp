# LF21_LISTCLR_1: The active-quest list's clear takes the _List_base::clear spelling its landed callers bind, its two destructor twins take ~_List_base / ~list (no made-up binder left), and a list<NUISystem::CList*> base constructor takes its best-evidence name

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_LISTCLR_1.tsv`, `logs/edits.patch`). Built at 90b7945868. Gated at 90b7945868: `KIT_LF21_LISTCLR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x004B9DA0 `?clear@?$_List_base@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@V?$allocator@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@@std@@@std@@QAEXXZ` (was `?clear@CRetailList_CountedPointer@@QAEXXZ`), 0x0053C9A1 `??0?$_List_base@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QAE@ABV?$allocator@PAVCList@NUISystem@@@1@@Z` (was `?StdList_Initialize@@YIPAPAXPAPAXPAX1@Z`), 0x004BA720 `??1?$_List_base@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@V?$allocator@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@@std@@@std@@QAE@XZ` (was `?OnReadFinished@@YIXPAUCActiveFile@@@Z`), 0x004BAE00 `??1?$list@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@V?$allocator@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@@std@@@std@@QAE@XZ` (was `??1list_T_004bae00@std@@QAE@XZ`).

**Headers.** none. Explicit instantiations of stlport/fable_containers.h's default _List_base::clear / _List_base constructor over the shared engine headers (the landed 0x00742290 / 0x0053C94A forms).

**Source list.** GEN3 AGENT_ROWS (coordinator 2026-12-21): T fixed by binders (0x004B9DA0, 0x007A3910) or by a same-compiland sandwich (0x0053C9A1).
**Basis.** The two clears take STLport library spellings that landed callers already bind at these addresses (as LF21_LISTBASE_1 and the landed 0x00742290); the symbol map has all three OPEN. 0x0053C9A1 has no binder: best-evidence name with a descriptive_names line (one-source:sandwich).
**Made-up binders cleared (the DELDATA_1 lesson).** Gate #1 predicted no move for 0x004B9DA0: the made-up binders 0x004BA720 (?BaseReadDone@@YIXPAUCActiveFileBase@@@Z) and 0x004BAE00 (?clear@list_T_004bae00@std@@QAEXXZ) kept it split. They are the list's two destructor twins (twin scan: same bytes but the call displacements, both unreferenced), so they join the kit as ~_List_base (lower) / ~list (higher) under the list destructor ruling, and their calls now bind the clear's own spelling.
**0x007A3910 held.** _List_base<CCountedPointer<CTCWillLightning::CLightningBeam> >::clear (bound by 0x007A0770): gate 6b found a differing referenced pick-any copy in 0x007A0D90 (GetTargets; its visible-called CCountedPointer destructor opt-ins), and an R4b declaration there fails the build's R4b check because the reference comes from a non-leaf pick-any, not from a census call bound to the home. Held for a ruling.
**Rows.** All three grade RELOCATION_MATCH (try at HEAD); no NEQ pick-any copy. Row-local node / CCountedPointer models leave.
**Left out of AGENT_ROWS.** 0x00450DAB (~list / ~_List_base<COpinionTransientOffset>): its callee 0x00450855 is still a stand-in (bound as list::clear by 0x00479369), so the pair needs a callee kit first. 0x00473023: it is vector<CEnvironmentThemeDef>::_M_clear (bound by 0x00472EDA / 0x00477169 with public QAE row-local spellings; STLport's _M_clear is protected, IAE): waits for the _M_clear IAE/QAE ruling.
**Home changes:** none. **Header changes:** none.

**Link items cleared (4).** group 1 collision definers removed: ?clear@CRetailList_CountedPointer@@QAEXXZ loses 0x004B9DA0, ?StdList_Initialize@@YIPAPAXPAPAXPAX1@Z loses 0x0053C9A1; the binders 0x004B2AD0 / 0x004B4770 resolve to their retail target; the made-up binders 0x004BA720 / 0x004BAE00 (its destructor twins, named here) are respelt.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 004ba720 standin -> agree_descriptive; 004bae00 standin -> agree_descriptive; 0053c9a1 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The active-quest list's clear takes the _List_base::clear spelling its landed callers bind, its two destructor twins take ~_List_base / ~list (no made-up binder left), and a list<NUISystem::CList*> base constructor takes its best-evidence name, 4 rows, 3 tracker moves (LF3 kit LF21_LISTCLR_1)`
- Body: `The active quest list clear takes its real STLport name, which its callers already use, and a UI list's base constructor takes a best-evidence STLport name instead of a made-up helper name. Built at 90b7945868: 3 tracker moves expected (EXPECTED_MOVES.tsv).`
