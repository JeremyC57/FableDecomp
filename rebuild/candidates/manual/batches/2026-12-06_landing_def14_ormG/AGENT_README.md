# runs/ormG (agent DEF14, 2026-12-06): 0x0067C3B0 / 0x0067C570 COpinionReactionManagerDef respells (PRIORITY def15; T3 nf324 is 0x0067C3B0)

land_scripted run dir, 2 rows, wt_DEF14 (HEAD 1a7e028c2c), no header change. Land 0067c3b0 before 0067c570 (vtgate2 on 0067c570 is BAD while slot 20 still
binds the old name: evidence/VTGATE2_0067c570.txt alone; VTGATE2_0067c570_with_0067c3b0.txt = sandbox with the respell: GATE2 OK).
- **0x0067C3B0 ?GetSizeofClass@COpinionReactionManagerDef@@UAEKXZ** (Ego_r + FableWin; slot 20 of ??_7COpinionReactionManagerDef@@6B@ 0x0125B7DC): was
  the made-up free function ?COpinionReactionManagerDef_GetSizeofClass@@YIHXZ. The member definition over engine/COpinionReactionManagerDef.h
  (_DEF_OVERRIDES declares it; the 0x00679560 define set less its ctor-body opt-ins); MATCH. New test (the HEAD test defined the made-up free function).
  This run is the T3 nf324 port line for 0x0067C3B0.
- **0x0067C570 ??_GCOpinionReactionManagerDef@@UAEPAXI@Z** (Ego_d carved names, one PDB set: proven; Ego_r / FableWin name the ??_E alias): was the
  made-up ?ScalarDeletingDestructor@COpinionReactionManagerDef@@QAEPAXI@Z over a one-line stand-in calling a made-up ?Dtor. Option S thin row of the landed
  ctor 0x00679560 (unchanged; ~COpinionReactionManagerDef 0x00678460 out of line, as retail); the 0x00631510 form. relabel.tsv / CATALOG.tsv: the catalog
  label `scalar_deleting_destructor' -> `scalar deleting destructor' (WARN STANDIN_LEAF in the new grade, as d13's 0x00631510).
- **pk:** 0067c3b0 0 NEQ; 0067c570 2 NEQ pick-any ?clear copies (<EOpinionReactionType,bool> 0x0045110C, <EOpinionAttitudeType,float> 0x004DBA86), symeq
  0553e1ab9cc8 / 8ac65f869704 = the owner's (evidence/SYMEQ.txt) = def13_ctl ruling 2's waived pair; not leaf-referenced.
- **Census (evidence/CENSUS.tsv, 67 HEAD sources naming COpinionReactionManagerDef):** ??_GCOpinionReactionManagerDef 2 x bef44f629ec0 (0x00679560,
  0x00678460) = this row; GetSizeofClass emitted by none.
- **Checks:** strict MATCH PASS + RELOCATION_MATCH PASS; relsym 0; ppcheck same x3; s_unit_check OK (0x00679560 unit); tracker = EXPECTED_MOVES (2). No
  caller binds either old name (both reached through the vftable only).
