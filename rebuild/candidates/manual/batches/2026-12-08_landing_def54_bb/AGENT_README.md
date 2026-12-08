# runs/bb (DEF54): the base binding, last: 0x0041C88F -> ??_GCActionParam@NUISystem@@UAEPAXI@Z (Ego_d, one PDB), stacked on st + ct
- 0x0041C88F respelt from the unscoped made-up ??_GCActionParam@@UAEPAXI@Z (the last family self on it) to Ego_d (egod_carved_names)'s
  ??_GCActionParam@NUISystem@@UAEPAXI@Z (one PDB; RTTI .?AVCActionParam@NUISystem@@ vftable 0x0122F83C slot 0 = 0x0041C88F). Port onto
  engine/NUISystem_CComponent.h (its CActionParam has the inline `virtual ~CActionParam() { }`; FableWin.pdb ??1CActionParam@NUISystem@@UAE@XZ);
  `#pragma optimize("s",on)` kept (retail /Os: `pop ecx`). New test (the row's MakeOne, delete through the virtual dtor).
- Grades: RELOCATION_MATCH PASS ns + strict, HEAD and new. Tracker: exactly 2 moves (x/trk_bbonly): 0x0041C88F agree_std -> agree_pdb and
  0x0122F83C split_fixable -> agree_pdb (TABLE_CHANGES); stacked with st + ct (x/trk_stctbb): exactly 4 moves = runs/EXPECTED_MOVES_ALL.tsv.
- TABLE_CHANGES.tsv: delete ??_7CActionParam@@6B@ 0122f83c (witness 0041c88f): the old row-local unscoped `struct CActionParam`. Found by the
  witness stage (NOT_REPRODUCED before the delete); the port references ??_7CActionParam@NUISystem@@6B@, already bound (witness 005334a0).
- Gates: relsym 0; ppcheck 2 / 2 same; vtgate2 / vtmi BAD -> OK; pk_all v HEAD: 2 NOADDR both (the helper, CActionParam's default ctor COMDAT),
  same against the main repo's bindings; land_check pre stops at the claim line, lcrest PASS; R52-1 links: the same 5 LNK2005 as HEAD.
- Census (../binding_census/): include closures of NUISystem_CComponent.h, the 7 NUISystem_CActionParam*.h and NUISystem_CClickable.h over
  rebuild/ tools/ lift/ refs/ share_openfable/, plus every catalog source naming CActionParam: 845 catalog sources (the same list as DEF53's),
  compiled by the catalog route at this HEAD, 0 CLFAIL. 76 objects define the base spelling; stacked with st / ct / bb substituted: 78
  (ct's object gains one, bb's self moves onto it). The unscoped ??_GCActionParam@@UAEPAXI@Z is defined only by 0x0041C88F's HEAD object and is
  in no table; after bb nothing defines it (the other mentions are `// Was:` comments).
- Object gate (OBJECT_GATE_BASE.txt, after tables st + ct + bb): base 54 EQ + the self leaf, 23 NEQ; ULONG 18 / 3, SLONG 38 / 9, State 7 / 0,
  EBOOL 5 / 0, Float 1 / 0, String 4 / 0 (plus self leaves). Every NEQ copy is a RETAIL_DISCARDED line (the 12 landed ones + this run's 23).
- The 23 exempt base copies (../RETAIL_DISCARDED.tsv): all symeq 47f4026e5097 (coordinator/symeq.py, SYMEQ_BASE.txt), one shape. It is the /O2
  form; pk_all with the base spelling given 0x0054A480's address reports every copy EQ there (BASE_AT_0054A480.txt: 31 = 31 bytes, relocations
  included), i.e. byte-identical to retail's own /O2 body at 0x0054A480 (the Float ??_G, which stores CActionParam's vftable). Retail kept the
  /Os copy (29 bytes) for this spelling. Flags: 21 copies default /O2 /Oy /W3, 2 (0x00626110 / 0x00626750) `/O2 /Oy /W3 /d2inlT59`, same shape
  (as the bl SLONG lines of the same objects).
- Reachability (q3chain.py; chains per copy in RETAIL_DISCARDED.tsv): 18 from the matched leaf or a function EQ at its bound address; 5 through
  a family ??_G that is itself EQ at its bound address (String @ 0x0054DB10 after st, Float @ 0x0054A480). Every intermediate derived ??_G that
  is NEQ (12) is already a RETAIL_DISCARDED line (bu / bl). ??_E slots: each =weak=> link read from that object's AuxWeakExternal record.
- Unscoped CActionParam models: of the 62 landed sources that define a class / struct CActionParam, only 0x0041C88F and 0x0054DAE0 (ported
  by ct) do so outside namespace NUISystem, so after st + ct + bb nothing references ??_7CActionParam@@6B@ (x/cap_defs.txt); the line is
  deleted, not rewitnessed.
