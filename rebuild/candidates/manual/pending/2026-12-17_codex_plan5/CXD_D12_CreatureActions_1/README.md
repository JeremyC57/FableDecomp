# CXD_D12_CreatureActions_1

Base: f164ee5f526d2c3d801e06e6e454160f281e231c

Nine proposals across 22 records. Thirteen unresolved. Tracker inputs match 4618c31b, showing 19 standin and three split_unknown. All nine names demangle and passed the pending check against 1,436 ledger lines. Kit reservation passed. The 45 reference rows include producer contacts. No source edits, header claims, builds or measured moves.

## Four map leads

The CRegionMinimap surface lives at +0x24 in Ego_r. 0066c7a0 checks its data field and tail calls 009f2e20 CSurface::Uninitialise. Both PDBs give ReleaseSurface, Ego_r 006a1800 and FableWin 02185fb0. The P2 binder 00829d90 still calls FreeData. This owner conflict screened the row out of automation, so its input line is carried forward here once for coordination.

Retail RTTI puts 0067f5b0 at 0125b9b0 slot 2 on NHitLocations::CPhysicalPrimitiveMesh and 0067f740 at 0125ba4c slot 2 on CPhysicalPrimitiveCylinder. They return their respective class-name literals 0125b9e0 and 0125ba7c. Both PDBs name the two methods GetToken. The matching sphere at 0067f6e0 remains separate in automated preproof. 006922e0 at 0125c1a0 slot 2 on NCreatureAction::CActionEventRemoveObject returns CARRYTHINGREMOVE at 0125c1b4. Ego_r 00518c20 and FableWin 01db41c0 identify GetHook. For the three screened-out records without a shared header, coordinate guarded virtual declarations and vtable checks with the class owners.

## Other contacts

The CThing helpers call P3 00410de0 and 0040f020. 0066a1c0 requires a typed 00719cb0 caller and binds P3 00669b50. The 00696830 animation reset should be coordinated with P2 00693030 and CXD_C10_CountedPointerOperations_1 at 00696560. Also check raw calls at 00693d90 and 00693ecb in the constructors 00693c70 and 00693dc0. The manager method follows the camera control update in retail and Ego_r, and both PDB signatures preserve const. Refresh tracker, pending and reservation checks with the producer lanes before attempting caller closure.

## Additional address references

- 006607fd  `??$GetTC@VCTCCreatureNavigation@@@CThing@@QAE_NPAPAVCTCCreatureNavigation@@@Z`  
  one-pdb:FableWin. FableWin 01dab710. CTCCreatureNavigation.h maps TCI_NAVIGATION to interface key 7. Retail tests that key on CThing +0x20 and searches the map at +0x44 before filling the output pointer.
- 00660dd8  `??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAVCTCVillageMember@@@Z`  
  one-pdb:FableWin. FableWin 01d7dd80. CTCVillageMember.h and ETCInterfaceType.h identify TCI_VILLAGE_MEMBER as 35. The key 0x23 occurs in both the bit test and map lookup before the output write.
- 006977f0  `?GetCameraResolutionAtPos@CGameCameraManager@@QBEMABVC3DVector@@@Z`  
  pdb. Ego_r 006be0f0 after UpdateCreatureControlAngleXY, FableWin 02202a10. At retail 00697760 precedes this method. It reads the camera at +4 and uses GetFOV 00a0beb0 to compute the view span at the distance to the passed position.
