# runs/st (DEF54): the ??_GCActionParamString@NUISystem@@UAEPAXI@Z binding at 0x0054DB10 (DEF53 held/str, released by Q53-3)
Rows (4) + HEADERS (2, add-only). Sources and headers are DEF53's held/str, unchanged (orig/ = this HEAD, byte-identical to DEF53's orig/).
- **engine/NUISystem_CActionParamString.h** (def lane): FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_CTOR (the in-class ctor body, as
  engine/NUISystem_CClickable.h's own copy) and FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_DTOR (both PDBs: ~CActionParamString user-declared
  `public virtual`); static assert pinned at line 16.
- **engine/NUISystem_CClickable.h** (Q53-3: def lane, add-only): FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_DTOR around its local copy's dtor
  (`{ }` when defined); 4 static asserts pinned at their old lines.
- Includer proof (Q53-3: preprocess, not hdrcheck2 alone): evidence/INCLUDERS_PP.txt, all 108 includers of either header (closure over
  rebuild/ tools/ lift/ refs/ share_openfable/) preprocess identically (clang -E -P) with and without the overlay, 0 errors. hdrcheck2
  (evidence/HDRCHECK2.txt): default=same, every pre-existing macro =same, no (cpp-err).
- 0x0054DB10: the self moves onto the shared header (was a row-local model); leaf unchanged. SELF_SYMBOLS.tsv inserts its self_symbols line
  (the binding: 0x0054DB10 has none today). Its ??0CActionParamString@NUISystem copy NEQ -> EQ at 0x0054DAE0.
- 0x0054DF50: one line in its kept local model (`virtual ~CActionParamString() { }`). 0x0055FEC0 / 0x0055B040: define the INLINE_DTOR opt-in.
  Leaves unchanged; 0x0055B040 has no self_symbols line and is left out of SELF_SYMBOLS.tsv (apply_records would insert one).
- Grades (evidence/GRADE_*): RELOCATION_MATCH PASS ns, HEAD and new. Strict: 0x0054DB10 / 0x0055B040 RELOCATION_MATCH PASS;
  0x0055FEC0 / 0x0054DF50 HEADER_POLICY at HEAD and new alike (row-local models kept, Q51-3 / Q52-1 parity).
- symdiff HEAD v new (evidence/SYMDIFF.txt): the only changed copy in 0x0055FEC0 / 0x0055B040 / 0x0054DF50 is ??_GCActionParamString
  (-> d309b8d9628c with relocations = retail 0x0054DB10's /O2 body); 0x0054DB10 swaps its helper (?MakeOne@@YAPAXAAVCWideString@@@Z) and
  its ??0CActionParam copy (the typed ctor), and its ??0CActionParamString copy becomes EQ.
- pk_all (evidence/pk_new_*, PK_MAIN.txt): counts identical new v HEAD and worktree v main-repo bindings. Simulated binding
  (PK_BINDING_SIM.txt, x/addrs_bind.tsv = String @ 0054db10 + base @ 0041c88f): NEQ -> EQ 1 per object, EQ -> NEQ 0.
  Every NEQ copy is also NEQ in that row's HEAD object and symeq-identical to it (SYMDIFF SAME): a landed object already emits each.
- relsym: 1 problem at HEAD and new alike (0x0054DF50's row-local ?GrowVectorStorage_54df50 helper). ppcheck 4 / 4 same. vtgate2 slots
  (VTGATE2_SLOTS.txt): the String slot BAD -> OK in three objects; the base slot stays BAD (the /O2 base copy; the base binding).
- Tracker (x/trk_st): 0 moves. Witness (sim, st + ct + bb stacked, x/wit_stctbb): 2 / 2 table lines reproduced, 0 rows missing a pair; 2 derived ??_E slot lines (HP26)
  not applied. Stacked tracker (st + ct + bb): exactly the 4 moves of runs/EXPECTED_MOVES_ALL.tsv. land_check pre stops at the claim line;
  lcrest PASS. R52-1 links: the same 5 LNK2005 as HEAD (F51-4 MakeOne).
- Object gate (binding_census/): every landed object that defines the String spelling, compiled by the catalog route, pk_all'd under the
  simulated binding: see ../binding_census/OBJECT_GATE_STRING.txt.
