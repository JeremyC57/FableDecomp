# Account B (Codex): the next 50 closest parked rows (owner order, 2026-12-03)

Owner: "give me a new set of the closest 50 parked rows other than the ones codex just handed back, and include naming rules and
guidelines and headers so codex gets it correct the first time with no added naming debt / queues".

The goal of this round: every row lands **once**, with the right name and the shared headers, so nothing goes onto the naming queue,
the T3 port queue, HEADER_QUEUE or descriptive_names without a basis. The last round (park50) landed 31 rows, but account A's audit had
to fix 7 of them afterwards; section 6 lists what went wrong so it does not happen again.

## 1. The rows

`ROWS.tsv` (this folder) has 60 rows. **Ranks 1-50 are yours** (claimed for account B in COORDINATION_CLAIMS.tsv and marked
`reserved (acctB next50 ...)` in UNMATCHED_ROWS.tsv). Ranks 51-60 are **reserves**: take one only to replace a row you find is not a
separate function, is already landed, or is the interior of another row. Write the swap in your RESULTS.tsv and the claims file.

How they were picked: every parked UNMATCHED row except account B's park50 50 and the excluded ones (not a function start, inside another
extent, terminal, CRT asm). Ranked by the **recorded** evidence: recorded matches first (5), then rows whose notes count 2-3 differing
sites, then equal-length or near-equal-length DIFFERs by length delta, then size. This is a ranking from records, not a fresh measurement,
so **step 1 is to re-grade every row at HEAD** and write the measured distance (masked positional differences + length overhang, your
park50 metric) into RESULTS.tsv before you start authoring.

Columns:

| column | meaning |
|---|---|
| `closeness` | the evidence behind the rank |
| `self_status_at_head` | the tracker status of the row's own address today (callers already bind it when not `absent`) |
| `self_spellings_landed_callers` | the spellings landed rows already use for this address |
| `pdb_spelling` | **the PDB name landed callers already bind to this address. When it is set, it is the row's self, whatever the catalog says** (relabel the catalog line) |
| `name_work` | what naming the row needs (see section 3) |
| `class_header` | the shared engine header for the row's class (`(none: class X)` = no header yet: see section 4) |
| `draft_includes` | the engine headers the closest draft already includes |
| `draft_local_models_with_header` | **classes the closest draft defines locally although `rebuild/include/engine/<Class>.h` exists. Every one must be replaced by the header** (30 of the 50 drafts have at least one) |
| `held_match_blocker` | for the 5 recorded matches: why they were held (audit 2026-11-28 HELD_MATCHING.tsv) |
| `draft` | the closest version on record (a starting point, not a requirement) |

Families worth doing together (one unit each): the GetAllThingsInRoughArea / GetAllTCsInRoughArea template instances (ranks 1, 60,
reserves), the CIntelligentPointer vector insert/fill helpers (ranks 26-29), CTriangleStripifier2 (7, 46), CParticleMorphs (5, 38),
NCameraModes (8, 36, 37).

## 2. Before you start

- Merge `FullDecomp` into `FullDecomp-B` first (A landed fixes to your park50 rows today; HEAD tracker: agree_pdb 33,061, agree_std 5,398).
- Read `CLAUDE.md` "Working rules", `docs/pipeline/ASM_RULES.md`, `rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (the gates
  and their rulings, one page) and `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md` "Names right the first
  time" and the 2026-11-20 anonymous-namespace scaffolding decision.
- One retail address = one name, everywhere. Before naming anything, look at what landed rows already bind at that address:
  `rebuild/oracles/reloc_bindings.tsv`, `rebuild/oracles/self_symbols.tsv`, and the tracker record (`naming_status.py --dump-rec`).

## 3. Naming rules (no new naming debt)

Every name the row emits (its own symbol, every callee, every global, every vftable slot, every function-local static) must end the
round in one of these states, checked with `tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py` on every row (PASS, or DESC for a
registered descriptive name; never FAIL; DEBT only for a callee that was already open at HEAD with the same spelling):

1. **A PDB name, exact spelling.** Sources, in order: `ghidra_out/egor_pdb_names.tsv` (Ego_r, search by name, not by address: its
   addresses are not retail's), `ghidra_out/fablewin_pdb_names.tsv`, `ghidra_out/egod_pdb_names.tsv` and
   `ghidra_out/egod_carved_names.tsv` (Ego_d; VC10 Dinkumware, so std spellings differ), `ghidra_out/struct_layouts_egor.tsv` /
   `fable_types.h` for members. **A name found in one PDB set is proven** (owner 2026-11-30): use it with no descriptive line.
   Match the PDB's namespace, const, access, calling convention and parameter types exactly (the mangled form must be identical).
2. **Already bound by landed rows.** If `pdb_spelling` is set in ROWS.tsv, or reloc_bindings has a PDB spelling for the address, use
   it. Never add a second spelling for an address (that opens a split).
3. **A best-guess name** only when no PDB, FSE (`refs/fse_api_manifest.json`), EgoCore, string or sibling-repo source names it: retail's
   style for that class and module, saying what the function does, with a `rebuild/oracles/descriptive_names.tsv` line (address,
   exact mangled symbol, basis, note). The descriptive line must carry the **exact spelling the object emits**, including
   anonymous-namespace forms (`?A0x...`) and function-local statics (`?x@?1??Func@...@4...`).
4. **Never** `sub_`, `vfunc_NN`, `VirtualNN_`, `CVtable_<addr>`, `FUN_`, `DAT_`, `Unproven`, `_<addr>`, `struct T` stand-ins in landed
   code, and never a best guess over a proven name. 20 of the 50 catalog names are placeholders or descriptive (`_global::...`,
   `_gapscan::sub_...`, `vfunc_...`); `name_work` says which. Their catalog line is relabelled in the same landing (CATALOG.tsv /
   relabel.tsv), so the catalog, self_symbols and the row's `// Leaf:` agree.
5. **Landed names you prove wrong** go into the batch's `NAME_FIXES.tsv` (address, old, new, two sources). Do not respell landed
   rows outside your units.
6. Folded COMDATs (one address, two PDB names from different classes): leave the existing binding, list it (NF520).
7. EH funclets: catalog name `_global::Unwind@<addr>` and the standard funclet header with the `funclet block offset 0x<n>` Grade line
   (see any landed funclet, e.g. `rebuild/src/compiled/01/21/`).

## 4. Headers (no new header debt)

- Model every class with `#include "engine/<Class>.h"` (nested names: `engine/NCameraModes_CBase.h`). **Never** a local
  `struct T { char pad[...]; }` or a local copy of a class that has a header: the strict lander rejects it, and it is the main source of
  later port work. `draft_local_models_with_header` lists the ones in each draft.
- A header that lacks a member, method or ctor gets it **add-only**, inside a new `#ifdef FABLE_RETAIL_<CLASS>_<WHAT>` opt-in that the
  row defines before the include, when the addition could change other includers' bytes. Prove every includer equal (includer closure
  graded, stratified objeq sample) and attach the HEADERS diff (a/ b/ prefixes against the current headers).
- A class with no header (`(none: class X)`): generate one with `tools/decomp_pipeline/gen_class_headers.py` from the PDB layout
  rather than a row-local model, and census every landed row with a same-named local class (RHP37-3).
- Layout changes need `lane_tools/layout/laymove.py` lines with numeric offsets; sizeof must stay equal.
- Size-optimised rows: `#pragma optimize` goes **after** the includes. If a header copy then differs, the size body goes in a header
  opt-in, not around the includes (that was 0x00490494 and 0x0064A9C8 last round).
- Use an existing header opt-in when one already provides the retail form (search the header for `FABLE_RETAIL_`), instead of a
  row-local helper (that was 0x0064FDB4 / `FABLE_RETAIL_NPLAYERGUI_GFTOSCREEN_BOX_PASS23` last round).
- An emission harness class is allowed only in the EXTRA_RULES anonymous-namespace scaffolding form, marked
  `// Fidelity: scaffolding, not retail`.

## 5. Source form and gates

- Byte purity: no `__asm` / `naked` / `_emit`; `volatile` only where retail used it; no typed-in retail addresses or strings.
- Behaviour tests use the real classes and headers.
- Gates per unit (RULES_DIGEST has the details): vland non-strict and strict (`LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1
  LANDVERIFY_STRICT_RELOCS=1`) RELOCATION_MATCH/MATCH with the test PASS; `crawl/purity.py` genuine; `pk_all --leaf` with 0
  leaf-referenced NEQ (gained reach-y copies EQ via `--addrs`); definer link with 0 new duplicates (planted control stated first);
  `name_gate.py` PASS/DESC; table re-derive + `apply_table --dry`; tracker dry run with EXPECTED_MOVES written **before** the run and 0
  new splits; T3_PULL for any T3_PORT_QUEUE line naming a unit row or target.
- Do not change gate tools (`name_gate.py`, `naming_status.py`, `land_check.py`, validators) in a landing commit. If a tool is wrong,
  put the change in its own `tools:` commit with the reason, so account A can review it before it is trusted.

## 6. What account A's audit had to fix in park50 (do not repeat)

| row | problem | right form |
|---|---|---|
| 0x01212472 | funclet catalog name `Unwind01212472`, no funclet header: graded the whole 445-byte parent | `_global::Unwind@01212472` + funclet header + block-offset Grade line (landed by A, e2259884b0) |
| 0x00490494, 0x0064A9C8 | `#pragma optimize` wrapped the includes | pragma after the includes; size bodies through a header opt-in |
| 0x0064FDB4 | row-local GFToScreen | the existing `FABLE_RETAIL_NPLAYERGUI_GFTOSCREEN_BOX_PASS23` opt-in |
| 0x00A1CC30 | descriptive lines used plain spellings; the row emits `?A0x79f76f80` anonymous-namespace spellings | descriptive line = the exact emitted spelling |
| 0x00A1D6E0 | function-local static `?output_world@?1??CalculateNavigableWidthOfLine@...` had no name line | register it (descriptive with basis, or PDB) |
| 0x00A53C50 | local emission-harness class outside the scaffolding form | EXTRA_RULES anonymous-namespace scaffolding, marked |
| tools | `name_gate.landed_self` trusted `self_symbols` for prefix leaves (R507-4 says the Leaf line decides) | no gate edits inside a landing |

## 7. Hand back

Per row in `RESULTS.tsv` (this folder, as in park50): rank, address, measured distance at HEAD, outcome (LANDED / HELD), final self
spelling, its name source (PDB set / landed / descriptive basis), headers used or changed, tests, and for a held row the exact blocker
and the fix it needs. Land on `FullDecomp-B` in batches under `rebuild/candidates/manual/batches/2026-12-0x_next50_*` with the same
evidence as park50; account A merges and re-audits.

ROWS table (ranks 1-60; `*` = reserve):

| rank | address | catalog | len | closeness | name | header | local models to replace |
|---|---|---|---|---|---|---|---|
| 1 | 0x007C2D10 | GetAllThingsInRoughArea<CThing,std::vector<CThing*,std::allo | 752 | recorded match | confirm catalog name in a PDB set | - | C2DBoxI C2DExtentsI CTCCreatureModeManager CThing CThingFilter_IsNot CThingFilter_ShotsToCheckForCollisionWith CThingFilter_SolidToThing |
| 2 | 0x00888A60 | _global::CEnvironmentThemeSetDay_BuildDay | 1024 | recorded match | `?Build@CEnvironmentThemeResourcePallette@NEnvironmentInternal@@QAEXABVCGameDefinitionManager@@ABVCEnvironmentDef@@ABUCEnvironmentLookupTexture@2@@Z` | engine/CEnvironmentThemeResourcePallette.h | CBlendedEnvironmentTheme CDefPointeeBase CDefinitionManager CEnvironmentThemeDaySetDef CEnvironmentThemeResourcePallette CGameDefinitionManager |
| 3 | 0x00848020 | CCreatureAction_UseWallMount::?PerformAction@CCreatureAction | 1248 | recorded match | confirm catalog name in a PDB set | engine/CCreatureAction_UseWallMount.h | CContextSensitiveItemDef CDefClassBase CDisplayEngine CPlayerGui CSubtitleRenderer CTCInventoryItem CTCWallMount CThing |
| 4 | 0x0087D590 | CCreatureAction_InterruptableMidAttackAutoTurn::Initialise | 1280 | recorded match | confirm catalog name in a PDB set | engine/CCreatureAction_InterruptableMidAttackAutoTurn.h | C3DVector CAnimComponentCombatMisc CAnimationEntry CCombatActionBase CCombatAction_GenericStrikeResponseKnockdown CCreatureAction_InterruptableMidAttackAutoTurn CDisplayEngine CEngine CRGBColour CRightHandedSet CTCCombat CTCPhysicsBase CThing |
| 5 | 0x00816AC0 | _global::CParticleMorphs_PopulateFromDefinitions | 1360 | recorded match | search: catalog name is a placeholder/descriptive | - | CArmourDef CDefClassBase CDefinitionManager CGameDefinitionManager CHitLocationDef CHitLocationsDef CTCBase CTCHitLocations CThing |
| 6 | 0x00803540 | CTCTargetingPlayer::UpdateTargetedPositionRandomWalk | 1120 | 2 recorded diff units | `?UpdateTargetedPositionRandomWalk@CTCTargetingPlayer@@IAEXXZ` | engine/CTCTargetingPlayer.h | - |
| 7 | 0x00F3E120 | CTriangleStripifier2::FindBestStartVertex | 1411 | 2 recorded diff units | confirm catalog name in a PDB set | engine/CTriangleStripifier2.h | - |
| 8 | 0x00873E10 | NCameraModes::CPCMouseLook::Update | 2400 | 2 recorded diff units | confirm catalog name in a PDB set | engine/NCameraModes_CPCMouseLook.h | - |
| 9 | 0x00981410 | _global::AIAction_InteractWith | 2704 | 3 recorded diff units | `?AIAction_InteractWith@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@VCThingAICreature@@@@VCCharString@@H_N@Z` | engine/CAIStateGroupBase.h | - |
| 10 | 0x00C52C40 | CEngineInternalPrimitiveParticleGroup::GetRenderLayerMask | 80 | length delta 0 (DIFFER 75v75) | confirm catalog name in a PDB set | engine/CEngineInternalPrimitiveParticleGroup.h | - |
| 11 | 0x00C5E2C0 | _gapscan::sub_00c5e2c0 | 272 | length delta 0 (DIFFER 102v102) | search: catalog name is a placeholder/descriptive | - | - |
| 12 | 0x0099F570 | _global::operator+ | 144 | length delta 0 (DIFFER 130v130) | `??H@YI?AVCCharString@@ABV0@0@Z` | - | - |
| 13 | 0x009F18F0 | _global::CircularBuffer_Read | 176 | length delta 0 (DIFFER 166v166) | `?GetData@CGameEventDataPackage@@QAEXJPAX@Z` | engine/CGameEventDataPackage.h | - |
| 14 | 0x00AD8AF0 | _global::TreeNodes_HaveIntersection | 320 | length delta 0 (DIFFER 188v188) | search: catalog name is a placeholder/descriptive | - | CVertexGroupBlock |
| 15 | 0x00844600 | CCreatureAction_Read::PerformAction | 224 | length delta 0 (DIFFER 222v222) | confirm catalog name in a PDB set | (none: class CCreatureAction_Read) | CCreatureActionBase CMainGameComponent CPlayerGui CSubtitleRenderer CThing CThingCreatureBase |
| 16 | 0x00C590E0 | _gapscan::sub_00c590e0 | 224 | length delta 0 (DIFFER 217v217) | search: catalog name is a placeholder/descriptive | - | - |
| 17 | 0x00864FF0 | CTCCreatureHitNotification::DrawHitNotification | 240 | length delta 0 (DIFFER 227v227) | `?DrawHitNotification@CTCCreatureHitNotification@@QBEXABVCEnginePrimitivePrepareInfo@@@Z` | engine/CTCCreatureHitNotification.h | CDefinitionManager CEnginePrimitive CEnginePrimitivePrepareInfo CEnginePrimitiveWeaponTrail CGlobalDef CIEngine CTCCreatureHitNotification CThing CWorld |
| 18 | 0x00903F30 | CScriptGameResourceObjectScriptedThing::FollowPreCalculatedR | 256 | length delta 0 (DIFFER 254v254) | confirm catalog name in a PDB set | engine/CScriptGameResourceObjectScriptedThing.h | - |
| 19 | 0x00C72D00 | _gapscan::sub_00c72d00 | 256 | length delta 0 (DIFFER 256v256) | search: catalog name is a placeholder/descriptive | - | - |
| 20 | 0x00C77C80 | CReverbProcessor::UpdateLineAndTapLengths | 272 | length delta 0 (DIFFER 259v259) | confirm catalog name in a PDB set | (none: class CReverbProcessor) | - |
| 21 | 0x008100D0 | _global::Create | 288 | length delta 0 (DIFFER 280v280) | `?Create@CTCDExplosiveTrail@@SIPAVCThing@@JABVC3DVector@@0PBV2@@Z` | engine/CTCDExplosiveTrail.h | C3DVector CBaseClass CBaseClassNonCopyable CRightHandedSet CTCDExplosiveTrail CTCParamsPhysicsBase CThing CThingManager CWorldMap |
| 22 | 0x00927910 | _global::Sort_MergeHeap | 400 | length delta 0 (DIFFER 276v276) | search: catalog name is a placeholder/descriptive | - | - |
| 23 | 0x0067E290 | CDegradableDef::Transfer | 592 | length delta 0 (DIFFER 273v273) | confirm catalog name in a PDB set | engine/CDegradableDef.h | - |
| 24 | 0x00C74EE0 | _global::Math_IsPrimeNumber | 128 | length delta 1 (DIFFER 96v95) | search: catalog name is a placeholder/descriptive | - | - |
| 25 | 0x007BBC9F | _global::CTCPhysicsRigidBody_ApplyForce | 299 | length delta 0 (DIFFER 299v299) | search: catalog name is a placeholder/descriptive | - | C3DVector CTCPhysicsRigidBody CThing |
| 26 | 0x007AFE20 | std::vector<CIntelligentPointer<CThingAICreature> >::_M_fill | 304 | length delta 0 (DIFFER 302v302) | confirm catalog name in a PDB set | (none: class std) | - |
| 27 | 0x00793370 | _global::Vector_InsertRange_CBaseIntelligentPointer | 352 | length delta 0 (DIFFER 300v300) | search: catalog name is a placeholder/descriptive | - | C3DVector CTCDivineWrath |
| 28 | 0x007981B0 | _global::StdVector_ExpandAndCopy_CBaseIntelligentPointer | 352 | length delta 0 (DIFFER 300v300) | search: catalog name is a placeholder/descriptive | - | C3DVector CTCUnholyPower |
| 29 | 0x007B9B40 | _global::vector_Insert_Pair_SmartPtr | 464 | length delta 0 (DIFFER 302v302) | search: catalog name is a placeholder/descriptive | - | - |
| 30 | 0x00CBE5F0 | _global::Particle_CalcTargetPosition | 163 | length delta 1 (DIFFER 113v114) | search: catalog name is a placeholder/descriptive | - | C3DVector CScriptThing |
| 31 | 0x00A112F0 | CMatrix3x4::TransformPlane | 320 | length delta 0 (DIFFER 316v316) | confirm catalog name in a PDB set | engine/CMatrix3x4.h | C3DVector CMatrix3x4 CPlane |
| 32 | 0x00C5F6A0 | _global::Audio_ExpandADPCM_Mono | 336 | length delta 0 (DIFFER 327v327) | search: catalog name is a placeholder/descriptive | - | CImaAdpcmCodec |
| 33 | 0x007BEE40 | NThingShot::CTCShotDefinitionThrow::vfunc_36 | 352 | length delta 0 (DIFFER 344v344) | search: catalog name is a placeholder/descriptive | (none: class NThingShot_CTCShotDefinitionThrow) | C3DVector CRightHandedSet CTCPhysicsBase CThing CThingShotDef |
| 34 | 0x007FE990 | _global::CTCGraphicAppearance_InitDummyObjects | 352 | length delta 0 (DIFFER 351v351) | search: catalog name is a placeholder/descriptive | - | CTCBase CTCUserActionPointBase CThing |
| 35 | 0x00CBF13C | _global::FindNearestEntity_ByDirection | 355 | length delta 0 (DIFFER 355v355) | `?GetBestThingFromMarkerList@@YI?AVCScriptThing@@ABV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@ABV1@1_N@Z` | - | C3DVector |
| 36 | 0x0084E420 | NCameraModes::CBase::CBase | 368 | length delta 0 (DIFFER 357v357) | `??0CBase@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z` | engine/NCameraModes_CBase.h | C2DVector C3DVector CCameraModeDef CIVCountedPointeeBase |
| 37 | 0x00854180 | NCameraModes::CScriptModuleSpline::vfunc_1 | 400 | length delta 0 (DIFFER 364v364) | search: catalog name is a placeholder/descriptive | (none: class NCameraModes_CScriptModuleSpline) | C3DVector CRightHandedSet CTCCameraPointScriptedSpline CThing |
| 38 | 0x00A3F340 | _global::CParticleMorphs_CommitChanges | 304 | length delta 1 (DIFFER 183v184) | search: catalog name is a placeholder/descriptive | - | CSoundManagerLH |
| 39 | 0x00B33390 | CEnginePrimitiveRenderer::ProcessPrimitiveStats | 400 | length delta 0 (DIFFER 396v396) | `?ProcessPrimitiveStats@CEnginePrimitiveRenderer@@QBEXABV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@AAKAAV?$CArray@VCCharString@@@@@Z` | engine/CEnginePrimitiveRenderer.h | CBankFile CBankFileAsync CBankFileEntryUpdateData CEnginePrimitiveRenderer CGraphicDataBank CMeshDataBank |
| 40 | 0x00B50370 | CEngineShadowRenderer | 416 | length delta 0 (DIFFER 406v406) | `??0CEngineShadowRenderer@@QAE@XZ` | - | - |
| 41 | 0x009A3460 | _global::ReadTextFileIntoArray | 480 | length delta 0 (DIFFER 424v424) | search: catalog name is a placeholder/descriptive | - | CDiskFileWin32 |
| 42 | 0x00A10560 | _global::WordWrap_FindNextLineA | 448 | length delta 0 (DIFFER 433v433) | search: catalog name is a placeholder/descriptive | - | - |
| 43 | 0x00A0BE30 | CCamera::SetView | 80 | length delta 2 (DIFFER 70v68) | `?SetView@CCamera@@QAEXABVC3DVector@@0@Z` | engine/CCamera.h | C3DVector CCamera CRightHandedSet |
| 44 | 0x009C8C00 | NGameText::CDataBank::vfunc_12 | 480 | length delta 0 (DIFFER 469v469) | search: catalog name is a placeholder/descriptive | engine/NGameText_CDataBank.h | CBankFile |
| 45 | 0x00A24CD0 | C3DMeshInfo::?Reset@C3DMeshInfo@@EAEXXZ | 112 | length delta 2 (DIFFER 82v80) | confirm catalog name in a PDB set | engine/C3DMeshInfo.h | C3DBoundingSphere C3DMeshInfo C3DMeshLODInfo C3DVector CResource |
| 46 | 0x00F3D200 | CTriangleStripifier2::CheckForReshadedVerts | 288 | length delta 1 (DIFFER 285v284) | confirm catalog name in a PDB set | engine/CTriangleStripifier2.h | CTriangleStripifier2 |
| 47 | 0x00670820 | CTCCoopSpirit::UpdateMovement | 496 | length delta 0 (DIFFER 483v483) | `?UpdateMovement@CTCCoopSpirit@@AAEXXZ` | (none: class CTCCoopSpirit) | C3DVector CTCBase CTCPhysicsBase CThing CThingCreatureBase |
| 48 | 0x007877E0 | CTCBob::FrameUpdate | 544 | length delta 0 (DIFFER 487v487) | confirm catalog name in a PDB set | engine/CTCBob.h | C3DVector CDefinitionManager CGameTimeManager CRightHandedSet CShipDef CTCBase CTCBob CTCPhysicsBase CThing CThingBaseDef CWorld |
| 49 | 0x008FA800 | _global::DoAttractToPoint_ComputeAcceleration | 496 | length delta 0 (DIFFER 496v496) | `?DoAttractToPoint@CPhysicsForceModelBase@NCameraModes@@UAE?AVC3DVector@@XZ` | engine/NCameraModes_CPhysicsForceModelBase.h | C3DVector |
| 50 | 0x00919240 | CAIStateGroup_LookAtInterestingThings::FindInterestingThing | 512 | length delta 0 (DIFFER 508v508) | `?FindInterestingThing@CAIStateGroup_LookAtInterestingThings@@AAEPAVCThing@@XZ` | engine/CAIStateGroup_LookAtInterestingThings.h | - |
| 51* | 0x008411D0 | _global::LHHttp2_HandleResponse | 512 | length delta 0 (DIFFER 510v510) | search: catalog name is a placeholder/descriptive | - | LHHttp2 LHHttpHeaderStatus |
| 52* | 0x00871A80 | CActionEventTriggerParticle::Dispatch | 576 | length delta 0 (DIFFER 547v547) | confirm catalog name in a PDB set | (none: class CActionEventTriggerParticle) | C3DVector CCreatureActionBase CDefClassBase CRightHandedSet CSpecialEffectsDef CTCCarrying CTCDParticleEmitter CTCPhysicsBase CThing |
| 53* | 0x009C3FB0 | CFileInstaller::ProcessActiveFileForWrite | 368 | length delta 1 (DIFFER 358v359) | `?ProcessActiveFileForWrite@CFileInstaller@@IAEXAAVCActiveFile@1@@Z` | engine/CFileInstaller.h | CActiveFile CCriticalSectionLock CFileInstaller |
| 54* | 0x00858E00 | `anonymousnamespace'::GetHelperPointNamesFromStrikeEventName | 576 | length delta 0 (DIFFER 575v575) | confirm catalog name in a PDB set | (none: class `anonymousnamespace') | - |
| 55* | 0x00873690 | _global::CVertexBufferWin32_UpdateTransform | 608 | length delta 0 (DIFFER 603v603) | search: catalog name is a placeholder/descriptive | - | C2DVector C3DVector CGameCameraManager |
| 56* | 0x00C733D0 | CAudioSource::ApplySoftware | 610 | length delta 0 (DIFFER 610v610) | confirm catalog name in a PDB set | (none: class CAudioSource) | - |
| 57* | 0x006AF7D0 | CTCPhysicsBase::ImpulseRespondToCollision | 624 | length delta 0 (DIFFER 612v612) | `?ImpulseRespondToCollision@CTCPhysicsBase@@IBEXABVCPhysicsCollideResponse@@AAVC3DVector@@@Z` | engine/CTCPhysicsBase.h | - |
| 58* | 0x0070E2A0 | CAnimateThing::CalcCachedAnims | 640 | length delta 0 (DIFFER 618v618) | `?CalcCachedAnims@CAnimateThing@@ABEXXZ` | engine/CAnimateThing.h | - |
| 59* | 0x0074A4E0 | CTCCreatureGenerator::DoNavCheck | 240 | length delta 2 (DIFFER 232v234) | `?DoNavCheck@CTCCreatureGenerator@@IAEXABVCThingCreatureBase@@@Z` | engine/CTCCreatureGenerator.h | - |
| 60* | 0x00920200 | GetAllThingsInRoughArea<CThingGameObject_const_,std::vector< | 640 | length delta 0 (DIFFER 640v640) | confirm catalog name in a PDB set | - | C2DBoxI C2DExtentsI CTCCreatureModeManager CThing CThingFilter_CanBeUsedAsCover CThingGameObject CThingObject CThingPhysical |