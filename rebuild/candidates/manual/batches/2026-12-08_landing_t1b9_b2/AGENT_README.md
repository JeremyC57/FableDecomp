# T1B9 b2: 0x00DD0F60 CQ_OrchardFarmRaidScript::ProcessGameRulesGood (2905 B) + 0x00DFCC10 CQ_TraderConflictGoodScript::WatchForTradersFreed (2541 B)

Oracle `T1B9_b2` ($S/batch/T1B9_b2_oracle.tsv), prefix T1B9_, run name b2. Both new rows, independent of each other and of b1; no header
touched; no TABLE_CHANGES line (both leaves bound at HEAD: witnesses Main 0x00DCC770 / Main 0x00DFA450); EXPECTED_MOVES `- -> agree_pdb`.
Neither address is in UNMATCHED_ROWS.tsv.

- Strict grade (STRICT_HEADERS + STRICT_LEAF): both RELOCATION_MATCH, tests PASS, no WARN (vland.log). relsym 0 problems
  (logs/RELSYM.txt); ppcheck same (logs/PPCHECK.txt); pk proof (logs/PKPROOF.txt): no NEQ copy in either object.
- 0x00DD0F60: b1's source (0x00DD03D0) retargeted; EQ on the first draft. It does not take b1's declared-only
  `template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();`: without it the ~MovieBase copy this object
  emits is EQ to 0x006E7B80 and the leaf stays EQ, so no pick-any debt here (with it the leaf is also EQ but the copy is b1's NEQ one).
  The second `CrateCount == 0` test holding only the terminate check is retail's (0x00DD15D9, no store), written literally (DEBT.tsv).
- 0x00DFCC10: plain generated-script loops; EQ on the first draft.
