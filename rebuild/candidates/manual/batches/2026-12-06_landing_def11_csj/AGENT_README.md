# runs/csj (agent DEF11, 2026-12-06): 0x0085C190 CCombatAction_ControlledStrafeJump ctor port + 0x0085C310 its ??_G (Option S thin row)

land_scripted run dir, 2 rows, worktree wt_DEF11 d8bf7d44df. One add-only opt-in on the granted header (DEF7 ruling 2).

- **0x0085C190 (port, R522-7):** the row-local model (local CCombatActionBase / CThingCreatureBase / CPhysicsBody, pointer-form self, short Leaf line)
  replaced by the shared engine/CCombatAction_ControlledStrafeJump.h (VIRTUAL_MODEL) + the new add-only opt-in
  FABLE_RETAIL_CCOMBATACTION_CONTROLLEDSTRAFEJUMP_C3DVECTOR_MEMBERS (C3DVector RequiredFacing / OriginalFacing at +0x114 / +0x120 in place of the six
  floats, same offsets; the PDB ctor declaration), CCombatActionBase.h's existing TARGETCTOR ctor (0x00857F30), and owner.GetPhysicsTC()-> (FableWin.pdb ?GetPhysicsTC@CThing@@QAEPAVCTCPhysicsBase@@XZ, the same spelling the TU emits)
  GetFacingVector() (engine/CThing.h accessor of PhysicsTC +0x60; CTCPhysicsBase slot 70, as the landed 0x006AABE0). Self is now the PDB spelling
  ??0CCombatAction_ControlledStrafeJump@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVC3DVector@@2@Z (Ego_r + FableWin; NAME_FIXES DEF6 b1). The old
  local model's v00 vftable is gone: the TU now emits the real ??_7 (81 slots, vtgate 0 unbound). No landed caller binds the old pointer form (no
  table line); 0x0062D3D0 (unlanded) is the caller this unblocks.
- **0x0085C310 (Option S thin row):** the owner TU now emits ??_GCCombatAction_ControlledStrafeJump@@UAEPAXI@Z (FableWin + Ego_d: proven) with retail's
  bytes (~CCombatActionBase 0x0062E900, operator delete); the thin row gives the address that name (was a free stand-in over a local model). All 10
  landed sources naming the class compiled: none defines that ??_G (symeq.py), so no pick-any copy exists. relabel.tsv / CATALOG.tsv: the catalog
  `scalar_deleting_destructor' -> `scalar deleting destructor' (the new grade's WARN STANDIN_LEAF is that catalog name, as DEF10's pdcbG).
- **Checks (evidence/):** HEAD strict HEADER_POLICY (0x0085C190); new strict RELOCATION_MATCH PASS x2 (thin row graded with FABLE_ROOT = a symlink
  sandbox holding the new owner, gen/mksbx.py: what landing sees); HEAD tests unchanged; pk_all HEAD v new 0 NEQ (gained NOADDR notes: the inline
  ??0C3DVector / GetSquaredMagnitude / GetPhysicsTC / ??0CSoundPair COMDATs and the not-yet-bound selves); relsym 0; vtgate 81 slots 0 unbound;
  hdrcheck2 CHANGED default=same and every macro =same (9 existing VIRTUAL_MODEL asserts pinned; the opt-in's two new asserts are its own);
  preprocess compare: the header's 2 landed source + 2 test includers identical; ppcheck same; tracker (sandbox) exactly EXPECTED_MOVES.tsv.
- **Landing:** HEADERS/ first, relabel.tsv, then both rows (UNITS.tsv: 0x0085C310 kind S of owner 0x0085C190). Independent of pdcbE / pdcbG.
