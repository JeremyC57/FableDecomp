# BEH67 run uPC (land_scripted, PRIORITY beh67): 0x0073D9A0 ported + respelt, 0x0073FC10 ported onto the typed CModeBase view, 0x0073FCB0 (held uPS) re-gated as a thin ??_G row
One run (folds the earlier uIA): the thin row 0x0073FCB0 includes 0x0073FC10, whose vftable names 0x0073D9A0's new self, so the three land together.
| row | old self | new self | sets | form |
|---|---|---|---|---|
| 0x0073D9A0 | ?IsAllowingPlayerSpecialMovementMoves@CModeCarryingStandBase@@QAE_NXZ (global, non-virtual; row-local empty struct) | ?IsAllowingPlayerSpecialMovementMoves@CModeCarryingStandBase@NCreatureMode@@UBE_NXZ | FableWin 0x024B90E0 (one PDB) | port (R522-7) onto the typed view |
| 0x0073FC10 | ??0CModeCarryingPlateStand@NCreatureMode@@QAE@AAVCThing@@@Z | unchanged | Ego_r + FableWin | port: NO_CONTAINERS flat view -> the 0x0073FCE0 typed macro set |
| 0x0073FCB0 | ?CModeCarryingPlateStand_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z (made-up free stand-in) | ??_GCModeCarryingPlateStand@NCreatureMode@@UAEPAXI@Z | FableWin (one PDB) | thin row on 0x0073FC10 (beh66 uPS, comment amended) |
- Model: CModeCarryingStandBase (no engine header) declared in both rows as 0x0073FC10 declares it, on CModeStandBase (CMODESTANDBASE + _ACTIVATE / _DEACTIVATE /
  _PASS22_VTABLE, CANIMFILTEROFGROUP_INLINE_CTOR, CMODEBASE_VIRTUALS), with its overrides FrameUpdate (slot 3, 0x008D88A0), OnDeactivate (slot 6, 0x008D8960),
  IsAllowingPlayerSpecialMovementMoves (slot 9, 0x0073D9A0) and a protected pure GetHoldingAnimIndex (slot 12: _purecall in retail 0x01267400); CModeCarryingPlateStand
  overrides it (protected, MBEJXZ, 0x008D6540). evidence/VFTABLE_slot12.txt.
- 0x0073FC10's code is unchanged: every defined symbol of the ported object hashes equal to HEAD's object (evidence/SYMEQ_port_vs_head.txt, 16 / 16 EQ). Only the
  vftable relocations change (real slot names instead of the flat view's).
- relabel.tsv: 0x0073FCB0 `scalar deleting destructor' (graded with the relabelled oracle).
## Gates
- vland --recheck-landed, strict headers + strict leaf, on a symlink shadow with the ported 0x0073FC10 (the thin include must see it): 0x0073D9A0 MATCH + PASS,
  0x0073FC10 RELOCATION_MATCH + PASS, 0x0073FCB0 RELOCATION_MATCH + PASS (logs/vland_s1.log).
- pk_all against main HEAD: 0x0073D9A0 EQ 0 / NEQ 0 (no other symbol); 0x0073FC10 EQ 7 / NEQ 0; 0x0073FCB0 EQ 8 / NEQ 0.
- vtgate2 (logs/vtgate2_extra.txt): ??_7CModeCarryingPlateStand 13 / 13 OK, ??_7CModeCarryingStandBase 13 / 13 OK, ??_7CAnimFilterOfGroup OK. The one BAD line is
  the ??_ECAnimFilterBase pick-any note, which HEAD's 0x0073FC10 object already carries (the ??_G copy symeq 2bac4ed7ec7e = HEAD / uHV; RN67-2's waiver).
- s_unit_check --objdir: unit 0x0073FC10 + 0x0073FCB0 OK (DEF checked); the 3 FAILs are HEAD's other units.
- Link census (logs/LINK_census.txt; the 33 landed sources naming CModeCarrying* + the 3 rows, VC7.1 link): HEAD 2 LNK2005 (RemoveAllModes, the 0x0073FCE0 / 0x0073FD80
  Option S pair). Post adds one: ??0CModeCarryingPlateStand (0x0073FCB0 thin row against its owner 0x0073FC10, the RN66-4 form). Every new external of the rows has a
  self or a binding line except ?OnDeactivate@CModeCarryingStandBase (TABLE_CHANGES add) and the 0x0073D9A0 respell (SELF_SYMBOLS).
- land_check pre (no-claim): PASS. wsweep: 0 missing. Witness sim: 2 / 2 table lines reproduced (leaf 1, slot 1).
- Tracker: 0x0073D9A0 agree_unverified -> agree_pdb, 0x0073FCB0 agree_unverified -> agree_pdb (0x0073FC10 stays agree_pdb).
- Drift: the three row sources, 0x0073FCE0, the headers used, and the self / binding lines equal main HEAD.
## Table lines (reloc_bindings)
- add `?OnDeactivate@CModeCarryingStandBase@NCreatureMode@@UAEXXZ` 008d8960 witness 0073fc10 (slot 6; FableWin + Ego_r publics). No delete, no respell.
- DERIVED_TABLE_CHANGES_proposed.tsv: 5 slot lines of ??_7CModeCarryingPlateStand (witness 0073fc10; GetType 0073fc90, GetAnimFilter 0073fca0, GetHoldingAnimIndex
  008d6540, FrameUpdate 008d88a0, IsAllowingPlayerSpecialMovementMoves 0073d9a0), each the target's own self. slotscreen 4 / 5 ok against HEAD; the 5th conflicts only with
  0x0073D9A0's old self, which this run respells (post-landing it is the self). The ??_ECModeCarryingPlateStand line is not proposed. Included in the tracker sim (no move).
- self_symbols respells: 0x0073D9A0 and 0x0073FCB0 (SELF_SYMBOLS.tsv); the old made-up 0x0073FCB0 name is referenced nowhere else.
- 0x0073FCE0 (CModeCarryingGoodsStand on CModeStandBase): vtgate2 on its HEAD object, ??_7CModeCarryingGoodsStand 12 / 12 OK; no slot-12 gap there.
