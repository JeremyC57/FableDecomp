# 0x00D24A40 CBowerstoneIntroGuardToPosh::Main -- MATCHED (RELOCATION_MATCH with /d2inlS15, B12A run 13, 9 grades this run)

## What made it match (symptom -> source form)
- 76 hunks, local class model, do-while(0) devices, row __forceinline operator= -> re-authored from FableWin.pdb (register_scripts.obj
  S_GPROC32 Main: sehMe / faceMe / three S_BLOCK32 scopes opening after each arm's terminate check; one for loop) on the shared header
  engine/CQ_BowerstoneTownLifeIntroScript.h + new add-only opt-in FABLE_RETAIL_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_GUARDTOPOSH (FableWin LF_CLASS
  0x11E5D: ParentClass is a reference), STB FORCEINLINE_ASSIGN + CCOUNTEDPOINTER_ASSIGN_DECL_ONLY (expanded STB operator=, PImp assign called
  0x008AB1E0) -> b1 DIFFER(2340v2403), 63 hunks; the call sequence then equals retail except the movie destructor.
- Every ~CScriptGameResourceObjectMovieBase called (7 sites) where retail expands all of them -> c2 inline trace (inl/b2*.txt): c1 = 19, site
  frequencies 0.0003-0.0013 (score >= 2172, threshold 74), so only the always-inline size rule can expand it; /d2inlS12/13/14 leave all
  called, /d2inlS15 expands them -> RELOCATION_MATCH (b2, b5). Same flag as landed 0x00D18DF0 CBH_GangDeputy2::Main for the same dtor.
- No-ops measured: inner S_BLOCK32 braces (b2 = b1), TRetVoid _Fail_Val returns (b3 = b1), movie PImp dtor inline vs decl-only (b4 = b1),
  FableWin for-scope prolog (b5 plain for = match). Kept the FableWin braces (PDB scope evidence); dropped the for-scope device.
- Pick-any: tree clear copy (0x00CD3699 NEQ) -> FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY + STLP_TREE_DTOR_DECL_ONLY (row ~map decl dropped);
  IsAlive copy (0x004AB130 NEQ) -> the header spelling `!PImp.IsNull() && PImp->IsAlive()` (EQ). b6 still RELOCATION_MATCH. Implicit
  STB operator= + inline PImp assign (b7) DIFFER(2343v2403): the forced pair stays.

## Final state
- Source /opt/fable_lane/w22/b1208/00d24a40/00d24a40.cpp (= v/b6.cpp + Pick-any line), Flags /d2inlS15. Test /opt/fable_lane/w22/b1208/00d24a40/00d24a40_test.cpp: vt PASS (3 scenarios); mutant v/neg_test.cpp FAIL.
- payload.json + oracle.tsv (addmatch.py --flags /d2inlS15). vland strict: RELOCATION_MATCH PASS, no WARN / RELOC_* / NOT_GENUINE.
- Pick-any: pickany_vs_retail 7 EQ / 2 NEQ, both not leaf-referenced and existing debt: ??4STB (byte-identical to the copy landed 0x00D29880
  emits: cmp/A.obj vs cmp/B.obj) and ??1MovieBase 25-byte call form (byte-identical to 00f0a960's object, = landed 0x00D62480 / 0x00ED8680).
  walk.py: 2 EQ (STB ctor 0x007E72A0, dtor 0x007E74D0).
- Header overlay: hdr/engine/CQ_BowerstoneTownLifeIntroScript.h, one opt-in (hdr/README.md). NAME_FIXES: none (vland binds every callee clean).
- Follow-up for the coordinator: the landed GuardToPosh rows (Alloc 0x00D24330, Init 0x00D243E0, GetParentScript 0x00D243D0, sdd 0x00D24490)
  still carry local class models; they can move onto the new opt-in.
