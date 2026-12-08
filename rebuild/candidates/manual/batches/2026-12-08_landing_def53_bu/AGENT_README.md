# runs/bu (DEF53): the Q50-2 binding of ??_GCActionParamULONG@NUISystem@@UAEPAXI@Z at 0x0041C8C5 (derived class; the base binding is last and held)
- 0x0041C8C5 respelt from the unscoped made-up ??_GCActionParam@@UAEPAXI@Z (shared by the four family selves) to FableWin.pdb's
  ??_GCActionParamULONG@NUISystem@@UAEPAXI@Z (one PDB; RTTI .?AVCActionParamULONG@NUISystem@@ slot 0 = 0x0041C8C5), on engine/NUISystem_CActionParamULONG.h with its existing
  inline-dtor opt-in (both PDBs: ~CActionParamULONG user-declared public virtual). New test (the row's MakeOne, delete through the base).
- Grades: RELOCATION_MATCH PASS ns + strict (HEAD strict: LEAF_MISMATCH). 1 tracker move agree_std -> agree_pdb (x/trk_all, stacked with
  oe rb ra sg bs bu bl: exactly 3 moves, one per binding run).
- The binding (self_symbols line): census of every landed definer (845 sources: include closures of the 9 family headers over rebuild/
  tools/ lift/ refs/ share_openfable/ + every source naming CActionParam; 0 CLFAIL; 253 objects kept), stacked on oe + rb + ra + sg.
  Exempt copies: 3 /O2 copies (0x00544D20, 0x00601310, 0x006096E0), one shape 47f4026e5097, each reached from its matched leaf (RETAIL_DISCARDED.tsv rows 'bu'); 18 copies EQ. Every non-EQ copy of the symbol under the simulated binding is on RETAIL_DISCARDED.tsv; no other.
- pk of the self object: 5 copies, gains a base ??_GCActionParam@NUISystem copy (/Os, EQ under the simulated base binding). relsym 0;
  ppcheck same; vtgate2 / vtmi BAD -> OK. R52-1 link: the same 2 LNK2005 (the shared ?MakeOne@@YAPAXXZ stand-in helper, F51-4) at HEAD and new.
