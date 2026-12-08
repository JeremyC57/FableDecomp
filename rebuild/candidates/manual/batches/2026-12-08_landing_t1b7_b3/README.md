# Landing t1b7 (2026-12-08): agent T1B7's b3 (0x00DC0FF0, T1B6's held row) and b1 (0x00ED2BB0, new)

Agent T1B7 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B7.md`), coordinator account A. 2 new tier-1b rows, both RELOCATION_MATCH +
test PASS under strict headers and strict leaf, objcheck9 0 bad, no vland warning. 0 reloc_bindings lines changed, 0 tracker moves (both
were already agree_pdb as bound targets; now landed with that self). No account-B address is touched. Agent files: AGENT_NOTES.md /
AGENT_FLAGS.tsv / AGENT_DEBT.tsv here; each batch's own record is its AGENT_README.md.

## Records
- `_b3`: 0x00DC0FF0 NScript::CQ_OakValeBanditRaidScript::WatchForLevelChanges (EQ 1915). T1B6 held it under R6-1 (5 NEQ cut-scene copies). The
  agent added two existing per-TU opt-ins, the ones landed 0x00D32630 uses: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA and
  FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY. That left 2 NEQ copies, ~CScriptGameResourceObjectMovieBase (0x006E7B80) and the
  _Rb_tree<CCharString,STB>::clear (0x00CD3699), each proven object-identical (symeq) to the landed HEAD copies of the cut-scene emitters.
  So all four 2026-11-24 conditions hold (AGENT_README.md, logs/SYMEQ.txt). Supersedes `pending/2026-12-08_t1b6_held/b3`.
- `_b1`: 0x00ED2BB0 NScript::CV_SingingStonesScript::WatchForCompleteTune (EQ 1984). Add-only opt-in
  FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_WATCHFORCOMPLETETUNE in engine/CV_SingingStonesScript.h (declaration only; logs/ppid.txt: 4 includers,
  0 differ). One pick-any copy (~MovieBase 0x006E7B80, the same symeq).

## Coordinator rulings
- **R-T1B7-1 (F7-3 accepted).** b1's three scoped `#pragma inline_depth(0)` regions are the owner's inline-budget device (EXTRA_RULES owner
  decision 2026-11-08, preference 3). Conditions:
  - plain C++ was tried first (seven other shapes plus the GOTCHAS `/Og- /d2vol10` route, all logged);
  - each region is scoped to the affected code;
  - the row carries the `// Inline-budget:` marker naming the callee and its sites.
  The rule sets no limit on how many regions a row may use.
- **F7-2:** both tests print `<addr>_TEST PASS`, which is the payload pass_pattern the catalog carries; that is correct (the brief's `OK_` was wrong).
- **T3:** the nf340 0x006E7B80 line and the t1b5_b1 0x00CD3699 line now name the new emitters (pick-any debt, not leaf-referenced, bound at HEAD).

## Next
22 tier-1b rows remain (`pending/2026-12-06_alloc_factories/T1B8_ROWS.tsv`, queue line `PRIORITY t1b8`). The next is 0x00CFF110
WatchForAliveTablets (2180 B, surveyed in AGENT_NOTES.md).
