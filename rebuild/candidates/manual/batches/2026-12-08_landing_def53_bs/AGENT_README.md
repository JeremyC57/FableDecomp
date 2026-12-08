# runs/bs (DEF53): the Q50-2 binding of ??_GCActionParamState@NUISystem@@UAEPAXI@Z at 0x0047CE87 (derived class; the base binding is last and held)
- 0x0047CE87 respelt from the unscoped made-up ??_GCActionParam@@UAEPAXI@Z (shared by the four family selves) to Ego_d (egod_carved_names)'s
  ??_GCActionParamState@NUISystem@@UAEPAXI@Z (one PDB; RTTI .?AVCActionParamState@NUISystem@@ slot 0 = 0x0047CE87), on engine/NUISystem_CActionParamState.h with its existing
  inline-dtor opt-in (both PDBs: ~CActionParamState user-declared public virtual). New test (the row's MakeOne, delete through the base).
- Grades: RELOCATION_MATCH PASS ns + strict (HEAD strict: LEAF_MISMATCH). 1 tracker move agree_std -> agree_pdb (x/trk_all, stacked with
  oe rb ra sg bs bu bl: exactly 3 moves, one per binding run).
- The binding (self_symbols line): census of every landed definer (845 sources: include closures of the 9 family headers over rebuild/
  tools/ lift/ refs/ share_openfable/ + every source naming CActionParam; 0 CLFAIL; 253 objects kept), stacked on oe + rb + ra + sg.
  Exempt copies: none: all 7 landed copies (5 + oe's 0x004830A1 + rb's 0x0058578B) are the /Os body, EQ at 0x0047CE87 under the simulated binding. Every non-EQ copy of the symbol under the simulated binding is on RETAIL_DISCARDED.tsv; no other.
- pk of the self object: 5 copies, gains a base ??_GCActionParam@NUISystem copy (/Os, EQ under the simulated base binding). relsym 0;
  ppcheck same; vtgate2 / vtmi BAD -> OK. R52-1 link: the same 2 LNK2005 (the shared ?MakeOne@@YAPAXXZ stand-in helper, F51-4) at HEAD and new.
