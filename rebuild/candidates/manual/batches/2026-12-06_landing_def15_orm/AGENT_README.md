# runs/orm (agent DEF15, 2026-12-06): 0x00679740 COpinionReactionManagerDef::Transfer, T3 nf311 binder port (PRIORITY def16) + its two TransferMap owners

land_scripted run dir, 3 rows, worktree wt_DEF15 (HEAD 619989759f). No header change. Land the three rows together (one commit), TABLE_CHANGES deletes
with them; release T3 nf311 (lines 1114-1120: this run is that binder's port).

- **0x00679740 (R522-7 PORT):** off the row-local `CPersistContext` / `struct C*Map` / `CBlurredAttitudesDefVector` / `CReactionMatchList` stand-ins onto
  engine/COpinionReactionManagerDef.h (the 0x00679560 owner's define set) + engine/CPersistContext.h with the one-argument TransferMap body
  (`FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY`, as CHeroExperienceDef::Transfer 0x006D8F10), so each of the 13 callees binds a real spelling:
  0x0067D6B0 the TLC one-argument `??$TransferVectorOfSubComponents@VCBlurredAttitudesDef@@...` (its own row leaf: DEF14 NAME_FIXES 1 closed), the ten
  GFSerialiseMapBinaryIn/Out callees their Ego_r / FableWin template spellings, 0x0067BFB0 / 0x0067B820 the TLC one-argument
  `??$Transfer@<T>@CPersistContext@@QAEXAA<T>@Z` (the 81-row landed convention; the callee rows still carry descriptive leaves: NAME_FIXES 4-5).
  The body is the header's; retail inlines TransferMap (CheckCRC(""), `sub eax,2 ; je ; dec eax ; jne`) eight times. RELOCATION_MATCH PASS strict.
  **Trailing `#pragma optimize("s", on)`:** VC7.1 also emits the five TransferMap instances as pick-any COMDATs and builds them in the mode in force at the
  END of the TU (GOTCHAS 2026-11-24). Without it they were /O2 copies (56 B, pk NEQ v retail 0x0045DEE9 / 0x004ECD36 53 B, a new variant); with it they are
  the /Os bodies, symeq-identical to the owners (evidence/SYMEQ.txt). The inlined copies in Transfer stay /O2 (bytes unchanged, 149 / 149 insns).
- **0x0045DEE9 / 0x004ECD36 (owners, symbol unchanged):** were strong explicit specializations (`template<>`, COMDAT NoDuplicates); beside 0x00679740's
  pick-any instance the link fails LNK2005 (GOTCHAS nf135; evidence/LINKTEST.txt: 2 with the HEAD owners, 0 with these). Re-authored as explicit
  instantiations (`template void CPersistContext::TransferMap<V,K>(...)`, pick-any) of the same shared body under the rows' existing `#pragma
  optimize("s", on)`, with the engine enum headers in place of the local `enum E { };`. Object bytes symeq-identical to HEAD (8aa1b99f89b8 / 953b9de170ba).
  Their `// Leaf:` keeps the landed truncated form (26 landed TransferMap rows use it); strict-leaf grading with that truncation reads LEAF_MISMATCH at HEAD
  and here alike; with the full symbol (runwork fl payload) both grade RELOCATION_MATCH PASS strict (evidence/grade_full_leaf.txt).
- **Checks:** strict new RELOCATION_MATCH PASS x3 (owners with the full leaf); HEAD tests unchanged (all self-contained); pk 0 NEQ x3 (HEAD 0 x3);
  vtgate 0 vftables; ppcheck same x3; link test 0 LNK2005; relsym: 3 UNDEF not in PDB sets / table, all intended (the one-argument
  TransferVectorOfSubComponents = 0x0067D6B0's landed leaf; the two one-argument Transfer<T> = the landed TLC convention, tracker agree_unverified when
  the callee row is respelt). Census (NF532-4): no other landed emitter of the two owner instances (0x0045EBFD is <bool,EOpinionAttitudeType>, not
  emitted here); the other three instances (<EOpinionAttitudeType|EOpinionTargetingConditionType|float, EOpinionReactionType>) have no landed emitter or
  retail out-of-line copy bound (pk unnamed).
- **Tracker (EXPECTED_MOVES, DEF14 basis = deletes only, 12 moves):** 6 GFSerialise callees split_fixable -> agree_pdb; 0x0067D6B0 / 0x0067C020 / 0x0067C110 / 0x0067C200 split_unknown -> agree_std; 0x0067BFB0 / 0x0067B820 split_unknown -> standin (only their descriptive selves left: NAME_FIXES 4-5). Alternate basis with the 9 new binder lines: evidence/TRACKER_MOVES_with_new_bindings.txt. RULINGS 1-3 (trailing pragma, owner leaf form, one-argument Transfer binding).
