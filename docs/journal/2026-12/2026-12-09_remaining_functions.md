# Remaining known functions: 203 (2026-12-09)

All known function starts not counted as genuine C++ (dashboard, `tools/landed_metrics.py`): 203 rows.

**Function-list fix (2026-12-09, owner: "fix it").** Four rows were not functions and are out of the list:
- 0x004199C0 was mid-instruction; the real start is 0x00419880 (1,051 bytes).
- 0x00A43E30 was mid-instruction; the real start is 0x00A43DF0 (130 bytes).
- 0x007FA26C was a jump target; the real start is 0x007FA230 (90 bytes).
- 0x0132D470 is .rdata, not code.

Eight real starts went in (`boundary-starts.tsv`): those three, plus 0x00419CA0, 0x00419D30, 0x00A43E80, 0x00A43ED0 and 0x00A43EE0, which had never been listed.
They are in group 8 (no draft; their sizes are measured from the disassembly). For A to check: COORDINATION_LOG 2026-12-09 B->A.

**Containment check.** No row lies inside a landed function: each address was tested against the extent of every one of the 58,410 landed
rows (catalog length). Each address was also disassembled in retail `Fable.exe`, checked for an instruction boundary, preceding
padding and direct `call` / `jmp` references. Before the fix this found the four rows above that are not functions. After it, every row starts on an instruction boundary as a real function.

**Closeness** is the best grade on record. Sources, newest first:
- B13 final states;
- the 2026-12-09 regrade at HEAD;
- the B13 / b1208 pool records;
- the closest DIFFER in any run folder.

`DIFFER(ours v retail)` gives our size against retail's, and "hunks" is the number of differing diff blocks, where recorded.

**Byte size** is the retail extent from the grade where there is one, else the b1208 oracle length, else the function-list estimate.

## Summary

| group | rows | retail bytes |
|---|---:|---:|
| 0. Landed, bytes match, not counted: bakes a retail address (needs the address spelled as a symbol) | 4 | 102 |
| 1. Match on record (RELOCATION_MATCH), held by a ruling or a side copy | 4 | 5,816 |
| 2. Same size as retail, code differs | 31 | 31,201 |
| 3. Within 2% of retail size | 79 | 89,209 |
| 4. Within 10% of retail size | 44 | 42,145 |
| 5. More than 10% off retail size | 16 | 14,940 |
| 6. Draft does not compile at HEAD (SRC_FAIL at the 2026-12-09 regrade) | 3 | 19,420 |
| 7. Draft on record, never graded (decode-only skeletons, or graded nowhere on record) | 11 | 10,278 |
| 8. No draft on record | 11 | 1,575 |
| **total** | **203** | **214,686** |

## 0. Landed, bytes match, not counted: bakes a retail address (needs the address spelled as a symbol) (4)

| address | function | retail bytes | best grade | Δ bytes | hunks | draft | notes |
|---|---|---:|---|---:|---:|---|---|
| 00cd3f40 | CEngineSubPrimitiveBase::operator_new | 12 |  |  |  | landed | landed, bytes match; the source types in a retail vftable / data address instead of the symbol (grade baked_address) |
| 0099a410 | CInitBaseClass::~CInitBaseClass | 29 |  |  |  | landed | landed, bytes match; the source types in a retail vftable / data address instead of the symbol (grade baked_address) |
| 00c16580 | CVtable_012b2ab0::CVtable_012b2ab0 | 29 |  |  |  | landed | landed, bytes match; the source types in a retail vftable / data address instead of the symbol (grade baked_address) |
| 00c22a00 | CBankArray::~CBankArray | 32 |  |  |  | landed | landed, bytes match; the source types in a retail vftable / data address instead of the symbol (grade baked_address) |

## 1. Match on record (RELOCATION_MATCH), held by a ruling or a side copy (4)

| address | function | retail bytes | best grade | Δ bytes | hunks | draft | notes |
|---|---|---:|---|---:|---:|---|---|
| 007d75a0 | CTCTavernGameCardPairs::GetRandomCard | 465 | RELOCATION_MATCH |  |  | yes | leaf exact, vland PASS, vt PASS; held only by ??_GCCardDef 54v28 (004ec0d4): retail own TU emits 54 too; needs ruling (BLOCKED.md) |
| 00f277f0 | std::vector<CHeroSoulsCreatureDef>::_M_fill_insert | 493 | RELOCATION_MATCH |  |  | yes | primary exact (/Og- /d2vol5 + IMPLICIT_DTOR overlay); overflow 371v325 + ??_G 54v30 NEQ, landed exact emitters only (no witness); one profile cannot g… |
| 00507070 | CWorldMap::BuildStaticMapGenerationVisibilityInfo | 1,432 | RELOCATION_MATCH |  |  | yes | BLOCKED.md compile_order: noinline CArray copy names 0x00514160 (landed vector<long> copy) and breaks pick-any 0x00518C00; LONG_OVERFLOW_PASS30 fixed … |
| 00d67890 | NScript::CQ_GuildTrainingWoodsWillScript::Main | 3,426 | RELOCATION_MATCH |  |  | yes | leaf exact (b24 full-replacement header); leaf-called ~vector/map::operator[] copies NEQ, no landed witness in 15 objects; needs ruling + NF436 port |

## 2. Same size as retail, code differs (31)

| address | function | retail bytes | best grade | Δ bytes | hunks | draft | notes |
|---|---|---:|---|---:|---:|---|---|
| 00837570 | CThingTrackNode::Save | 697 | DIFFER(697v697) | 0 | 7 | yes | run2: residue = c2 frame-packer liveness of the conditional flag home (+ entry schedule); code-neutral spellings exhausted, see NOTES |
| 0092f310 | CAIStateGroup_MinionReactToPlayerInteraction::GetGossipPhrase | 1,945 | DIFFER(1945v1945) | 0 | 13 | yes | run12: FableWin structure + FORCEINLINE_EQ/TEXT_EQ + STLP_FIND_NOINLINE_BODY took 2009->1945v1945; residue = eax/edx register ties at 4 sites + find b… |
| 00c0b570 | CAngleInterpolator::SetTarget | 435 | DIFFER(435v435) | 0 | 15 | yes | run18: regraded baseline; 3 m_target placement probes + 13 flag probes negative (probe compiles, not grades); residue = global x87-first interleave vs… |
| 00871a80 | CActionEventTriggerParticle::Dispatch | 547 | DIFFER(547v547) | 0 | 15 | yes | scratch-register rotation after HasHelperPoint. / tried: named/inline this loads / next: advisor |
| 00858e00 | `anonymousnamespace'::GetHelperPointNamesFromStrikeEventName | 575 | DIFFER(575v575) | 0 | 15 | yes | nosweep none oracle_len 575; mode ns |
| 007c81f0 | CTCHitOnCollision::OnCollision | 768 | DIFFER(768v768) | 0 | 15 | yes | frame layout only (STLport find iterator-tag byte [esp+27h] v 33h, hit_direction 28h  |
| 00c72d00 | _gapscan::sub_00c72d00 | 256 | DIFFER(256v256) | 0 | 17 | yes | run17: best 258v256 (c1 13 hunks, c4 10 hunks); b1 three-return listing has retail layout+registers but folds the ebx zero; GameCODA SDK / Codex SetBu… |
| 006af7d0 | CTCPhysicsBase::ImpulseRespondToCollision | 612 | DIFFER(612v612) | 0 | 19 | yes | nosweep none oracle_len 612; mode ns |
| 006a64d0 | CThingPhysical::DrawPreparePrimitivesForRendering | 865 | DIFFER(865v865) | 0 | 23 | yes | hunks=23 |
| 00873690 | CVertexBufferWin32_UpdateTransform | 603 | DIFFER(603v603) | 0 | 27 | yes | frame 0x40 v 0x48 (retail parks the offset height at the top of the frame), plus the x87 order of the yawed-direction sum and the radius scale / tried… |
| 00c733d0 | CAudioSource::ApplySoftware | 610 | DIFFER(610v610) | 0 | 27 | yes | nosweep none oracle_len 610; mode ns |
| 007d00f0 | CTCTavernGameShoveHaPenny::FrameUpdate | 1,016 | DIFFER(1016v1016) | 0 | 30 | yes | Codex pass 23: frame 0x28 instead of 0x2c; local-slot layout differs |
| 007f6200 | CTCTargetingAI::UpdatePBestEnemyCreatureForAttack | 1,458 | DIFFER(1458v1458) | 0 | 36 | yes | nosweep none oracle_len 1458; mode ns |
| 00a36a80 | C3DMeshObject::GetDummyObjectPositionAnimated | 747 | DIFFER(747v747) | 0 | 50 | yes | hunks=50 |
| 0093fcd0 | CAIStateGroup_VillageTaskSecuritySweep::CAIStateGroup_VillageTaskSecur | 1,053 | DIFFER(1053v1053) | 0 | 72 | yes | nosweep none oracle_len 1053; mode ns |
| 0099f600 | operator+ | 130 | DIFFER(130v130) | 0 |  | yes | nosweep none oracle_len 130; mode ns |
| 0090ebe0 | FindMessage | 208 | DIFFER(208v208) | 0 |  | yes | 4 SELECTED/parked/0090ebe0/0090ebe0.cpp SELECTED/parked/0090ebe0/0090ebe0_test.cpp N134 lifetimegrades4; selected3;208v208fourindependent loop-back re… |
| 00723e50 | CCharacter_UpdateOrientation | 310 | DIFFER(310v310) | 0 |  | yes | owner set aside 2026-11-25 (AUTH26/27 TERMINAL, 180+ grades); front pair only; name settled SetRHSetAsFlushOnNormal (FableWin 0x02526F60 + Ego_r); no … |
| 00939670 | CAIStateGroup_SitRoundCampfire::?IsRunnable@CAIStateGroup_SitRoundCamp | 358 | DIFFER(358v358) | 0 |  | yes | nosweep none oracle_len 358; mode ns |
| 00cbf7fe | PlayCutsceneSound | 465 | DIFFER(465v465) | 0 |  | yes | nosweep none oracle_len 465; mode ns |
| 00941900 | CAIStateGroup_KidPlayHopscotch::?IsRunnable@CAIStateGroup_KidPlayHopsc | 529 | DIFFER(529v529) | 0 |  | yes | nosweep none oracle_len 529; mode ns |
| 0096ac20 | CAIStateGroup_WhisperRetreat::JumpToSafety | 557 | DIFFER(557v557) | 0 |  | yes | nosweep none oracle_len 557; mode ns |
| 0092cb30 | CAIStateGroup_GoToBed::IsHeroTrespassingPerceived | 610 | DIFFER(610v610) | 0 |  | yes | nosweep none oracle_len 610; mode ns |
| 00ab1cc0 | BuildEntityScriptBindings_FromVertexIndices | 612 | DIFFER(612v612) | 0 |  | yes | nosweep none oracle_len 612; mode ns |
| 0070e2a0 | CAnimateThing::CalcCachedAnims | 618 | DIFFER(618v618) | 0 |  | yes | coordinator ruling: 1 fg grade + 105 off-book compiles >= 50; ESCALATE.md (frame-packer partition needs a blend2 conflict; hypotheses: retail-era debu… |
| 00a68690 | CVolumeTexture::InitialiseSlicesFromTextureList | 626 | DIFFER(626v626) | 0 |  | yes | nosweep none oracle_len 626; mode ns |
| 009673b0 | CAIStateGroup_TavernServer::?OnReplace@CAIStateGroup_TavernServer@@MAE | 657 | DIFFER(657v657) | 0 |  | yes | nosweep none oracle_len 657; mode ns |
| 00698170 | CGameCameraManager::?IsVolumeInViewingFrustrum@CGameCameraManager@@UBE | 693 | DIFFER(693v693) | 0 |  | yes | BLOCKED.md: first-call scheduler tie (int ops one slot early) unchanged by FableWin accessor spelling (overlay CONST_ACCESSORS), FableWin ctor bodies,… |
| 00a7a0a0 | CNavQuadTree::SetUpRegions | 1,222 | DIFFER(1222v1222) | 0 |  | yes | run12: FableWin structure closed size (1270->1222); blocked: retail ORs region id in SetUpRegions but XORs in same-TU ctor 0x00A78680 + LoadFromFile (… |
| 005b9641 | CTCInventoryClothing::DrawPreparePrimitivesForRendering | 2,157 | DIFFER(2157v2157) | 0 |  | yes | (4-term sum operand order, ~110 probes); 0x005B9641 DrawPreparePrimitivesForRendering (needs |
| 00f1eed0 | CQ_ArenaScript::PlayWave | 9,262 | DIFFER(9262v9262) | 0 |  | yes | B12F: SIB byte only; inlined-helper assert arms, vendor STLport text, flags, FableWin locals all measured: no evidenced form flips (TERMINAL.md, NOTES… |

## 3. Within 2% of retail size (79)

| address | function | retail bytes | best grade | Δ bytes | hunks | draft | notes |
|---|---|---:|---|---:|---:|---|---|
| 00c461e0 | CMatrix::CMatrix::InterpolateViewport | 163 | DIFFER(162v163) | -1 | 11 | yes | run2: 1 grade (r2a 176v163); ~80 local probes; retail is a stock/Op hybrid (corners enregistered, X + Y/Z-lerp a homed); not a one-byte residue; see N… |
| 00c20580 | CSoundPlayParameterOverride::ApplyTo | 330 | DIFFER(332v330) | 2 | 18 | yes | hunks=18 |
| 00c6e050 | _gapscan::sub_00c6e050 | 369 | DIFFER(367v369) | -2 | 18 | yes | nosweep none oracle_len 369; mode ns |
| 004a1cb0 | CWorld::CWorld::PreparePrimitivesForEngine | 1,330 | DIFFER(1331v1330) | 1 | 20 | yes | , 62 diff lines, local padded models. Rebase needs |
| 008af990 | CombatDialogueManager::GetBestSpeechForCreature | 688 | DIFFER(687v688) | -1 | 21 | yes | nosweep none oracle_len 688; mode ns |
| 007ff2f0 | CTCGraphicAppearance_InitDummyObjectsWithNames | 360 | DIFFER(358v360) | -2 | 24 | yes | hunks=24 |
| 00a18fc0 | CNavigatorFlyer::?MoveToPosProximity@CNavigatorFlyer@@UAE?AW4ENavigato | 1,125 | DIFFER(1127v1125) | 2 | 63 | yes | nosweep none oracle_len 1125; mode ns |
| 00d0ee70 | NScript::CQ_BanditCampBossBattleScript::CheckForFirstAreaMassacre | 1,989 | DIFFER(1991v1989) | 2 | 94 | yes | , 466 lines (new best from 640); documented |
| 00651273 | NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar::NPlayerGui:: | 1,681 | DIFFER(1677v1681) | -4 | 124 | yes | run2: x87 order = c2 operand keys: inner_pos.X field #524 v CSE temp #3; left open (NOTES.md) |
| 01223cb0 | _gapscan::sub_01223cb0 | 11 | DIFFER(12v11) | 1 |  | yes | nosweep none LEAF_FALLBACK; oracle_len 11; mode ns |
| 00961ca0 | CAIStateGroup_IceTrollIcicleAttack::?IsRunnable@CAIStateGroup_IceTroll | 355 | DIFFER(356v355) | 1 |  | yes | run20: research only (FableWin 0x02C2DA30 order in NOTES.md); run ended on context before a draft |
| 00671600 | CThingCreatureDef::Transfer | 1,450 | DIFFER(1449v1450) | -1 |  | yes | coordinator ruling: no reasoned fg variant left; ESCALATE.md (bit-7 load-order tie; compile-order hypothesis untested caller-first) |
| 00c213c0 | Thiscall_CreatureOpinionUpdate | 415 | DIFFER(413v415) | -2 |  | yes | nosweep none oracle_len 415; mode ns |
| 008722d0 | ParticleMorph_UpdatePositionWithVelocity | 419 | DIFFER(417v419) | -2 |  | yes | the 2D length is kept with `fst` where retail does `fstp`/`fld`; retail keeps 1/dist on the stack (`fst ; fmul st(2) ; fstp st(1)`) / tried: 20 diagno… |
| 00c64420 | CEaxContext::SetPrimaryFXSlotID | 426 | DIFFER(424v426) | -2 |  | yes | nosweep none oracle_len 426; mode ns |
| 007f7ef0 | _Find_if<CThing**,std::_Find_if<CThing**,std::unary_negate<CIsTriggerA | 432 | DIFFER(430v432) | -2 |  | yes | retail keeps `first` in ebp (moved before `push esi ; push edi`) and the trigger local in edi; VC7.1 picks edi/ebp / tried: plain form, ternary GetInt… |
| 00a90260 | C3DPrimitive2::CreateDegenerateTriangleIndexBuffer | 496 | DIFFER(498v496) | 2 |  | yes | (pass 1, 8 grades) |
| 009397e0 | CAIStateGroup_SitRoundCampfire::CAIStateGroup_SitRoundCampfire::OnRepl | 571 | DIFFER(569v571) | -2 |  | yes | codex pass24 PARKED: The shared random rotation restores the native seed update before the external call. Around 009398C |
| 00c61d10 | CAmbientEvent::Trigger | 581 | DIFFER(579v581) | -2 |  | yes | nosweep none oracle_len 581; mode ns |
| 0089ce70 | CGameScriptInterface::?IsThingAwareOfOtherThingInAnyWay@CGameScriptInt | 616 | DIFFER(614v616) | -2 |  | yes | (13 grades), differ/0089ce70.cpp |
| 00add690 | C3DBoundingSphere::FastBuildFromPoints | 648 | DIFFER(646v648) | -2 |  | yes | 648 - differ/00add690.cpp |
| 00a571a0 | C2DLineF::GetPointOnLine | 654 | DIFFER(652v654) | -2 |  | yes | nosweep none oracle_len 654; mode ns |
| 00ac9a60 | QuadricOptimiserInternals::COptimisedPrimitive::FindAdjacentFaces | 745 | DIFFER(743v745) | -2 |  | yes | nosweep none oracle_len 745; mode ns |
| 00699670 | CGameCameraManager::UpdateHeightLimits | 761 | DIFFER(759v761) | -2 |  | yes | frame-slot assignment of the parameter copies / position / vectors (retail range,water,ground at +0x50..+0x58, position +0x2c), one fstp before a lea … |
| 007c0ad0 | NThingShot::CreateShot | 938 | DIFFER(936v938) | -2 |  | yes | g4 prior g3 source under current repo headers |
| 007bb1f0 | CTCTrespasser::FrameUpdate | 960 | DIFFER(958v960) | -2 |  | yes | - - |
| 00e0ca50 | NScript::CQ_UndeadRisingScript::CUndeadRisingFirefly::Main | 1,223 | DIFFER(1221v1223) | -2 |  | yes | HELD by owner (2026-12-08, coordinator) until the retail-object-grouping build mode exists; not worked in run 2 |
| 00c6ad10 | _Fill_n<unsigned_long*,unsigned_int,unsigned_long> | 89 | DIFFER(92v89) | 3 |  | yes | nosweep none oracle_len 89; mode ns |
| 0078891d | CTCMeleeTrap::PerformPossibleTrapDamage | 466 | DIFFER(463v466) | -3 |  | yes | nosweep none oracle_len 466; mode ns |
| 00bc7660 | CEnginePrimitiveManagerText::CEnginePrimitiveManagerText::Render2DPrim | 692 | DIFFER(695v692) | 3 |  | yes | egod3a: DIFFER 695v692 -- old local-model draft (111 masked); landed sibling 0x00BC6DB0 RenderSubPrimitive is on 15 shar |
| 006224c0 | CTCInventoryQuests::OpenInventoryPC | 1,338 | DIFFER(1335v1338) | -3 |  | yes | the local `quests` vector escapes into the declaration-only |
| 00d9c680 | NScript::CQ_HobbeToothContestScript::COrchardFarmFarmer::Main | 2,048 | DIFFER(2045v2048) | -3 |  | yes | nosweep none oracle_len 2048; mode ns |
| 005f59c7 | CTCInventoryAbilities::ConstructPCExpressionsList | 2,652 | DIFFER(2649v2652) | -3 |  | yes | compiler-internal colouring cut; FableWin whole body, 3 for-scope spellings x 2 placements, declaration order, assert arms: all 14 compiled functions … |
| 0099f7a0 | CWideString_AppendChar | 130 | DIFFER(126v130) | -4 |  | yes | nosweep none oracle_len 130; mode ns |
| 0099e690 | GFCharStringToFloat | 180 | DIFFER(176v180) | -4 |  | yes | - - |
| 00c425e0 | Hero_ProcessExperienceBlockParry | 217 | DIFFER(221v217) | 4 |  | yes | register colouring: retail channels/blocks/size in esi/edi/ebx (edi pushed after the `div`, `cmp ebx,[esp+60h]`), ours edi/ebx/esi with the capacity l… |
| 00c69a70 | NScript::CQ_GuildTrainingSkillScript::NScript::CQ_GuildTrainingSkillSc | 236 | DIFFER(240v236) | 4 |  | yes | nosweep none oracle_len 236; mode ns |
| 00ae1a90 | CParticleProgram::ExecuteProgram | 292 | DIFFER(296v292) | 4 |  | yes | nosweep none oracle_len 292; mode ns |
| 00a77780 | NavigationGraph_BreadthFirstSearch | 298 | DIFFER(302v298) | 4 |  | yes | nosweep none oracle_len 298; mode ns |
| 00a64ef0 | CMemoryAllocatorVariableSize::RemoveFromTree | 305 | DIFFER(309v305) | 4 |  | yes | the red-black delete matches structurally (PDB CMemoryArea / CDeletedNodeChildInfo names); ours keeps `area` in ebp and the removed node's parent in e… |
| 009a01c0 | CBasicString<char>::ExtendData | 316 | DIFFER(312v316) | -4 |  | yes | nosweep none oracle_len 316; mode ns |
| 007aa880 | CTCVillage_FindValidTeleportPos | 346 | DIFFER(350v346) | 4 |  | yes | nosweep none oracle_len 346; mode ns |
| 00a04200 | Math_NormalizeVector2D | 382 | DIFFER(386v382) | 4 |  | yes | retail keeps the sqrt length on the x87 stack (`fstp st(2) ; fstp st(0) ; fst [esp+10h]`, 0xc frame); ours stores and reloads it (8-byte fra |
| 008e8e50 | GetStrafeAnimationName | 405 | DIFFER(409v405) | 4 |  | yes | retail `fstp st(3) ; fstp st(0) ; fstp st(0) ; fst [esp+4] ; fcomp eps` v ours `fstp [esp+4] ; fstp st(0) x3 ; fld [esp+4] ; fcomp eps` / tried: ~50 d… |
| 00807f20 | std_find_if_EnemyFilter | 480 | DIFFER(476v480) | -4 |  | yes | - - |
| 0099c1e0 | CWideString::Replace | 609 | DIFFER(613v609) | 4 |  | yes | - - |
| 00a68de0 | CVolumeTexture::LoadFromDataStream | 919 | DIFFER(923v919) | 4 |  | yes | run2: left open after probe cap; cause = c2 prio PMem(46) vs Z piece(40), needs <=39; header-form lever suspected (NOTES.md) |
| 009fb110 | CTexture::SaveToDataStream | 732 | DIFFER(737v732) | 5 |  | yes | nosweep none oracle_len 732; mode ns |
| 00590f0b | CTCInventory::GetItemsListUIComponentPC | 2,907 | DIFFER(2912v2907) | 5 |  | yes | run15: FableWin block form of the item loop (172->116 hunks); residue = this/ebx vs -1 CSE colouring + 4-byte frame slot shift; moved on after 7 grade… |
| 008e28f0 | NCreatureMode::CModeThunderLightningStorm::NCreatureMode::CModeThunder | 375 | DIFFER(369v375) | -6 |  | yes | VC7.1 sinks the duration subtraction below the `elapsed >= 0` test; retail computes it first (`fld st(1) ; fcomp [0.0]`) and pops three values on the … |
| 009c5170 | CPatchTesselationEdgeStrip_DestructorHelper | 410 | DIFFER(416v410) | 6 |  | yes | nosweep none oracle_len 410; mode ns |
| 00a44420 | GFIsPointInTriangle | 424 | DIFFER(418v424) | -6 |  | yes | nosweep none oracle_len 424; mode ns |
| 00d34b30 | std::vector<CScriptThing>::_M_fill_insert | 480 | DIFFER(474v480) | -6 |  | yes | nosweep none oracle_len 480; mode ns |
| 007e0f20 | CTCAICreatureWillPowerIndicator::FrameUpdate | 537 | DIFFER(531v537) | -6 |  | yes | (pass 2, 7 grades) |
| 0096a8b0 | CAIStateGroup_WhisperPotionCombat::?Initialise@CAIStateGroup_WhisperPo | 542 | DIFFER(536v542) | -6 |  | yes | nosweep none oracle_len 542; mode ns |
| 00856310 | ProcessWeaponTrailPointsToIncludeCylinderCloseToCreatureAxis | 600 | DIFFER(594v600) | -6 |  | yes | nosweep none oracle_len 600; mode ns |
| 005a94bd | CTCInventoryTrade::OpenInventory | 1,482 | DIFFER(1488v1482) | 6 |  | yes | run18: not regraded (timeboxed); no evidenced lever left after runs 4-6; coordinator: B12F or hold |
| 00bca510 | CEngineVertexBufferPool_AllocateBuffer | 398 | DIFFER(405v398) | 7 |  | yes | - - |
| 00752b00 | CTCLook::SetHeadLooking | 757 | DIFFER(750v757) | -7 |  | yes | - - |
| 0088ac90 | GFSaveSkeletalMorphTargetToFile | 417 | DIFFER(409v417) | -8 |  | yes | retail homes `file` in edi (spilled for the loop) and keeps the vector start in ebx into the first BoneName access (frame 0x28); ours keeps `file` in … |
| 00a10b80 | WordWrap_String::TokenizeA | 450 | DIFFER(458v450) | 8 |  | yes | - - |
| 00ee91e0 | NScript::CGlobal_DebugCycleThroughSpeechScript::Main | 613 | DIFFER(605v613) | -8 |  | yes | run13 (correction: state word): moved on at 4 grades after notes -- traces show neither inliner alone gives retail's mixed split; differ/00ee91e0.cpp … |
| 009f73c0 | CVsyncCallbackTimer::OnPostSwapScreens | 732 | DIFFER(724v732) | -8 |  | yes | nosweep none oracle_len 732; mode ns |
| 00afae50 | NParticleEngine::CPSCRenderSprite::AddToBoundingSphere | 2,405 | DIFFER(2413v2405) | 8 |  | yes | nosweep none oracle_len 2405; mode ns |
| 0053e9a0 | NUISystem::CScrollingViewport::NUISystem::CScrollingViewport::vfunc_1 | 578 | DIFFER(587v578) | 9 |  | yes | retail fetches the GetPosition cursor before the GetSize one in each dead far-corner pair and keeps mouse.X/Y in ebx/ebp; ours fetches both cursors fi… |
| 0059fc17 | CTCInventoryTrade::AlreadyHaveSpecial | 716 | DIFFER(725v716) | 9 |  | yes | codex pass24 PARKED: The tattoo card pointer, size home and loop coloring still differ. |
| 00437d10 | CPlayerGui::FormatStringForArea | 583 | DIFFER(572v583) | -11 |  | yes | ours enregisters the running line width in edi (spilling `area` and using a separate fild temp), retail keeps the width in [esp+10h] and `area` in edi… |
| 00cfbdf0 | NScript::CQ_AwakeningTheOracleScript::CNecropolisGhost::Main | 2,317 | DIFFER(2306v2317) | -11 |  | yes | run6: overlay is current (additive only); baseline unchanged; residue = timer split pieces at the ConvDelay join block; no source lever left; ask coor… |
| 00879900 | NCameraModes::CProjectileWeapon::Update | 3,415 | DIFFER(3426v3415) | 11 |  | yes | run14: FableWin-faithful codex body + 7 assert dead arms + GFLimit clamps; frame-packing residue (+0x24: bottom_right not packed onto base_pos); left … |
| 00935580 | CAIStateGroup_MinionFaceHero::?IsRunnable@CAIStateGroup_MinionFaceHero | 617 | DIFFER(605v617) | -12 |  | yes | nosweep none oracle_len 617; mode ns |
| 00cf4ec0 | NScript::CQ_ArenaHoldingScriptScript::CFanMarker::Main | 6,164 | DIFFER(6180v6164) | 16 |  | yes | run17: HELD (HELD.md): FableWin double-NOT wait tests applied (no byte change); trace all-H: ~CTimer split right, movie dtor needs B -> compile order … |
| 00e20600 | NScript::CQR_EscortTraderScript::CTraderToEscort::Main | 14,510 | DIFFER(14526v14510) | 16 |  | yes | (Codex pass 25) |
| 00589402 | CTCInventory::GetStyleCardsListUIComponent | 1,582 | DIFFER(1564v1582) | -18 |  | yes | - - |
| 007a76f0 | CTCBattleCharge::CreateStartUpEffect | 1,239 | DIFFER(1219v1239) | -20 |  | yes | nosweep none oracle_len 1239; mode ns |
| 00a7a8d0 | CNavQuadTree::Initialise | 1,665 | DIFFER(1691v1665) | 26 |  | yes | nosweep none oracle_len 1665; mode ns |
| 008e9b70 | NCreatureMode::CModeStrafe::AnimUpdate | 1,705 | DIFFER(1736v1705) | 31 |  | yes | nosweep none oracle_len 1705; mode ns |
| 00677970 | CPersistTraits<CReactionFrequencyTraitsArray>::TransferIn | 2,272 | DIFFER(2304v2272) | 32 |  | yes | nosweep none oracle_len 2272; mode ns |
| 00db1f00 | NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWoman::Main | 2,714 | DIFFER(2752v2714) | 38 |  | yes | run13: record draft ported to HEAD header (ENTITIES3 opt-in); for-scope no effect; FableWin re-author not started (run ended, context); see NOTES.md |
| 00ade080 | C3DBoundingBox::InitialiseFromOBB | 2,735 | DIFFER(2696v2735) | -39 |  | yes | - - |

## 4. Within 10% of retail size (44)

| address | function | retail bytes | best grade | Δ bytes | hunks | draft | notes |
|---|---|---:|---|---:|---:|---|---|
| 00bcee20 | CEngineInternalPrimitiveAnimatedMesh::?GetBoundingBoxWorldSpace@CEngin | 351 | DIFFER(342v351) | -9 | 22 | yes | run20: FableWin 0x02E784F0 form; residue = integer-op scheduling in the inline SetCenterDiag (mov ecx / fld order, add eax,0Ch placement); moved on af… |
| 006bb390 | `anonymousnamespace'::Game_IsTimeOfDayInRange | 265 | DIFFER(259v265) | -6 |  | yes | run18: parked after 12 grades; shared FULL header; GetTimeFrom24HourClock copy EQ 0x006BB350; residue = 4th inline expansion hours-first in retail (NO… |
| 00825e00 | CAFile_ReadPrimitive | 263 | DIFFER(256v263) | -7 |  | yes | - - |
| 00eb55d0 | NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::Main | 370 | DIFFER(362v370) | -8 |  | yes | nosweep none oracle_len 370; mode ns |
| 00ee82d0 | _gapscan::sub_00ee82d0 | 181 | DIFFER(172v181) | -9 |  | yes | nosweep none oracle_len 181; mode ns |
| 00ac8360 | QuadricOptimiserInternals::CVertexPairContraction::IsIllegal | 471 | DIFFER(481v471) | 10 |  | yes | nosweep none oracle_len 471; mode ns |
| 00a357b0 | C3DMeshObject::SetPositionMatrix | 318 | DIFFER(307v318) | -11 |  | yes | nosweep none oracle_len 318; mode ns |
| 00957c30 | CAIStateGroup_MinionBehaviourCrowdBase::?IsRunnable@CAIStateGroup_Mini | 384 | DIFFER(373v384) | -11 |  | yes | this in edi vs retail ebp, `bool hasMessage = message != 0` folds into `test ebx,ebx` where retail keeps setne bl plus the message in edi, thing home … |
| 009478a0 | CAIStateGroup_StayNearFoodHall::?IsRunnable@CAIStateGroup_StayNearFood | 399 | DIFFER(388v399) | -11 |  | yes | first draft -- retail keeps a never-set result bool in bl and returns it on the village/work-hours exits (ours folds it), which shifts the register pl… |
| 00a43cd0 | Vector_InsertRange_CDataBankTextEntry | 288 | DIFFER(300v288) | 12 |  | yes | - - |
| 009216e0 | CAIStateGroup_MinionFollowThing::CAIStateGroup_MinionFollowThing::IsRu | 394 | DIFFER(382v394) | -12 |  | yes | `CTCFollowed* followed = 0` is enregistered (xor edi,edi) where retail keeps it in its frame home shared with the lookup key (entry zero store, miss p… |
| 00d6bac0 | NScript::CQ_HangingTreeEvilScript::CHTE_AmbushPoint::Main | 187 | DIFFER(174v187) | -13 |  | yes | nosweep none oracle_len 187; mode ns |
| 007db5c0 | CTCTavernGameCardBlackjack::Split | 224 | DIFFER(237v224) | 13 |  | yes | nosweep none oracle_len 224; mode ns |
| 00c371c0 | CTCTavernGame_OnStateUpdate | 255 | DIFFER(242v255) | -13 |  | yes | nosweep none oracle_len 255; mode ns |
| 00a12d20 | CPhysicsMeshObject::GetNavigationLineList | 438 | DIFFER(452v438) | 14 |  | yes | nosweep none oracle_len 438; mode ns |
| 0091e270 | CAIStateGroup_HoverAttack::IsEnemyRunningAway | 513 | DIFFER(499v513) | -14 |  | yes | distSq not spilled before range call; Normalise r kept in st; this edi vs ebx / tried: see differ/ grade line / next: apply the const float& operator*… |
| 0084e810 | NCameraModes::CBase::AddSubComponent | 176 | DIFFER(192v176) | 16 |  | yes | the replace search / erase block now matches; ours re-reads the by-value CCountedPointer words from the stack (null test, push_back copy, destructor) … |
| 00a74180 | NavMesh_ProcessLine_Indices | 472 | DIFFER(489v472) | 17 |  | yes | nosweep none oracle_len 472; mode ns |
| 0091b570 | CAIStateGroup_SeekPerceivedThing::CAIStateGroup_SeekPerceivedThing::Up | 498 | DIFFER(515v498) | 17 |  | yes | - - |
| 006e3890 | CTCTalk::PlaySpeech | 529 | DIFFER(546v529) | 17 |  | yes | nosweep none oracle_len 529; mode ns |
| 009a23e0 | ?A0x::GFUpdateFontTextureCache | 495 | DIFFER(473v495) | -22 |  | yes | nosweep none oracle_len 495; mode ns |
| 00a3a410 | CWADBank::AddFile | 920 | DIFFER(942v920) | 22 |  | yes | - - |
| 00971b60 | CAIStateGroup_JackOfBladesBase::GetDistantPos | 368 | DIFFER(392v368) | 24 |  | yes | inline fast Normalise keeps r on the FPU (fst/fmul st(1)/fstp st(0)) vs retail fstp [r] + fmul [r] per component; dir*20 X/Y spilled vs kept on stack … |
| 008f18c0 | CTCTavernGameCardBase::UpdateHighlightedCard | 770 | DIFFER(795v770) | 25 |  | yes | nosweep none oracle_len 770; mode ns |
| 006a03a0 | CCreatureAction_UseObject::CCreatureAction_UseObject::Initialise | 825 | DIFFER(855v825) | 30 |  | yes | nosweep none oracle_len 825; mode ns |
| 00a868c0 | CIPhysicsFacesSegmentBase::Calculate | 620 | DIFFER(652v620) | 32 |  | yes | nosweep none oracle_len 620; mode ns |
| 00b30610 | CEngineCamera::ClipBox | 710 | DIFFER(678v710) | -32 |  | yes | nosweep none oracle_len 710; mode ns |
| 00f3c990 | CTriangleStripifier2_GenerateStrips_Part1 | 1,463 | DIFFER(1427v1463) | -36 |  | yes | grade count corrected (4: a0, t0, t2, t3); parked, see NOTES.md |
| 0099fb60 | GFIntToCharString_JoinList | 428 | DIFFER(390v428) | -38 |  | yes | - - |
| 00879680 | ProjectileWeapon_CalcPhiAngle | 573 | DIFFER(535v573) | -38 |  | yes | frame 0x54 v 0x48 (retail reuses the position copy's slot for the roots vector<float> and parks x in a third slot), so frame offsets and the store sch… |
| 00bebca0 | CEnginePrimitiveManagerMeshBase::PreloadReflectionTexture | 484 | DIFFER(445v484) | -39 |  | yes | nosweep none oracle_len 484; mode ns |
| 0072fb70 | CTCDummyVillager::FrameUpdate | 1,278 | DIFFER(1319v1278) | 41 |  | yes | nosweep none oracle_len 1278; mode ns |
| 0054e6f0 | NUISystem::CScrollingViewport::NUISystem::CScrollingViewport::vfunc_2 | 644 | DIFFER(690v644) | 46 |  | yes | far-corner Y (retail `fld pos.Y ; fadd st(1) ; fstp st(0)`, ours `fadd [pos.Y]`), screen-size slots split, and the primitive store order (retail copie… |
| 007542b0 | CTCLook::CTCLook::OnAppearanceDraw | 2,266 | DIFFER(2220v2266) | -46 |  | yes | nosweep none oracle_len 2266; mode ns |
| 00e19560 | NScript::CQ_WhiteBalverineWWScript::SpawnBalverines | 2,078 | DIFFER(2126v2078) | 48 |  | yes | run18: R1 port done, row-local template<>/__forceinline dropped for shared opt-ins (NOSTRO_PASS30 GetPos, EMPTY_SCRIPT_THING_CLEANUP_PASS31, GRAVEYARD… |
| 00e01900 | CQ_TraderEscortScript::MakeTraderComment | 2,697 | DIFFER(2641v2697) | -56 |  | yes | run13: not opened (context budget after 00970df0 + 00828710) |
| 004112a0 | CPersistTraits<CSimVoice>::TransferIn | 705 | DIFFER(642v705) | -63 |  | yes | - - |
| 00cf0d20 | NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard2::Main | 2,755 | DIFFER(2821v2755) | 66 |  | yes | run15: in-class route + IMPLICIT_COPY: body matches, 10 hunks; residue = shared exit tail (retail 2 rets, ours 5: c2 tail duplication) + 1 store order… |
| 00509a20 | CWorldMap::GetMapNavigationAreaUpdateInfo | 3,120 | DIFFER(3188v3120) | 68 |  | yes | run16 (corrected): HEAD has the PASS31 opt-ins; p31 source not on the lane -- coordinator to supply; work is pick-any (GetAllThings<CThingPhysical> in… |
| 00766dd0 | CTCObjectAugmentations::FrameUpdate | 1,067 | DIFFER(1161v1067) | 94 |  | yes | nosweep none oracle_len 1067; mode ns |
| 0094ab00 | CAIStateGroup_GoToPub::Update | 2,067 | DIFFER(1949v2067) | -118 |  | yes | - - |
| 0068dd00 | CInputProcessUseEnvironment::?ProcessInput@CInputProcessUseEnvironment | 1,471 | DIFFER(1617v1471) | 146 |  | yes | nosweep none oracle_len 1471; mode ns |
| 00e93eb0 | NScript::CV_HauntedHouseScript::Main | 5,321 | DIFFER(5173v5321) | -148 |  | yes | DIFFER(5173v5321) |
| 00ddd430 | NScript::CQ_PrisonRaceScript::CPrisonRaceStartingGuard::Main | 2,044 | DIFFER(1852v2044) | -192 |  | yes | HELD by coordinator: compile-order residue, waits for object mode (EXTRA_RULES 2026-11-24); HELD.md |

## 5. More than 10% off retail size (16)

| address | function | retail bytes | best grade | Δ bytes | hunks | draft | notes |
|---|---|---:|---|---:|---:|---|---|
| 01223f00 | _gapscan::sub_01223f00 | 88 | DIFFER(71v88) | -17 |  | yes | nosweep none LEAF_FALLBACK; oracle_len 88; mode ns |
| 00c780c0 | Audio_Channel_ComputeEnvelope_Amplitude | 133 | DIFFER(116v133) | -17 |  | yes | run16: parked after 11 grades (IV-merge residue, see NOTES); SDK name UpdateDiffusion; table name descriptive |
| 00cb2590 | ImeUI_FormatCompStringDisplay | 87 | DIFFER(105v87) | 18 |  | yes | retail receives index+g_iCandListIndexBase in EAX (`cdq ; idiv` straight away), &g_szCandidate[index] in ECX, the candidate in EDX; ours loads the glo… |
| 01223f60 | _gapscan::sub_01223f60 | 93 | DIFFER(71v93) | -22 |  | yes | nosweep none LEAF_FALLBACK; oracle_len 93; mode ns |
| 00c35290 | _gapscan::sub_00c35290 | 220 | DIFFER(251v220) | 31 |  | yes | nosweep none oracle_len 220; mode ns |
| 00c20720 | CSoundEvent::CheckState | 43 | DIFFER(3v43) | -40 |  | yes | run15 (corrects source column): best plain source = the differ draft; v/b3.cpp (invented _ReadWriteBarrier default, RELOCATION_MATCH) is a probe only,… |
| 008818a0 | CEnvironmentSpellEffectInterface_UpdateRadialBlurParams | 410 | DIFFER(366v410) | -44 |  | yes | default-params zero stores Contrast, Brightness, Alpha v retail Brightness, Contrast, Alpha; the found-entry copy is `rep movsd` v retail memberw |
| 00a10390 | WordWrap_FindNextLineW | 458 | DIFFER(396v458) | -62 |  | yes | the callees IsHangulChar 0x00A10240, IsNonBeginningChar 0x00A0FE80 and IsNonEndingChar 0x00A10170 take their character in ax and return in al; the ref… |
| 009919c0 | RegisterSoundBanks | 579 | DIFFER(500v579) | -79 |  | yes | nosweep none oracle_len 579; mode ns |
| 00807c30 | std_remove_if_ByPredicate | 749 | DIFFER(659v749) | -90 |  | yes | nosweep none oracle_len 749; mode ns |
| 00da8bf0 | NScript::CQ_MinionClifftopChaseScript::CMinionSpawnAdv::Main | 1,447 | DIFFER(1263v1447) | -184 |  | yes | run18: R1 port done (add-only MINIONSPAWNADV_INLINE: ctor+Alloc+Main in class, nf88 helper); trace 102/102 B path stock and T60 -> compile order, HELD… |
| 00e2ec30 | CV_AmbushScamScript::GetTrickster | 1,336 | DIFFER(1053v1336) | -283 |  | yes | DIFFER(1053v1336) |
| 00de4710 | NScript::CQ_RansomVictimScript::DisappearFollowers | 1,428 | DIFFER(1024v1428) | -404 |  | yes | DIFFER(1024v1428) |
| 00ef9280 | NScript::Cjoss_test_scriptsScript::Main | 3,158 | DIFFER(1972v3158) | -1186 |  | yes | DIFFER(1972v3158) |
| 00701010 | COpinionReactionManager::GetAttitudeOrReactionType | 1,405 | DIFFER(69v1405) | -1336 |  | yes | - - |
| 00daadd0 | NScript::CQ_NewOakValeIntroScript::Init | 3,306 | DIFFER(1757v3306) | -1549 |  | yes | run18 trial corrected: push_back called at 42 sites; HELD |

## 6. Draft does not compile at HEAD (SRC_FAIL at the 2026-12-09 regrade) (3)

| address | function | retail bytes | best grade | Δ bytes | hunks | draft | notes |
|---|---|---:|---|---:|---:|---|---|
| 005ac10e | CTCInventoryTrade::ConstructActualBuyInventoryPC | 3,532 | SRC_FAIL (earlier DIFFER(3532v3532)) |  |  | yes | codex pass24 PARKED: Retail reloads the category children before the frame in the subtitle join. The rebuilt instruction |
| 00baa870 | CEnginePrimitiveManagerRepeatedZSprites::RenderFromSortList | 4,600 | SRC_FAIL (earlier DIFFER(4600v4600)) |  |  | yes | acctC round six: round 6 final (2026-11-16): DIFFER(4600v4600); latest draft 00baa870.cpp + NOTES.md in the folder (grep |
| 00bd3070 | CEnginePrimitiveManagerAnimatedMeshesBase::RenderMeshPrimitive | 11,288 | SRC_FAIL (earlier DIFFER(11288v11288)) |  |  | yes | DIFFER(11288v11288) |

## 7. Draft on record, never graded (decode-only skeletons, or graded nowhere on record) (11)

| address | function | retail bytes | best grade | Δ bytes | hunks | draft | notes |
|---|---|---:|---|---:|---:|---|---|
| 012152d0 | Unwind@012152d0 | 8 |  |  |  | yes | unwind funclet of the unlanded 0x00C425E0 Hero_ProcessExperienceBlockParry (its handler stub 0x012152D8 is pushed at 0x00C425E2); lands with that func… |
| 0122a2f0 | DynamicInit_013bb6a4 | 10 |  |  |  | yes | atexit destructor for a function-local static; parked: needs the static's mangled block number (Ego_r scope 43 in PracticeAgainstApprentice...) to nam… |
| 006cddf0 | CGroundNavigatorExternalInterface::?IsMovementBlockedAt@CGroundNavigat | 1,044 |  |  |  | yes | draft is a decode-only skeleton from the 2026-10/11 hand runs, never graded on record (several of these x87-heavy bodies hit OBJDUMP_ERR in the 2026-11-11 Q4 regrade) |
| 00745840 | CTCPerceiveThing::CTCPerceiveThing::vfunc_11 | 1,068 |  |  |  | yes | draft is a decode-only skeleton from the 2026-10/11 hand runs, never graded on record (several of these x87-heavy bodies hit OBJDUMP_ERR in the 2026-11-11 Q4 regrade) |
| 008f12d0 | CTCTavernGameCardBase::ProcessInput | 1,095 |  |  |  | yes | draft is a decode-only skeleton from the 2026-10/11 hand runs, never graded on record (several of these x87-heavy bodies hit OBJDUMP_ERR in the 2026-11-11 Q4 regrade) |
| 00621f70 | CTCInventoryQuests::TakeQuest | 1,098 |  |  |  | yes | draft is a decode-only skeleton from the 2026-10/11 hand runs, never graded on record (several of these x87-heavy bodies hit OBJDUMP_ERR in the 2026-11-11 Q4 regrade) |
| 007d3f80 | CTCTavernGameCoinGolf::OnInitialActivate | 1,153 |  |  |  | yes | draft is a decode-only skeleton from the 2026-10/11 hand runs, never graded on record (several of these x87-heavy bodies hit OBJDUMP_ERR in the 2026-11-11 Q4 regrade) |
| 00446ef0 | CGamePlayerInterface::SetControlScheme | 1,174 |  |  |  | yes | draft is a decode-only skeleton from the 2026-10/11 hand runs, never graded on record (several of these x87-heavy bodies hit OBJDUMP_ERR in the 2026-11-11 Q4 regrade) |
| 007d2ff0 | CTCTavernGameCoinGolf::FrameUpdate | 1,192 |  |  |  | yes | draft is a decode-only skeleton from the 2026-10/11 hand runs, never graded on record (several of these x87-heavy bodies hit OBJDUMP_ERR in the 2026-11-11 Q4 regrade) |
| 008e5880 | CTCPhysicsStandard::PerformStepBasedMovement | 1,210 |  |  |  | yes | draft is a decode-only skeleton from the 2026-10/11 hand runs, never graded on record (several of these x87-heavy bodies hit OBJDUMP_ERR in the 2026-11-11 Q4 regrade) |
| 00605ce0 | CTCInventoryMap::UpdateVisitedRegions | 1,226 |  |  |  | yes | draft is a decode-only skeleton from the 2026-10/11 hand runs, never graded on record (several of these x87-heavy bodies hit OBJDUMP_ERR in the 2026-11-11 Q4 regrade) |

## 8. No draft on record (11)

| address | function | retail bytes | best grade | Δ bytes | hunks | draft | notes |
|---|---|---:|---|---:|---:|---|---|
| 00a43ed0 | FUN_00a43ed0 | 5 (est.) |  |  |  | none | added to the function list 2026-12-09 (real start; replaces a bogus row or was uncatalogued); never drafted |
| 00797750 | FUN_00797750 | 11 |  |  |  | none | small helper added to the function list 2026-12-01 (unlisted start); never drafted |
| 00797740 | FUN_00797740 | 14 |  |  |  | none | small helper added to the function list 2026-12-01 (unlisted start); never drafted |
| 009322b0 | operator!=<CThingBuilding> | 19 |  |  |  | none | small helper added to the function list 2026-12-01 (unlisted start); never drafted |
| 00a43ee0 | FUN_00a43ee0 | 49 (est.) |  |  |  | none | added to the function list 2026-12-09 (real start; replaces a bogus row or was uncatalogued); never drafted |
| 00419ca0 | FUN_00419ca0 | 55 (est.) |  |  |  | none | added to the function list 2026-12-09 (real start; replaces a bogus row or was uncatalogued); never drafted |
| 00a43e80 | FUN_00a43e80 | 69 (est.) |  |  |  | none | added to the function list 2026-12-09 (real start; replaces a bogus row or was uncatalogued); never drafted |
| 00419d30 | FUN_00419d30 | 82 (est.) |  |  |  | none | added to the function list 2026-12-09 (real start; replaces a bogus row or was uncatalogued); never drafted |
| 007fa230 | FUN_007fa230 | 90 (est.) |  |  |  | none | added to the function list 2026-12-09 (real start; replaces a bogus row or was uncatalogued); never drafted |
| 00a43df0 | CVertexBufferWin32_SizeofElements | 130 (est.) |  |  |  | none | added to the function list 2026-12-09 (real start; replaces a bogus row or was uncatalogued); never drafted |
| 00419880 | HeroAbility_StringToID | 1,051 (est.) |  |  |  | none | added to the function list 2026-12-09 (real start; replaces a bogus row or was uncatalogued); never drafted |
