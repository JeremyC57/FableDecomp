# CXD_D12_DefinitionArrays_1

Base: f164ee5f526d2c3d801e06e6e454160f281e231c

17 proposals across 21 records. Four unresolved. The tracker inputs match 4618c31b, with 13 standin and eight split_unknown. Pending check passed against 1,382 ledger lines and kit reservation passed. All proposed names demangle with llvm-undname. The 004788ca automation entry was screened out. No edits, header claims, builds or measured moves.

## Definition copies

The four P1 blocking-definition callers converge on the two-PDB assignment operator at 00461bb7. The environment and ability vector assignments at 00472eda and 004788ca call their own element copy constructors and assignment operators. The ring cleanup at 004e3088 has an inbound call from 004e2f56 and uses the same 16-byte element family as 004e3047. The distinct 14-byte stride in 004e5f70 matches CEngineGraphic, which forms the vector inside CReplaceableMeshes at CReplaceableMeshDef +28h. 004e60ca is the old-storage cleanup for this assignment.

## Nested records and sorting

The 0047c250 label suggests a definition pair, but the +0ch copy through 0047ba50 identifies a vector of CHeroLogBook::CQuestObjectiveDesc. The full field order matches CHeroLogBook::CQuestDesc. At 004d2620 the two lower sort helpers reached through 004d24f0 require the float and CCharString specialization. At 004e6d8a the exact FableWin Insert signature matches both the 004d9d2f registration pair constructor and 004e40c3 vector append.

The 004da6c8 entry releases the two definition pointers of NHitLocations::CHitLocation. Its caller 004e1c5c advances by 1ch bytes. Ego_r records the 24-byte location followed by a long in CTCHitLocations' pair element. The 004e6dd2 vector destructor calls that same loop, and FableWin has the pair destructor at 01c3f58a with its deleting wrapper at 01c3f4e5. The pair and its first member have identical field-cleanup requirements. Coordinate the exact site with P2 and P3 because the loop spans the pair and the plain member destructor could be inlined.

## Ownership

The reservation scan covered 61 addresses. P1 controls 00461b98, 00461d0d, 00461d2c, 00463bdb and 004e5f51. P2 controls 004e6dd2. P3 controls 00473023, 004734b7, 00478751, 004787f6, 00478a02, 00478a1e, 0047ba50, 004b8bb0, 004d0420, 004d0590, 004d2240, 004d24f0, 004d9d2f, 004dbde1, 004e1c5c, 004e3047, 004e40c3, 004e6088, 004ebace, 0099b720 and 0099ec30. These are dependency or evidence rows. Refresh pending decisions, caller coverage, producer reservations and tracker before attempting proof.

## Additional address references

- 0047a770  `??1CHeroLogBookEntry@CHeroLogBook@@QAE@XZ`  
  one-pdb:FableWin. FableWin 01a4e350. Destroys Content, AbbreviatedName and Name as CWideString fields at +8, +4 and +0. Ego_r CHeroLogBookEntry layout and typed range destruction 0047baf0 agree.
- 0047b5c0  `??$_Construct@VCHeroLogBookEntry@CHeroLogBook@@V12@@std@@YIXPAVCHeroLogBookEntry@CHeroLogBook@@ABV12@@Z`  
  std. Placement copy of the three wide strings at 0, 4 and 8 via 0099b720. The enclosing CHeroLogBook scope and element type are established by 0047b670 and 0047b6c0.
- 004b8130  `??$_Construct@VCActivateQuestInfo@CQuestManager@@V12@@std@@YIXPAVCActivateQuestInfo@CQuestManager@@ABV12@@Z`  
  std. Placement copy of a 12-byte activation record in the 004b8190 typed CQuestManager::CActivateQuestInfo range family. The string copy calls 0099ec30.
- 004b82f0  `??$_Construct@VCQuestCard@CQuestManager@@V12@@std@@YIXPAVCQuestCard@CQuestManager@@ABV12@@Z`  
  std. Placement copy of a 16-byte CQuestCard, including the two string copies at 0099ec30. CQuestManager::CQuestCard list clear at 004b8bb0 supplies the exact nested type.
- 004d0d60  `??$__pop_heap_aux@PAU?$pair@MVCCharString@@@std@@U12@V?$CKeyPairCompareLess@MVCCharString@@@@@std@@YIXPAU?$pair@MVCCharString@@@0@00V?$CKeyPairCompareLess@MVCCharString@@@@@Z`  
  std. Forwards the displaced pair to 004d0590 heap adjustment. The float key and CCharString mapped value agree with the same module's typed heap construction 004d0c40.
- 004db72d  `??0?$list@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@1@@Z`  
  std. 004e3401 constructs CTCDExplosiveTrail::ComponentTraps at +1ch using this allocator-taking constructor. Ego_r gives the pair<CIntelligentPointer<CThing>,long> value. The sentinel allocation is 14h bytes.
- 004dd6d4  `??$__copy_ptrs@PAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@0@PAU10@00ABU__false_type@0@@Z`  
  std. Passes the result, random-access tag and null distance pointer to 004dbde1. That helper copies mutable pairs of CCharString and CTCBase::CRegisteredTCInfo.
