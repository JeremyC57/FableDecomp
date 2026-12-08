# T1B6 b1: 0x0062A180 CWorld::EAControlledCreaturePlayerInteraction (new row). LANDS AFTER run p62a180.

- Strict grade (STRICT_HEADERS + STRICT_LEAF, overlay = the six p62a180 headers): RELOCATION_MATCH, test PASS (`0062a180_TEST PASS`), EQ 1492 / 1492,
  `// Flags: /GS`. No EH frame. vland WARN RELOC_NAME x6: the dtor targets 0x00628F10..FB0 are still labelled `_global::Dtor_CCreatureActionBaseBase_*` in
  the worktree manifest; run p62a180's relabel.tsv renames them to `CCreatureAction_<Name>::~CCreatureAction_<Name>`.
- pk_all (pk_0062a180.tsv): 5 EQ, 38 NOADDR, 0 NEQ. The six implicit destructors the object emits are byte-identical to the p62a180 rows (22 B each;
  NOADDR until bound).
- relsym (RELSYM.txt; its disassembly stops at the first jump-table label, so the case blocks were checked with `llvm-objdump -r`): 13 unbound
  callee spellings, all added in TABLE_CHANGES.tsv with witness 0062a180 (none already in reloc_bindings): the six ctors (each the landed ctor row's
  own leaf, Ego_r + FableWin), the six `??1` (p62a180's selves), and `?IsContextSensitiveOpinionExpressionAvailable@CTCInventory@@QBE_NXZ` -> 0x00581D8E
  (const in Ego_r + FableWin; the landed self is the QAE spelling: NAME_FIXES.tsv).
- Form: the siblings' (0x0062B8E0 view-player reference, 0x0062A920 null-initialised GetTC); IS_THING_ALIVE<CThing*> out of line as retail
  (0x0040DCE0, bound); the uninitialised CTCHeroRangedAttacks pointer read as retail (PeekTC leaves it unset when absent).
- Headers included but not changed (not in the set, no change needed): fable_user_profile.h (FABLE_RETAIL_CUSERPROFILEMANAGER +
  FABLE_RETAIL_TUTORIAL_GIVE_PASS29 for IsTutorialCategoryGiven), engine/CTCInventory.h (FABLE_RETAIL_EXPRESSION_FRAME). ppcheck same (worktree v main).
- EXPECTED_MOVES: 0x0062A180 none -> agree_pdb (expected for a new row with a two-PDB leaf; not tracker-run).
- Not in UNMATCHED_ROWS.tsv; nor are its callees.
