# PLAN4 kit P4A_F1B: F1's signature corrections with binders: 23 selves take their two-source PDB parameter / return / access spellings (23 tracker moves, gated)

Staged and gated; nothing is landed. PLAN4 agent A, round 10: the second kit of the F1 PDB-hint family (rows whose landed name has the PDB
method name but a wrong signature), the part F1A left: parameter types (pointer -> reference, const, long -> bool, enum), return types and
access, most of them with binders. Placement follows R11 (both PDB name sets give the spelling; the address needs tier A, or tier B plus an
independent check: a vftable slot of the hint class (VSLOT) or a caller match (CALLMATCH)).

- Gated on origin tip 1f101c8cbf (`logs/gate_P4A_F1B.log`). The last line is `KIT_P4A_F1B_GATES_PASS` (run 3).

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

### Binders and owners (17, no self change; their callee declarations and calls follow the new spellings)
- 0x004189C2 Run and 0x00418B7A ~CMainGameComponent (Shutdown, protected: same class); 0x004197B3 (`??_GCMainGameComponent`, a thin row of
  0x00418B7A: no text change, owner for the include gate, LEAFEQ under the Shutdown map).
- 0x00703590 CThingObject::DrawPreparePrimitivesForRendering (GetCarriedPositionInfo: const, references); 0x0072ED10 OnActionUse
  (OnActionUseMain: private, same class; passes `*house`); 0x00830DD0 InitialiseMovementSpeeds (RandomiseMovementSpeed: protected, same
  class; float&); 0x007ED2C0 GiveBeer::OnActionUse (Drink ctor, references); 0x008C55B0 ScorpionCharge::FinishAction (ScorpionChargeStrike
  ctor, references); 0x008E9950 UpdateWeaponState (SetChangeOfWeapon: private, same class).
- 0x009387C0 MoveToSeatAndSitDown (same class) and 0x0090FDB0 CAIStateGroup_MinionSitAtSchool::Update (MoveToSeat: protected; MinionSitAtSchool
  derives from CAIStateGroup_UsesSeat). 0x0090FDB0 includes the shared engine/EMovementType.h and spells its two movement values
  AI_MOVEMENT_RUNNING (5) / AI_MOVEMENT_WALKING (3) instead of the old `long` literals.
- 0x0098F350 CThreadedFile::AddObject (passes `*this`); 0x00A2F2D0 C3DMeshStats::LoadBinary (passes `in`).
- 0x009D5440 OnFileReadBegin and 0x009D5B60 WaitUntilFinished (SetupBuffer, private: same class); 0x009D5970 (a row itself) calls SetupBuffer
  from CBankFileAsyncEntry; 0x009D6060 BeginReadData and 0x009D6100 BeginReadDataAutoAlloc (SetupRead, private: same class; pass `*data.GetPtr()`).
- 0x00944470 (the CAIFilter_ShouldStillBeWorkingInWarehouse ctor) emits the class vftable whose slot 0 is 0x009444E0: its local model's
  `operator()` becomes const, so the slot names the new self.
- Binders come from the census pairs (every pair whose target is a row address), not reloc_bindings.tsv.
- **Friend line (PDB access proof, the P4A_C7A precedent):** `CBankFileAsyncData::SetupBuffer` is private in both PDBs (`AAE`) and retail
  CBankFileAsyncEntry::SetupRead 0x009D5970 (another class) calls it, so the row's and 0x009D5970's CBankFileAsyncData models declare
  `friend class CBankFileAsyncEntry;`. Every other private / protected callee here is called from its own or a derived class.
- **Model notes:** adding `virtual` gives a row-local model a vptr: where the model spelled it as a `void* __vftable` word that word goes
  (0x006C0810); 0x006E0470's lead pad shrinks 0x1C -> 0x18. 0x00662850 returns `CDefPointer<const CMaterialDef>` by value through the shared
  engine/CDefPointer.h (the class return travels as the hidden pointer: same `ret 4` bytes); 0x006116C0 returns the callee's component.
  Unused `long` / `int` parameters that the PDBs spell `bool` are unnamed bools (same bytes).

## Table, descriptive, T3
- **TABLE_CHANGES: 13 `replace` lines**, each the binder-witnessed line of a respelt self, old spelling -> the PDB spelling (same target,
  same witness). Step 3: 0 misses, multi-target 44 -> 44. Step 3c: 1021 -> 1021.
- **RESIDUAL_OK: 12 lines.** Step 3b's text census finds each old `Class::member` in sources and tests outside the kit; for every one the
  compiled census of step 3d finds 0 landed objects that define or reference the old symbol, and the text hits are comments, other overloads
  (copy constructors, the 0x007055D0 GetCarriedPositionInfo overload, the 0x008D0250 two-argument ctor) or standalone behaviour tests
  (include no row source, link no row object). Each line names its files.
- **DESCRIPTIVE: 1 add**, 0x00A10720 `?WordWrap_TokenizeW@@YIHPBGPAPAG@Z`, basis `best-evidence:pdb-name-wchar-mangling` (the 0x00A5FAC0
  precedent; R6b: the basis cites the PDB name, no insufficient-evidence note). The row's catalog flags carry no `/Zc:wchar_t`, so the PDB's
  `_W` cannot be built; the result letter is the PDB's `H` (int). The tracker counts it agree_descriptive.
- **T3_ADD: 13 lines** (below). T3 lines fixed: none (no T3 line names a respelt self's old spelling; nf290 names 0x009387C0, whose self
  already has its PDB spelling since S2_STX: a strike candidate for the coordinator, not edited here).

## Scope: the 35 F1 signature rows (plus 0x00A10720 and 0x00948D40)
| kind | screened | passed | failed (measured) | dropped before the gate (T3) |
|---|---:|---:|---:|---:|
| F1 signature / binder rows of `c7/f1sel_info.tsv` | 34 | 22 | 6 | 6 |
| F1 `_W` hint 0x00A10720 (catalog-flag check: no /Zc:wchar_t) | 1 | 1 | 0 | 0 |
| F1 conflict 0x00948D40 (`B!`) | 1 | - | - | identity T3 line |

The brief's 35th row is 0x00802420 (const `GetTargetedPos` calling the non-const CTCBase::GetTargetedThing), left out since F1A: its callee's
spelling would change (no cascade).

Measured failures (lane probe or gate, one T3 line each): 0x0055D4D0 (vptr padded to 8 by a double member: NEQ), 0x007234C0 (`long` flags
compile `sar`, retail `shr`: NEQ), 0x007327B0 (engine/CTCBase.h's default branch has no vptr: NEQ), 0x00965F30 (CThingObject is not a
CThing in engine/CThingObject.h's default branch: C2440). Gate run 1 measured two more as cascades and dropped them: 0x00723570 (its base
call's table line at 0x006AF700 has a second landed binder 0x00759900: step 3d ORPHAN) and 0x008CFF60 (the landed 0x008D4740 already defines
the private ctor strongly). Dropped before probing: 0x008BFA60 / 0x008BFAC0 / 0x008BFB20 (the PDB `0` back-reference makes the second
parameter CThingCreatureBase&: binder and base ctor models change), 0x00A91180 / 0x00A92740 (const parameter, non-const callee), 0x005D9430
(template CDefPointer return with a same-TU stand-in).

## Gates (run 3 at 1f101c8cbf: KIT_P4A_F1B_GATES_PASS)
- Run 1 stopped at 3b / 3d (0x00723570's base line had the second binder 0x00759900; residual text census needed RESIDUAL_OK). Run 2 stopped at
  step 6 (owner 0x00944470's vtgate2 verdict changed, an improvement: VT_ACCEPT below). Rows 0x00723570 and 0x008CFF60 were dropped between
  runs 1 and 2 (T3 lines).
- Step 1: include_gate clean (0x004197B3, the thin row of 0x00418B7A, is an owner).
- Step 3: 13 replace lines, 0 misses; self_symbols 6 added, 17 replaced; descriptive 1 added. Step 3c: 1021 -> 1021. Step 3d: 21 old
  spellings leave; 0 landed objects outside the kit define or reference any of them. Step 3b: 12 residual text hits, each in RESIDUAL_OK.
- Step 4: regrade 41 / 41 strict (headers + leaf); HDR_AS_HEAD lists every row and owner. Bare / missing `// Leaf:` lines completed on 17 files.
- Step 5: pk_all EQ 40, NEQ 0. 3 no-home copies listed, unbooked and unreached (0x00662850's inline CDefPointer<const CMaterialDef> ctor,
  dtor and Release). Bookings 0.
- Step 6: vtgate2 7 objects, 6 OK (owners unchanged from HEAD), 1 as VT_ACCEPT records: 0x00944470 (improvement only: its vftable slot 0,
  0x009444E0, reads OK under the new const self; HEAD's object reads that slot BAD against the new self; the two local CIntelligentPointer
  stand-in vftables read "retail vftable not found" exactly as at HEAD). `logs/vt_00944470.expected` and `logs/vthead_00944470.txt` kept.
- Step 6b: 0 clashes, 4 HEAD debt (unchanged); new-self definers (N4_TOOLS3): 0 landed objects outside the kit define any of the 23 new selves.
- Step 7d: LEAFEQ PASS for every row and owner (self and callee maps). Step 7b: owner link LNK2005 / LNK1169 lines 2 v HEAD 2, 0 gained (the
  HEAD `??1CMainGameComponent` pair of 0x004197B3 / 0x00418B7A, a thin row and its parent; no LNK1169 apart from LNK2005).
- Step 8: moves 23, expected 23; 0 addresses gain a spelling outside EXPECTED_MOVES.
- N1_TOOLS3 lines: NEQ 0, bookings 0, listed copies 3. Multi-target 44 -> 44, none new.

## Vftable emitters not in the kit (VSLOT rows)
The landed `??_7` emitters of the VSLOT rows' classes (ctor rows: 0x00606D20, 0x0052AB20 / 0x00666090, 0x006BF8A0, 0x006C9FE0,
0x006DFF30, 0x0072A630, 0x007DE4A0, 0x00BFB590) were compiled at HEAD: their vftables are already BAD for other reasons (tables too short to reach the row's slot, or
stand-in slot names) and none names a respelt row's old spelling in its slot, so none changes; 0x00BFB590's slot 8 already spells the new
`?Load@CLocalDetailPrimitiveMeshZSpriteBatch@@UAE_NAAVCDataInputStream@@@Z` and now agrees with the self. Only 0x00944470 named an old self
(owner above).

## Landing
- **Queue subject:** `land: P4A_F1B twenty-three F1 rows take their two-source PDB signatures (references, const, bool, enum and return types) with their binders (23 moves)`
- **Body:** `Twenty-two F1 rows (R11 tier A, or tier B with a vftable-slot or caller check) and 0x00A10720 (PDB name in the default wchar_t mangling) respell their selves in place; 17 binders and owners follow, 13 binder-witnessed table lines take the PDB spellings, one friend line rests on PDB access, and 13 rows that would cascade or measured NEQ go to T3. Gated at 1f101c8cbf, 23 tracker moves.`
