# PLAN4 kit P4A_F1B: F1's signature corrections with binders: 23 selves take their two-source PDB parameter / return / access spellings (23 tracker moves, gated)

Staged and gated; nothing is landed. PLAN4 agent A, round 10: the second kit of the F1 PDB-hint family (rows whose landed name has the PDB
method name but a wrong signature), the part F1A left: parameter types (pointer -> reference, const, long -> bool, enum), return types and
access, most of them with binders. Placement follows R11 (both PDB name sets give the spelling; the address needs tier A, or tier B plus an
independent check: a vftable slot of the hint class (VSLOT) or a caller match (CALLMATCH)).

- Gated on origin tip GATEDAT (`logs/gate_P4A_F1B.log`). The last line is `KIT_P4A_F1B_GATES_PASS` (run RUNNO).

**Tracker moves: 23** (EXPECTED_MOVES.tsv = the tracker dry run = gate step 8; no address gains a spelling outside it).

| tracker moves | count |
|---|---:|
| agree_unverified -> agree_pdb, R11 tier A | 1 (0x00A241E0) |
| agree_unverified -> agree_pdb, R11 tier B + VSLOT | 9 |
| agree_unverified -> agree_pdb, R11 tier B + CALLMATCH | 12 |
| agree_unverified -> agree_descriptive (0x00A10720, the PDB name in VC7.1's default wchar_t mangling; descriptive line, R6b basis) | 1 |
| per kit (P4A_F1B) | 23 |

## Rows: 23 respelt selves (all in place; no source renamed, no shared header changed)

| row | new self (Ego_r + FableWin) | was | R11 | check |
|---|---|---|---|---|
| 0x004175E5 | `?Shutdown@CMainGameComponent@@IAEXXZ` | `?Shutdown@CMainGameComponent@@QAEXXZ` | B | CALLMATCH 0x004189C2 |
| 0x006116C0 | `?ConstructScreen@CTCInventoryMap@@UAEPAVCComponent@NUISystem@@PAV23@@Z` | `?ConstructScreen@CTCInventoryMap@@QAEXJ@Z` | B | VSLOT CTCInventoryMap@77 |
| 0x00662850 | `?PeekPMaterial@CThingCreatureBase@@UBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ` | `?PeekPMaterial@CThingCreatureBase@@QAEXPAJ@Z` | B | VSLOT CThingPlayerCreature@58 |
| 0x006C0810 | `?OnSerialise@CTCBuyableHouse@@UAEXAAVCPersistContext@@_N@Z` | `?OnSerialise@CTCBuyableHouse@@QAEXPAVCPersistContext@@_N@Z` | B | VSLOT CTCBuyableHouse@1 |
| 0x006CA120 | `?OnSerialise@CTCHero@@UAEXAAVCPersistContext@@_N@Z` | `?OnSerialise@CTCHero@@QAEXPAVCPersistContext@@J@Z` | B | VSLOT CTCHero@1 |
| 0x006E0470 | `?DrawPreparePrimitivesForRendering@CTCDParticleEmitter@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | `?DrawPreparePrimitivesForRendering@CTCDParticleEmitter@@QAEPAVCBaseObject@@J@Z` | B | VSLOT CTCDParticleEmitter@11 |
| 0x00705B00 | `?GetCarriedPositionInfo@CTCCarryable@@QBE_NAAVC3DPositionInterpolator@@AAVC3DOrientationInterpolator@@M@Z` | `?GetCarriedPositionInfo@CTCCarryable@@QAE_NPAVC3DPositionInterpolator@@PAVC3DOrientationInterpolator@@M@Z` | B | CALLMATCH 0x00703590 |
| 0x0072A620 | `?GlobalUpdate@CTCActionUseBuyOrSteal@@UAEX_N@Z` | `?GlobalUpdate@CTCActionUseBuyOrSteal@@QAEXH@Z` | B | VSLOT CTCActionUseBuyOrSteal@26 |
| 0x0072E940 | `?OnActionUseMain@CTCActionUseBuyHouse@@AAEXABVCTCBuyableHouse@@J@Z` | `?OnActionUseMain@CTCActionUseBuyHouse@@QAEXPAVCTCBuyableHouse@@J@Z` | B | CALLMATCH 0x0072ED10 |
| 0x007DE530 | `?OnSerialise@CTCWallMount@@UAEXAAVCPersistContext@@_N@Z` | `?OnSerialise@CTCWallMount@@QAEXPAVCPersistContext@@_N@Z` | B | VSLOT CTCWallMount@1 |
| 0x00830260 | `?RandomiseMovementSpeed@CThingAICreature@@IAEXAAM@Z` | `?RandomiseMovementSpeed@CThingAICreature@@QAEXPAM@Z` | B | CALLMATCH 0x00830DD0 |
| 0x00843510 | `??0CCreatureAction_Drink@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | `??0CCreatureAction_Drink@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | B | CALLMATCH 0x007ED2C0 |
| 0x008C4F50 | `??0CCreatureAction_ScorpionChargeStrike@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | `??0CCreatureAction_ScorpionChargeStrike@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | B | CALLMATCH 0x008C55B0 |
| 0x008E9850 | `?SetChangeOfWeapon@CModeStrafe@NCreatureMode@@AAEXPBVCThing@@@Z` | `?SetChangeOfWeapon@CModeStrafe@NCreatureMode@@QAEXPAVCThing@@@Z` | B | CALLMATCH 0x008E9950 |
| 0x009385F0 | `?MoveToSeat@CAIStateGroup_UsesSeat@@IAE_NW4EMovementType@@@Z` | `?MoveToSeat@CAIStateGroup_UsesSeat@@QAE_NJ@Z` | B | CALLMATCH 0x009387C0 |
| 0x009444E0 | `??RCAIFilter_ShouldStillBeWorkingInWarehouse@@UBE_NXZ` | `??RCAIFilter_ShouldStillBeWorkingInWarehouse@@UAE_NXZ` | B | VSLOT CAIFilter_ShouldStillBeWorkingInWarehouse@0 |
| 0x0098F0F0 | `?AddObject@CThreadedFileManager@@QAEKABVCThreadedFileObjectDesc@@AAVCThreadedFile@@@Z` | `?AddObject@CThreadedFileManager@@QAEKABVCThreadedFileObjectDesc@@PAVCThreadedFile@@@Z` | B | CALLMATCH 0x0098F350 |
| 0x009D52D0 | `?SetupBuffer@CBankFileAsyncData@@AAE_N_N@Z` | `?SetupBuffer@CBankFileAsyncData@@QAE_N_N@Z` | B | CALLMATCH 0x009D5440 |
| 0x009D5970 | `?SetupRead@CBankFileAsyncEntry@@AAEXKAAVCBankFileAsyncData@@KKKW4EThreadedFilePriority@@@Z` | `?SetupRead@CBankFileAsyncEntry@@QAEXKPAVCBankFileAsyncData@@KKKW4EThreadedFilePriority@@@Z` | B | CALLMATCH 0x009D6060 |
| 0x00A10720 | `?WordWrap_TokenizeW@@YIHPBGPAPAG@Z` | `?WordWrap_TokenizeW@@YIJPBGPAPAG@Z` | A | tier A (both PDBs' object order) |
| 0x00A241E0 | `?SetXboxMemoryPool@CMeshDataBank@@QAEXV?$CCountedPointer@VCXboxBufferMemoryPool@@@@_N@Z` | `?SetXboxMemoryPool@CMeshDataBank@@QAEXV?$CCountedPointer@VCXboxBufferMemoryPool@@@@J@Z` | A | tier A (both PDBs' object order) |
| 0x00A2E860 | `?LoadBinary@C3DMeshVolume@@QAE_NAAVCMemoryDataInputStream@@PAVCMovableResourceMemoryPool@@@Z` | `?LoadBinary@C3DMeshVolume@@QAE_NPAVCMemoryDataInputStream@@PAVCMovableResourceMemoryPool@@@Z` | B | CALLMATCH 0x00A2F2D0 |
| 0x00BFB210 | `?Load@CLocalDetailPrimitiveMeshZSpriteBatch@@UAE_NAAVCDataInputStream@@@Z` | `?Load@CLocalDetailPrimitiveMeshZSpriteBatch@@QAE_NPAVCDataInputStream@@@Z` | B | VSLOT CLocalDetailPrimitiveMeshZSpriteBatch@8 |
