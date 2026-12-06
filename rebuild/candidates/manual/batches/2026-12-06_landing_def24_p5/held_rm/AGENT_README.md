# runs/rm (DEF24, BRIEF_DEF24 scope 3): 0x0067CF40's `??4CReactionMatchList` binder

Worktree HEAD eea6211a71. No header changed (HEADERS/ empty; ppcheck `same`).

- 0x0067CF40 (`list<CReactionMatch*>::operator=`, landed, self `??4?$list@PAVCReactionMatch@@...QAEAAV01@ABV01@@Z`) was also bound by the made-up
  `??4CReactionMatchList@@QAEAAU0@ABU0@@Z` (witness 0x0067CE50 COpinionReactionManagerDef::operator=, whose row-local def model carried a
  made-up `struct CReactionMatchList { void* m_head; operator=; }` for the Matches member +0xA8).
- 0x0067CE50 now declares Matches as the shared STLport `std::list<CReactionMatch*>` (4-byte head, as retail) with operator= declared only
  (FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL, the existing per-TU opt-in), so the call keeps retail's out-of-line `call 0x0067CF40` and emits
  its self spelling. Bytes unchanged (71 / 71 instructions); the rest of the row-local model is untouched (R522_7.tsv). The `// Leaf:` line is
  completed to the full self `??4COpinionReactionManagerDef@@QAEAAV0@ABV0@@Z` (it was the prefix `??4COpinionReactionManagerDef`).
- Grades: strict HEADER_POLICY at HEAD and new (pre-existing row-local def model), non-strict RELOCATION_MATCH PASS at HEAD and new (test
  unchanged, `0067ce50_TEST PASS`). pk 0 / 0 NEQ; relsym 0 problems at HEAD and new; no ??_7.
- TABLE_CHANGES: delete the made-up binder (no other landed source names CReactionMatchList outside a comment).
- EXPECTED_MOVES (after p5, pe, lc): 0x0067CF40 split_fixable -> agree_pdb.
- **READY on ruling** (RULINGS_NEEDED.tsv line 2): 0x0067CE50 stays strict HEADER_POLICY (pre-existing row-local def model).
- Derived line to expect at the witness step: `??4?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@QAEAAV01@ABV01@@Z` ->
  0x0067CF40 (witness 0x0067CE50), the self spelling, so the measured move is unchanged.
