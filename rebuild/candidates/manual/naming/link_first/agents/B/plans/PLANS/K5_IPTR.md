# K5_IPTR THE INTELLIGENT POINTER BASE (00a01b10, 00a01b50): READY, 50 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD. Can be built after K5 or beside it: no common row and no changed header. No header changes in this kit.

The kit gives the members of CBaseIntelligentPointer one name each: 00a01b10 `??0CBaseIntelligentPointer@@QAE@XZ`, 00a01b50 `?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ`, 00a01b90 `?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z`, 00a01c10 `??1CBaseIntelligentPointer@@UAE@XZ`. The rows had local pointer models; they now use engine/CIntelligentPointer.h, as it is, with a cast of GetPItem() or a row specialization of CIntelligentPointer<T> (A's ruling), so that the tables get their true names.

Every row is graded with its new text, every landed test was run with it, and the target of every call and data reference was compared with retail. lmpre.sh: 0 new models. selpick.sh: 0 STOP, 0 LOOK. vtpre.sh: all class tables OK. split.py: no name that is right today becomes split.

**Names of OPEN.tsv with one name after this kit: 1 (00a01b10).** 00a01b50 has one binder left, 00699090 (account C; the right line is with the coordinator), and closes when that row lands.

## For the builder

- descriptive_names.tsv: no line changes.
- 006a31d0, 006a3300, 00748d80 and 00809d60 had their models in a namespace of their own. They now instantiate the std:: function under the name that their landed callers bind.
- 008da690 and 008da890 are new texts on engine/NCreatureMode_CModeScreamerAggressive.h and engine/NCreatureMode_CModeDrained.h, 008d79a0 and 008df310 on engine/NCreatureMode_CModeScreamerSuperAttack.h and engine/NCreatureMode_CModeJackOfBladesFlash.h, after the landed 008da410 and 008da7a0.
- 008c0900 and 008f3100: the copy of GetSubDef<CWeaponDef> is byte for byte as at HEAD.
- `#pragma optimize("s", on)` stands around the specialization in the rows whose class has a deleting destructor that retail compiled for size, and `class CBaseObject; #pragma optimize("", on)` behind it. In 0093e8c0 the constructor (0093e7e0, not compiled for size) is defined after it.
- Sources of the drafts: account C's proven blocks (agents/C/plans/C7/blocks/rows, 40 of the 50 rows) and the RS3, RS5 and RS6 texts were read for names and shapes. The texts here were written again on the shared header.

## Rows (50)

Text of every row: `<plans>/src_K5_IPTR/<address>.cpp`. All landed tests are unchanged and PASS.

- 005be119 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 0065935e RELOCATION_MATCH; self stays; other name for the callee 004ab8f0 00a01b50
- 0065f152 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 006a31d0 RELOCATION_MATCH; self `??$__uninitialized_copy@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@PAU12@@std@@YIPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@PAU10@00ABU__false_type@0@@Z`; other name for the callee 00a01b10 01238c6c 00a01b50 00a01b90. Name bound by the caller 006a3a70
- 006a3300 RELOCATION_MATCH; self `??$__adjust_heap@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z`; other name for the callee 00a01b50 00a01b90 00a01b10 01238c6c 006a2e20 00a01c10. Name bound by the callers 006a34a0 006a3520
- 006c17b0 RELOCATION_MATCH; self `?SetOwnedByPlayer@CTCBuyableHouse@@QAEX_N@Z`; other name for the callee 00a01b50
- 006e1080 RELOCATION_MATCH; self stays; other name for the callee 00a01b50 0125a26c
- 006e4bd0 RELOCATION_MATCH; self stays; other name for the callee 00a01b10 01238c6c 00a01b50 00a01b90. Own name as at HEAD: no caller and no PDB name
- 007004b0 RELOCATION_MATCH; self stays; other name for the callee 00a01b10 01238c6c 01264bac 00701c90
- 00748d80 RELOCATION_MATCH; self `??$remove_copy_if@PAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@PAU12@VCDeadDangerThing@?A0x@@@std@@YIPAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@0@PAU10@00VCDeadDangerThing@?A0x@@@Z`; other name for the callee 00a01b50 00a01b90. Name bound by the caller 00747c70
- 00771660 RELOCATION_MATCH; self `?OnCreate@CTCOpinionSource@@UAEXXZ`; other name for the callee 00a01b50
- 00809d60 RELOCATION_MATCH; self `??$remove_copy_if@PAVCTargetPoint@NPlayerTargeting@@PAV12@V?$CFilter_Bind2@VCThingFilter_IsInFOV@@VCTargetPointFilter_IsStealableStockItem@?A0x@@@@@std@@YIPAVCTargetPoint@NPlayerTargeting@@PAV12@00V?$CFilter_Bind2@VCThingFilter_IsInFOV@@VCTargetPointFilter_IsStealableStockItem@?A0x@@@@@Z`; other name for the callee 006a7380 00a01b50 007f4fc0 00a01b90. Name bound by the caller 00804020
- 0082c5e0 RELOCATION_MATCH; self stays; other name for the callee 00a01b10 01237f1c 00a01b50 00a01b90. Own name as at HEAD: no caller and no PDB name
- 00852c40 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 00852fd0 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 00853580 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 00859d80 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 00866d80 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 008b7350 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 008c0900 RELOCATION_MATCH; self stays; other name for the callee 00a01b50 01238c6c
- 008d0200 RELOCATION_MATCH; self `?UpdateThingAttachment@CGameScriptThing@@UAEXXZ`; other name for the callee 00a01b50 008cffe0
- 008d06c0 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 008d0960 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 008d09d0 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 008d0a40 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 008d0ac0 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 008d0b30 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 008d46a0 RELOCATION_MATCH; self `?IsEqualTo@CGameScriptThing@@UBE_NABVCScriptThing@@@Z`; other name for the callee 00a01b50
- 008d79a0 RELOCATION_MATCH; self stays; other name for the callee 00861d00 00a01b50 004c9b80
- 008da690 RELOCATION_MATCH; self `?OnDeactivate@CModeScreamerAggressive@NCreatureMode@@UAEXXZ`; other name for the callee 00a01b10 01238c6c 00a01c10 00861d00
- 008da890 RELOCATION_MATCH; self `?FrameUpdate@CModeDrained@NCreatureMode@@UAEXXZ`; other name for the callee 0073ac50 0073a6e0 00a01b10 01238c6c 00a01c10
- 008df310 RELOCATION_MATCH; self `?OnDeactivate@CModeJackOfBladesFlash@NCreatureMode@@UAEXXZ`; other name for the callee 00a01b50 004c9b80
- 008f3100 RELOCATION_MATCH; self stays; other name for the callee 00a01b50 004c08c0 01238c6c
- 0090cb80 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 0090fb60 RELOCATION_MATCH; self stays; other name for the callee 00a01b10 0125a858 00a01b90 00a01b50 00a01c10
- 00930e20 RELOCATION_MATCH; self stays; other name for the callee 00a01b50
- 00937d20 RELOCATION_MATCH; self stays; other name for the callee 00a01b10 0123e7d8 00a01b90 00a01b50 00a01c10
- 00937f70 RELOCATION_MATCH; self stays; other name for the callee 00a01b10 0123e7d8 00a01b90 00a01b50 00a01c10
- 0093e8c0 RELOCATION_MATCH; self `?IsRunnable@CAIStateGroup_VillageTaskTorch@@UAE_NXZ`; other name for the callee 0128b088 00a01b50 004c08c0
- 0094bdf0 RELOCATION_MATCH; self `?IsStillValid@CAIStateGroup_MinionHawkingFromStall@@UBE_NXZ`; other name for the callee 00a01b50
- 0094c900 RELOCATION_MATCH; self stays; other name for the callee 00a01b50 01244344
- 0094e6b0 RELOCATION_MATCH; self stays; other name for the callee 00a01b10 0123e7d8 00a01b90 00a01b50 00a01c10
- 00954220 RELOCATION_MATCH; self `?IsStillRunnable@CAIStateGroup_MazeRangedCombat@@IAE_NXZ`; other name for the callee 00a01b50
- 00956b00 RELOCATION_MATCH; self stays; other name for the callee 00a01b10 0123e7d8 00a01b90 00a01b50 00a01c10
- 009575c0 RELOCATION_MATCH; self stays; other name for the callee 00a01b10 01237f1c 00a01b90 00a01b50 00a01c10
- 0095e350 RELOCATION_MATCH; self stays; other name for the callee 0095e6d0 00a01b50 00a01b10 0123e7d8 00a01b90 00a01c10
- 00967180 RELOCATION_MATCH; self stays; other name for the callee 00a01b50 007b9f60 00a01b90 00a01c10
- 0096e540 RELOCATION_MATCH; self stays; other name for the callee 004a96f0 00a01b50 00a01b90 00a01c10
- 0096f180 RELOCATION_MATCH; self stays; other name for the callee 0096f260 00a01b10 01237f1c 00a01b90 00a01b50 00a01c10
- 0097b780 RELOCATION_MATCH; self stays; other name for the callee 00a01b50

Lines table: `<plans>/K5_IPTR_lines.tsv` (50 self, 50 source, 50 test, 130 call, 0 flags, 50 kind, 64 binding, 16 move, 20 stays_open).

## Names that stay open after this kit

- 004a96f0 stays: 004dabbc binds ??0CIntelligentPointer@@QAE@PAVCThing@@@Z 004daee9 binds ??0CIntelligentPointer@@QAE@PAVCThing@@@Z 0078839a binds ??0CIntelligentPointer@@QAE@PAVCThing@@@Z 00789238 binds ??0CIntelligentPointer@@QAE@PAVCThing@@@Z
- 004ab8f0 stays: 00658f41 binds ?IS_THING_ALIVE@@YI_NABV?$CIntelligentPointer@VCThingAICreat 0065fbe1 binds ?IS_THING_ALIVE@@YI_NABV?$CIntelligentPointer@VCThingAICreat 0065ac83 binds ?IS_THING_ALIVE@@YI_NABVCBaseIntelligentPointer@@@Z 0065c36e binds ?IS_THING_ALIVE@@YI_NABVCBaseIntelligentPointer@@@Z
- 004c08c0 stays: 0080f5e0 binds ?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@J 008db620 binds ?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@J 008e9460 binds ?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@J 008f5060 binds ?GetDummyObject@CTCGraphicAppearance@@QAE_NABVCCharString@@J
- 004c9b80 stays: 006e11f0 binds ?Kill@CThing@X_006e11f0@@QAEX_N@Z
- 005be119 stays: 0059b6e8 binds ?GetInventoryShoppingValidity@CTCInventoryBase@NInventory@@U
- 0073a6e0 stays: 006e3180 binds ?GetCurrentMode@CModeComponent@@QAEPAUCMode@@XZ 007fda20 binds ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@NCre 0080e400 binds ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@NCre 00789e60 binds ?GetCurrentMode@CTCModeOwner@@QAEPAUCMode@@XZ
- 0073ac50 stays: 008d9530 binds ?BaseFrameUpdate@CModeBerserk@@QAEXXZ 008d9350 binds ?FrameUpdate@CModeBase@@QAEXXZ 008da610 binds ?FrameUpdate@CModeBase@@QAEXXZ 008dff50 binds ?FrameUpdate@CModeBase@@QAEXXZ
- 007b9f60 stays: 00969470 binds ?GetJug@CTCTavernBar@@QAE?AUCIntelligentPointerObject@@J@Z
- 00861d00 stays: 008d6a10 binds ?DragonRearUpBase_861d00@@YIXPAUCModeDragonRearUp@@@Z
- 008cffe0 stays: own self binds ?InitFromThing@GameScriptThingNative@@QAEXABVCBaseObject@@@Z
- 00a01b50 stays: 00699090 binds ?get@Sub100@@QAEPAUInner@@PAUScopedGuard@@@Z. account C has the row
- 00a01b90 stays: 008110a0 binds ?SetPItem@CBaseIntelligentPointer@@QAEXPAX@Z 0084ae00 binds ?SetPItem@CBaseIntelligentPointer@@QAEXPAX@Z 0084b010 binds ?SetPItem@CBaseIntelligentPointer@@QAEXPAX@Z 00982320 binds ?SetPItem@CBaseIntelligentPointer@@QAEXPAX@Z. the rest is in IPTR_LATER.tsv
- 00a01c10 stays: 004dcd2b binds ??1CIntelligentPointer@@QAE@XZ 006c1be0 binds ??1CIntelligentPointer@@QAE@XZ 006e1e60 binds ??1CIntelligentPointer@@QAE@XZ 006dd6c0 binds ??1CMember_00a01c10@@QAE@XZ. the rest is in IPTR_LATER.tsv
- 01237f1c stays: 00857e40 binds ??_7CConstIntelligentPointer@@6B@ 00857f30 binds ??_7CConstIntelligentPointer@@6B@ 00858030 binds ??_7CConstIntelligentPointer@@6B@ 005ed440 binds ??_7CIntelligentPointer@@6B@
- 01238c6c stays: 007c6760 binds ??_7CCreatureIntelligentPointer@@6B@ 004ab270 binds ??_7CIntelligentPointer@@6B@ 004cbfb0 binds ??_7CIntelligentPointer@@6B@ 0062ef60 binds ??_7CIntelligentPointer@@6B@
- 0123e7d8 stays: 00666090 binds ??_7CCreaturePointer@@6B@ 00693c70 binds ??_7CCreaturePointer@@6B@ 007a09b0 binds ??_7CCreaturePointer@@6B@ 006624f0 binds ??_7CIntelligentPointer@@6B@
- 01244344 stays: 00830360 binds ??_7CBuildingPointer@@6B@ 00831f80 binds ??_7CBuildingPointer@@6B@ 0094d020 binds ??_7CBuildingPointer@@6B@ 00843790 binds ??_7CIntelligentPointerBuilding@@6B@
- 0125a26c stays: 006dff30 binds ??_7CIntelligentPointerEmitter@@6B@
- 0125a858 stays: 00719d50 binds ??_7CIntelligentPointer@@6B@ 00719dd0 binds ??_7CIntelligentPointer@@6B@ 007b85f0 binds ??_7CIntelligentPointer@@6B@ 007eb2d0 binds ??_7CIntelligentPointer@@6B@
- 01264bac stays: 00812890 binds ??_7CIntelligentPointer@@6B@

## Copies: homes that go from strong to pick-any, or get a name that other rows define

- 006a31d0 (`std::__uninitialized_copy`, vector of pair<long, CIntelligentPointer<CThing> >) goes to the std:: name as a pick-any copy. 006a3a70 and 006a3cd0 define it too; both copies are equal to the home (same.py on the objects of HEAD).
- 006a3300 (`std::__adjust_heap`) goes from strong to pick-any; 00748d80 and 00809d60 (`std::remove_copy_if`) were pick-any already. No row outside the kit defines the new name of any of the three.
- 006a3300 now carries a copy of 006a2e20 (`std::__push_heap`), equal to the home.
- Differing copies that stand at HEAD and stay byte for byte as they are: 00771660 (00771890, 00450e3a, 004538eb), 008b7350 (004854af, 00485815), and GetSubDef<CWeaponDef> in 008c0900 and 008f3100. The kit gives none of these addresses a new name.
- No new differing copy comes in. 006e1080 brings in the deleting destructor of CIntelligentPointer<CParticleEmitter> and 0093e8c0 that of CIntelligentPointer<CVillageTaskTorch>; both are equal to retail (006548a5, 008fea5d), through the pragma named above.

## Overlaps

- B_IPTR_1 (B7's waiting kit): no common row and no common header.
- Account A's research: RS6 has texts for 0065935e 007004b0 008d0200 0094c900 0095e350 0096f180 0097b780; RS3 and RS5 for 006e1080 007004b0 00771660 0090fb60 00937d20 00937f70 0093e8c0 0094c900 0094e6b0 00956b00 009575c0 0095e350 0096f180. A leaves them out when this kit has landed.
- RS6 names the callee 00787c07 of 0097b780 `M@C00787c07`, the made-up name of its home. HEAD's `?Reset@CTCTrap@@QAEXXZ` is better and stays here.

## Not in this kit

- `<plans>/IPTR_LATER.tsv`: 24 rows that bind only 00a01b90 or 00a01c10 under another name. Neither address is in OPEN.tsv.
- 00699090: account C.
- (2026-12-23, SR28) 008c0900 and 008f3100 take src2/008c0900.cpp and src2/008f3100.cpp instead of the src_K5_IPTR texts: 0078b230 and 007c0690 by their real names as well. See O2_3C in KITS2.md.

## Lines that HEAD has and the drafts drop

The local models of the pointer, and in the rewritten rows those of the class, its base, CThing and the component map, with the comment lines that describe them. The old Leaf lines of the renamed rows are replaced. In 0090cb80 00930e20 0094bdf0 00967180 0096e540 0097b780 the comment on the converting assignment goes, because the pointer class of the header does it. No line of a row's own code goes without its counterpart.
