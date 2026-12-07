# runs/hs2 (DEF34 scope 1; DEF33's held run, re-graded on wt_DEF34): 0x006D8B00 CTCHeroExperience::OnInitialActivate (slot 6)

| row | old self (made-up) | new self (Ego_r.pdb + FableWin.pdb) | grade |
|---|---|---|---|
| 0x006D8B00 (71 B, slot 6) | ?OnInitialActivate@CTCHeroExperience_Retail@@QAEXXZ | ?OnInitialActivate@CTCHeroExperience@@UAEXXZ | strict RELOCATION_MATCH PASS |

- Source: DEF33's port, comment updated (the resize declaration is now the granted opt-in). Test unchanged (self-contained).
- Header (the grant): HEADERS/stlport/fable_containers.h = the worktree's file (identical to the repo's) plus one block inside class `list`
  (fable_containers.h.diff: 5 added lines, `#ifdef FABLE_RETAIL_STLP_LIST_RESIZE_DECL` ... `#endif`, a comment and
  `void resize(size_t new_size,const _Tp& x);`). No source, test, oracle or tool in the worktree or the repo names the macro.
  hdrcheck2: CHANGED, default=same and every one of the 253 pre-existing macros =same; only the new macro =DIFF (evidence/HDRCHECK2.txt).
  Preprocess compare of 41,019 compiled rows + tests: all identical except two tests whose own `#define abort() fixtureAbort(__LINE__)`
  expands inside the header's __stl_throw_out_of_range below the block (line 2362 -> 2367); both rows still RELOCATION_MATCH PASS with the
  overlay (evidence/PPINCLUDERS.txt; ruling R34-1).
- Gates (evidence/): HEAD strict LEAF_MISMATCH (made-up self), new ns + strict RELOCATION_MATCH PASS, no warnings; relsym 0; ppcheck same;
  pk_all head 1 NOADDR / new 1 NOADDR (the pair ctor), 0 NEQ; no ??_7 emitted, vtgate2 GATE2 OK.
- TABLE_CHANGES (DEF33's, still exact on wt_DEF34): delete the three made-up binders the old object witnessed (no landed caller object
  references them: the retail callers of 0x006D83B0 / 0x006D8170 / 0x006DB9D0 are 0x006D8980 / 0x006D8AD0 / 0x006D8B00 / 0x006D8B50 /
  0x006D8CA0, HEAD objects checked with llvm-nm), add the STLport list<pair<EDamageAttribute,long> >::resize binding (0x006DB9D0's self).
- T3_PULL: nf378 (0x006D8B00), the port it asked for. nf386's text also lists 0x006D8B00 among seven STL-instance ports: drop it from that
  line's list at landing (the line stays for the other six).
- EXPECTED_MOVES (alone v wt_DEF34, gen/trkrun.sh): 0x006D8B00 standin -> agree_pdb, 0x006DB9D0 split_fixable -> agree_pdb.
- land_check pre: stops at the claim check (coordinator adds the DEF34 claim line) and at T3 nf378 (pulled by this run).
