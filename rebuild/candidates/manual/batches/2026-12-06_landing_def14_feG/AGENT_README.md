# runs/feG (agent DEF14, 2026-12-06): 0x00431E40 ??_GCFrontEndDef as an Option S thin row + the unused CFrontEndDef.h macro removed (PRIORITY def15)

land_scripted run dir, 1 row, wt_DEF14 (HEAD 1a7e028c2c); HEADERS/engine/CFrontEndDef.h.
- **0x00431E40 ??_GCFrontEndDef@@UAEPAXI@Z (name unchanged):** was a row-local CFrontEndDef model whose emission helper (the made-up
  ?ConstructCFrontEndDef@@YAXPAX@Z) emitted an 11-instruction ??0CFrontEndDef copy (c5335120e514) NEQ to retail 0x00431DF0 (DEF13 follow-up). Now an
  Option S thin row of the landed CFrontEndDef::Alloc 0x00433080 (unchanged), whose TU emits this ??_G in retail form (15 insns, c689486701ef). It is the
  0x00431E40 binder of the T3 nf311 line 0x00414EA0 ("the one-argument vector<CCharString> model 0x00431E40"): this run is that port for this binder.
- **CFrontEndDef.h:** the `FABLE_RETAIL_CFRONTENDDEF_CTOR_DECL` block (7 lines) is removed (def13_ctl ruling 5: no row defines it; the header has no
  line-based assert, so nothing to pin). hdrcheck2: CHANGED default=same[563] ALLOC=same TRANSFER=same HP28_DECLS=same DEF_CLASS_BASE=same,
  CTOR_DECL=DIFF[565] (the removed macro, by design); includer proof 8 rows (src+tests) 0 differ.
- **Census (evidence/CENSUS.tsv, 28 HEAD sources naming CFrontEndDef; the two CNewFrontendGameComponent rows clang-fail as at HEAD and were compiled with
  cl only: emit neither):** ??_GCFrontEndDef 3 x c689486701ef (= this row); ??0CFrontEndDef 2 x f71e01d6001a (0x00433080, 0x00431DF0) + 1 x c5335120e514
  (HEAD 0x00431E40, gone with this run).
- **Checks:** strict RELOCATION_MATCH PASS (HEAD strict HEADER_POLICY; HEAD test unchanged, self-contained); pk v HEAD (non-strict object) headonly 1 (the
  ??0CFrontEndDef NEQ removed), new 0 NEQ (2 EQ_AMBIG ??_GCCharString: the known equal-length artefact); relsym 0; vtgate2 GATE2 OK (4 vftables); ppcheck
  same; s_unit_check OK (0x00433080 unit); tracker: no move (0x00431E40 agree_pdb before and after).
