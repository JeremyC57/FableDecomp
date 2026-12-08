# BEH67 run uHV (land_scripted, PRIORITY beh67 Hover chain): 0x00743D40 ported onto its PDB destructor spelling, 0x00744130 / 0x007441A0 respelt as thin ??_G rows
One run: the two thin rows call 0x00743D40's new self, so the three land together (the uJB port + respell form).
| row | old self | new self | sets | form |
|---|---|---|---|---|
| 0x00743D40 | ??1CModeHoverBase@NCreatureMode@@QAE@XZ (row-local novtable model, CModeBase with a v00 stand-in, local std::vector / std::list) | ??1CModeHoverBase@NCreatureMode@@UAE@XZ | FableWin 0x024C06C0 (one PDB) | port: implicit dtor, typed CModeBase view, NF542 emitter |
| 0x00744130 | ?CModeHoverNormal_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z (made-up free stand-in) | ??_GCModeHoverNormal@NCreatureMode@@UAEPAXI@Z | FableWin 0x024C0680 (one PDB) | thin row on the ctor 0x00744040 |
| 0x007441A0 | ??_GCFilteredEventContainer_007441a0@@QAEPAXI@Z (made-up class) | ??_GCModeWalkInAllDirections@NCreatureMode@@UAEPAXI@Z | Ego_r 0x00756DE0 + FableWin 0x024C0980 | thin row on the Alloc 0x00744160 |
- Type records (Ego_r + FableWin): `~CModeHoverBase`, `~CModeHoverNormal`, `~CModeWalkInAllDirections` are all `public virtual compiler-generated` -> R1: no destructor is
  declared; 0x00743D40 is the implicit one, emitted pick-any.
- 0x00743D40 model: CModeHoverBase declared row-locally (no engine header models it; as landed 0x00744040 / 0x00744160) on the typed CModeBase view (CMODEBASE_VIRTUALS +
  CMODEBASE_INLINE_DTOR + DRAGONBASE_LIFETIME_PASS29 + CANIMFILTEROFGROUP_INLINE_CTOR, the 0x008CC310 set), members typed at retail offsets from Ego_r (CHoverState,
  CRadialArea spelled from the PDB), the shared STLport vector / list with FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE (retail calls _List_base::clear out of line, 0x00742290).
- Emitter finding (RULINGS_NEEDED RN67-1): VC7.1 defines an implicit member at its first use and compiles it under the inline_depth in force there. With the qualified
  call only inside the inline_depth(0) region the member destructors stay calls under an EH frame (43 v 111, evidence/DIFFER_inline_depth_region_43v111.txt); an
  unreferenced `inline` use before the region (no code emitted) gives the retail 111 bytes. Both helpers are marked `Fidelity: scaffolding`.
- Thin rows (the 0x0073FD80 / 0x008E3700 / 0x00900DC2 form): `#include` of the owner, no code of their own. relabel.tsv: both `scalar deleting destructor'
  (0x00744130 was `scalar_deleting_destructor'; 0x007441A0's class was CFilteredEventContainer_007441a0); graded with the relabelled oracle names, no STANDIN_LEAF WARN.
## Gates
- vland --recheck-landed, strict headers + strict leaf: 3 / 3 RELOCATION_MATCH + PASS (HEAD tests unchanged), no WARN (logs/vland_s1.log).
- pk_all against main HEAD bindings (FR=/home/user/FableDecomp): 0x00743D40 EQ 3 / NEQ 0; 0x00744130 EQ 8 / NEQ 0; 0x007441A0 EQ 3 / NEQ 0. Column 2: ??_GCAnimFilterBase
  EQ_AMBIG (EQ 0x00834CD0, NEQ 0x00429A45) in 0x00743D40's object, which HEAD's object did not emit: NF532-4, symeq 2bac4ed7ec7e = the copy landed 0x00744040 /
  0x00744160 / 0x0073FC10 emit (evidence/SYMEQ_pickany.txt): waiver asked (RN67-2). The thin objects define exactly HEAD's owner objects' symbol sets.
- vtgate2 (logs/vtgate2.txt): ??_7CModeBase 12 / 12, ??_7CModeHoverNormal 16 / 16, ??_7CModeWalkInAllDirections 16 / 16, ??_7CAnimFilterOfGroup OK. BAD lines are the ??_E
  pick-any notes only (??_ECAnimFilterBase, ??_ECAnimFilterNoGroup; the ??_G copies symeq 2bac4ed7ec7e, as HEAD's owners).
- s_unit_check --objdir (logs/s_unit_check.txt): units 0x00744040 + 0x00744130 and 0x00744160 + 0x007441A0 OK (DEF checked); the 3 FAILs are HEAD's other units.
- Link census (logs/LINK_census.txt; every landed source naming CModeHoverBase / CModeHoverNormal / CModeWalkInAllDirections, 45 HEAD objects + the 3 rows; VC7.1 link):
  HEAD 2 LNK2005 (the IsPosInArea pair 0x008EBB50 / 0x008EBC90). Post adds 3: the two Option S owner pairs (??0CModeHoverNormal, ?Alloc@CModeWalkInAllDirections; RN66-4's
  thin-row form, one FableWin compiland) and ??1CModeBase@CTCCreatureModeManager@@UAE@XZ (the INLINE_DTOR pick-any copy against 0x00739E20's strong row: HEAD's 0x008CC310
  and 0x00863110 already give the same pair; RN67-3). No LNK2005 on ??1CModeHoverBase (0x00744040 / 0x00744160 only declare it).
- land_check pre (no-claim): PASS. wsweep: every line the rows witness is present or changed by TABLE_CHANGES.
- Tracker (with TABLE_CHANGES and the derived lines): 0x00743D40 split_unknown -> agree_pdb, 0x00744130 agree_unverified -> agree_pdb, 0x007441A0 standin -> agree_pdb.
  Witness sim: 3 / 3 RELOCATION_MATCH, 0 rows with a missing pair, control reproduced.
- Drift: every row source, owner source, header, self line and binding line the run touches equals main HEAD.
## Table lines (reloc_bindings deletes / respells for account B)
- replace `?clear@?$list@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@@std@@QAEXXZ` -> `?clear@?$_List_base@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@V?$allocator@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@@std@@@std@@QAEXXZ`
  00742290 witness 00743d40 (the STLport spelling, as 0x00AEC840 / 0x005356A0 / 0x00669B50; the old line was a made-up one-argument std::list).
- delete `?CModeHoverNormal_Destruct@@YIXPAX@Z` 00743d40 (witness 00744130); delete `??1CEventContainer_00743d40@@QAE@XZ` 00743d40 (witness 007441a0).
- add `??1CModeHoverBase@NCreatureMode@@UAE@XZ` 00743d40 witness 00744130 (the uJB self-line form).
- DERIVED_TABLE_CHANGES_proposed.tsv: 5 slot lines of ??_7CModeWalkInAllDirections (witness 007441a0), each the target's own self; slotscreen 5 / 5 ok; no tracker move. The
  ??_E lines (??_ECAnimFilterNoGroup, ??_ECModeBase) are not proposed. No descriptive line, no header edited.
