# GEN_HAND_1: hand-named self renames: the unsigned __int64 persist vector, one primitive-iterator vector row and three singles

Hand kit: each new source is written on the shared headers, compiled at the row path, and its leaf equals the landed leaf (bytes and relocation shape).

**The unsigned __int64 vector of CPersistContext::TransferVector.** The landed models named the element differently in each row.
- PDB names (Ego_r.pdb + FableWin.pdb): TransferVector<unsigned __int64> 0x006192F0, GFSerialiseVectorBinaryIn 0x00619130, GFSerialiseVectorBinaryOut
  0x00612D30, clear 0x00616C30, resize(n) 0x00618F80, CPersistTraits<unsigned __int64>::TransferBinaryIn 0x0044B890 (Ego_r.pdb + Ego_d.pdb).
- DESCRIPTIVE: resize(n, x) 0x00618EF0, spelt as its caller 0x00618FD0 binds it.
- Evidence: CTCInventoryMap::OnSerialise 0x00606300 (landed) already calls 0x006192F0 with the PDB spelling; the vtable the text arms store is
  CPersistContext_TransferableVector<unsigned __int64>; every element access is 8 bytes.

**vector<CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator>.** DESCRIPTIVE: erase 0x00BBD7B0; callers 0x00BBCF70, 0x00BBD1A0 and 0x00BBD200 follow.

**Singles.**
- 0x0081A650 `__uninitialized_copy` over CTextureMorphEntry, DESCRIPTIVE (spelt as 0x0081D0B0 binds it). Its other caller 0x0081C270 belongs to LF23.
- 0x0094B330 `operator==(const CBaseObject*, const CIntelligentPointer<CThingBuilding>&)`: a FableWin.pdb name with a best-guess placement, recorded in
  `placement_guesses.tsv`. It is in ai_state_group_go_to_pub.obj beside IsStaffed. Nothing calls the retail copy.
- 0x00616870: generated link-only name ForwardCall_00616870 (no name evidence).

**Corrected names.** 0x006192F0 was `Transfer<CTeleportUIDRecord>`, 0x00618F80 was `vector<EWeaponClass>::_Umove`.

**Class-rename rule.** Every old spelling here is a stand-in or a wrong label of its own row; no invented class is replaced across rows. The CExpressionSet and C3DVertex2 families, where one is, are in GEN_HAND_1C.

**Side moves.** Four addresses outside the 11 selves settle once their callers bind the right spelling: 0x00617FD0, 0x00BBD950, 0x00BBDD40 and the vftable 0x0125718C.

**Catalog names.** ORACLE_EDITS.tsv gives the auto-re-candidates name of every renamed row.

**Tests.** 0x00616C30 and 0x0094B330: identifiers only. All others unchanged.

## Landing
- Queue subject: `land: hand-named renames for the unsigned __int64 persist vector, a primitive-iterator vector and three singles (GEN kit GEN_HAND_1)`
- Body: `6 selves take PDB names, 3 take descriptive names from their callers, one PDB name is a recorded placement guess (0x0094B330) and one row gets a generated link-only name (0x00616870). Sources move to the shared headers; every leaf keeps its bytes.`
