# Missing retail .text code: inventory (MC1, 2026-12-18)

Read-only. Inputs: a fresh run of `tools/function_partition.py` on wt_p3_root @ 3030fe716b (2 docs commits behind origin 52cad2a275;
no landing paths differ), the landed sets of `tools/landed_metrics.py` (catalog 58,638 rows), the symbol map out_7eefa5473e,
`manifest-gaps.tsv`, `interior_rows.tsv`, `$S/missing109.tsv`, and the retail image. Script: `tools/inventory.py` (this folder).
Every byte of .text (14,858,408) is in exactly one bucket below; the landed catalog rows cover 10,100,338.

## Byte accounting of what no landed row covers

| kind | units | bytes | what it is |
|---|---:|---:|---|
| padding (int3 / nop between units, incl. the 2.95 MB int3 block at 0x00F3FE22) | - | 3,688,804 | nothing to author |
| padding inside a PARTIAL unit (tail-jmp rows whose scanned span ran into the int3 after them) | 45 | 272 | nothing to author; scanner artefact |
| EH `__ehhandler$` thunks (10 B, `mov eax,FuncInfo; jmp __CxxFrameHandler`) | 811 | 8,110 | emitted by the (complete) parent's own object; ungraded, not missing |
| import thunks (`jmp [__imp_..]`, 6 B) | 9 | 54 | 4 in game code + 5 in the DirectShow CAMMsgEvent area; toolchain_library class |
| data in .text (DIOBJECTDATAFORMAT tables of dinput8.lib, 0x00BFF049..0x00C003E0) | 5 | 5,011 | library data; grade toolchain_library candidate |
| **real code, referenced** (reachable from the entry / a vftable / a callback, or named by the link probe's 109) | **328** | **132,965** | **the phase-2 queue** |
| real code referenced only from unreached code | 12 | 717 | dead-code chains |
| **real code, unreferenced** (found only after padding) | **44,956** | **922,137** | owner ruling needed (see below) |

Known-but-unlanded check: `landed_metrics.json` known 58,679 v landed 58,673: the 6 auth11 leftovers. The 7th non-genuine known is
0x009051D0 (baked_string grade, 25 B), not missing code. All 6 leftovers and all 109 probe addresses are in the referenced class.

## Referenced missing code (328 units, 132,965 B)
- 109 link-probe addresses: 25,404 B (2 of them are auth11 leftovers: D0EE70, EE91E0).
- 4 more auth11 leftovers (CF0D20, CF4EC0, E20600, E93EB0): 28,750 B.
- 215 others: 78,811 B. Of these, 82 have a map name; 133 have none (vftable slots of unnamed classes, DirectShow base-class
  slots, CSoundManagerLH / CPersistContext helpers, NUISystem slider handlers ...).
- By size: 139 units <= 16 B (1,127 B: empty virtuals, `return const` slots, 11-byte `DeleteData` callbacks, adjustor thunks),
  130 units 17..256 B (9,811 B), 59 units > 256 B (122,027 B).
- Biggest: eleven quest-script `Main` bodies that are vftable slots with no manifest row at all: CWhisperAlly 10,936, CNymph 7,386,
  CJames 6,238, CSkillApprentice 6,004, CWillApprentice 5,652, CRoth 5,364, CGranny 4,842, CBirdKiller 4,404, CFishCompOrganiser 2,653,
  CSingingStone 1,584 (+ the 4 auth11 Mains); CPSCEmitterGeneric InterpolateTo 3,114 / Update 1,603; CTCWillEnflame / ForcePushPower /
  WillLightning FrameUpdate 2,284 / 1,998 / 1,636; CSystemManager::WinProcedure 1,382.
- 21 PARTIAL units (3,038 B uncovered): a landed row shorter than the scanned function (e.g. 0x005DEDC0 SortAndTrim covers 94 of
  2,064 B per the scan; 0x00A996D0 ~C3DAnimFileLoader; six NParticleEngine Alloc factories at 0x00AF7D10..). These need a length check,
  not new rows; listed in REFERENCED.tsv with status PARTIAL.

## Unreferenced missing code (44,956 units, 922,137 B)
Real functions (spot-checked: an SSE 64-byte copy, an STLport `__copy_backward`, a global-object forwarder), spread over the whole
image, almost none with a manifest row or a map name (map names: ~730; the map was only computed for tracked addresses). By shape:
- 23,198 byte-identical to a landed function (221,697 B): `ret` 2,782; `ret N` 656; <=16 B 17,115; jmp forwarders 181.
  HANDOFF 2026-12-04 says "The 22.9k unreferenced lookalikes are not to be landed."
- 21,758 distinct (700 KB): jmp forwarders 1,146 (ROADMAP "Unlisted forwarder bodies", coverage work after PLAN3);
  <=16 B 6,769; 17..64 B 11,855 (369 KB); 65..256 B 1,884 (171 KB); >256 B 127 (85 KB).
- No ruling found for the distinct unreferenced set. It is the bulk (~7 %) of the retail code bytes; a byte-exact full rebuild needs it.

## Files
- `INVENTORY.tsv`: every non-padding uncovered unit (start, end, end incl. padding, size, uncovered bytes, kind, partition status /
  evidence, identical_to_landed, map name / tier / tracker status, callers and pointers (first 4 each), flags, previous landed row and its grade).
- `REFERENCED.tsv`: the 328 referenced units, smallest first (phase-2 order).
- `part/FUNCTIONS.tsv`, `part_commit/`: the partition run (scratch; PDB-free, no retail bytes).

## Referenced list, biggest first
| address | bytes uncovered | status | map name (or neighbour) | tier | flags |
|---|---:|---|---|---|---|
| 0x00E20600 | 14510 | MISSING | ?Main@CTraderToEscort@CQR_EscortTraderScript@NScript@@EAEXXZ | P1 | unlanded_known,manifest_row |
| 0x00F22D80 | 10936 | MISSING | ?Main@CWhisperAlly@CQ_ArenaScript@NScript@@EAEXXZ | P1 |  |
| 0x00D93C30 | 7386 | MISSING | ?Main@CNymph@CQ_HobbeCaveScript@NScript@@EAEXXZ | P1 |  |
| 0x00D95910 | 6238 | MISSING | ?Main@CJames@CQ_HobbeCaveScript@NScript@@EAEXXZ | P1 |  |
| 0x00CF4EC0 | 6164 | MISSING | ?Main@CFanMarker@CQ_ArenaHoldingScriptScript@NScript@@EAEXXZ | P1 | unlanded_known,manifest_row,manifest_gap |
| 0x00D4C720 | 6004 | MISSING | ?Main@CSkillApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ | P1 |  |
| 0x00D4EFE0 | 5652 | MISSING | ?Main@CWillApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ | P1 |  |
| 0x00F21880 | 5364 | MISSING | ?Main@CRoth@CQ_ArenaScript@NScript@@EAEXXZ | P1 |  |
| 0x00E93EB0 | 5321 | MISSING | ?Main@CV_HauntedHouseScript@NScript@@UAEXXZ | P1 | unlanded_known,manifest_row |
| 0x00D92940 | 4842 | MISSING | ?Main@CGranny@CQ_HobbeCaveScript@NScript@@EAEXXZ | P1 |  |
| 0x00D4DEA0 | 4404 | MISSING | ?Main@CBirdKiller@CQ_GuildTrainingScript@NScript@@EAEXXZ | P1 |  |
| 0x00D109F0 | 3890 | MISSING | ?BanditKingMissionProcess@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ | P2 | missing109 |
| 0x00B122C0 | 3114 | MISSING | ?InterpolateTo@CPSCEmitterGeneric@NParticleEngine@@UAEXABVCPSCBase@2@M@Z | P1 |  |
| 0x00D0FE80 | 2921 | MISSING | ?ProcessHostageCutscenes@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ | P2 | missing109,manifest_gap |
| 0x00CF0D20 | 2755 | MISSING | ?Main@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@EAEXXZ | P1 | unlanded_known,manifest_row,manifest_gap |
| 0x00E801A0 | 2653 | MISSING | ?Main@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@EAEXXZ | P1 |  |
| 0x007A4660 | 2284 | MISSING | ?FrameUpdate@CTCWillEnflame@@UAEXXZ | P2 |  |
| 0x007A56B0 | 1998 | MISSING | ?FrameUpdate@CTCForcePushPower@@UAEXXZ | P2 |  |
| 0x00D0EE70 | 1989 | MISSING | ?CheckForFirstAreaMassacre@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ | P2 | missing109,unlanded_known,manifest_row |
| 0x005DEDC0 | 1970 | PARTIAL | ?SortAndTrim@?$CVectorMap@KVCAnimationEntry@@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@@QAEXXZ | DESC | manifest_row |
| 0x007A2640 | 1636 | MISSING | ?FrameUpdate@CTCWillLightning@@UAEXXZ | P1 |  |
| 0x00B11C70 | 1603 | MISSING | ?Update@CPSCEmitterGeneric@NParticleEngine@@UAEXAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AA_N@Z | P1 |  |
| 0x00ED3370 | 1584 | MISSING | ?Main@CSingingStone@CV_SingingStonesScript@NScript@@EAEXXZ | CAND |  |
| 0x009A5B60 | 1382 | MISSING | ?WinProcedure@CSystemManager@@CGJPAUHWND__@@IIJ@Z | P1 | missing109,manifest_gap |
| 0x0054D170 | 1259 | MISSING | (no map name; after 0054cbf0 NUISystem::CFrontEndList::ChangeState) |  |  |
| 0x004FFF1A | 786 | MISSING | (no map name; after 004ff920 CWorldMap::Update) |  |  |
| 0x009056F0 | 721 | MISSING | ?IsToFireRangedWeaponAtTarget@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z | P1 | missing109 |
| 0x00CA3150 | 707 | MISSING | (no map name; after 00ca2bb0 floor1_encode) |  |  |
| 0x00D9D650 | 667 | MISSING | ?CheckToSeeIfWhisperHit@CQ_HobbeToothContestScript@NScript@@QAEXVCScriptThing@@@Z | CAND | missing109,manifest_gap |
| 0x00DBE890 | 647 | MISSING | ?WatchBarrels@CQ_NewOakValeIntroScript@NScript@@QAEXXZ | P2 | missing109,manifest_gap |
| 0x00EE91E0 | 613 | MISSING | ?Main@CGlobal_DebugCycleThroughSpeechScript@NScript@@UAEXXZ | P1 | missing109,unlanded_known,manifest_row |
| 0x00548F40 | 599 | MISSING | (no map name; after 00548b50 NUISystem::CTextSlider::AdjustValueToProfile) |  |  |
| 0x00905A20 | 516 | MISSING | ?IsTargetInLineOfSight@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z | P1 | missing109 |
| 0x00AB6B10 | 506 | MISSING | ?EnumAndInit@CJoystickDX@@KGHPBUDIDEVICEINSTANCEW@@PAX@Z | P1 | missing109,manifest_gap |
| 0x00CE4410 | 494 | MISSING | ?BoastOrchardFarmNoArtefactsLost@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P2 | missing109 |
| 0x005453D0 | 456 | MISSING | (no map name; after 00544d20 NUISystem::CSpellContainerList::ProcessEvent) |  |  |
| 0x00CE3D90 | 434 | MISSING | ?BoastUseNoWeapons@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109,manifest_gap |
| 0x00CE48A0 | 404 | MISSING | ?BoastDarkwoodPickpocketedAllTraders@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00CE5C80 | 397 | MISSING | ?BoastBountyHuntTimeLimit@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00CE3F50 | 384 | MISSING | ?BoastDoQuestNaked@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00CE4290 | 382 | MISSING | ?BoastTakeNoDamage@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109,manifest_gap |
| 0x00D68AE0 | 365 | MISSING | ?DoMission@CQ_GuildTrainingWoodsWillScript@NScript@@QAEXXZ | P1 | missing109,manifest_gap |
| 0x00CE5250 | 333 | MISSING | ?BoastOrchardFarmKillNoBandits@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109,manifest_gap |
| 0x00CE53A0 | 333 | MISSING | ?BoastOrchardFarmKillNoGuards@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00CB2440 | 323 | MISSING | _ImmGetCandidateListA@16 | CAND | missing109,manifest_gap |
| 0x00CE5A20 | 317 | MISSING | ?BoastAmbushTradersKillNone@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00CE57A0 | 312 | MISSING | ?BoastAmbushTradersKillAllGuards@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109,manifest_gap |
| 0x00CE58E0 | 312 | MISSING | ?BoastAmbushTradersKillAllTraders@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00CE4770 | 296 | MISSING | ?BoastDarkwoodSaveAllTraders@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109,manifest_gap |
| 0x00CE4A40 | 296 | MISSING | ?BoastMadBomberNoBombsExplode@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00CE4DF0 | 296 | MISSING | ?BoastHobbeCaveBoyUnharmed@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00CE4F20 | 296 | MISSING | ?BoastBanditCampKillNoBandits@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00CE54F0 | 296 | MISSING | ?BoastBanditCampKillManyBandits@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00CE5B60 | 288 | MISSING | ?BoastAmbushTradersUnassisted@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00D2D410 | 282 | MISSING | ?FadeCreatureUp@CQ_EndGameFocalSitesScript@NScript@@QAEXVCScriptThing@@@Z | P1 | missing109,manifest_gap |
| 0x00CE6090 | 280 | MISSING | ?BoastHangingTreeProtectAllGuards@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109,manifest_gap |
| 0x00CE61B0 | 280 | MISSING | ?BoastHangingTreeProtectAllBandits@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z | P1 | missing109 |
| 0x00F09830 | 278 | MISSING | (no map name; after 00f09640 NScript::CQ_AmbushTradersScript::CAT_BanditContact::Init) |  | missing109,manifest_gap |
| 0x006436C0 | 272 | MISSING | ?_M_fill_insert@?$vector@W4MinimapTheme@CMinimapData@@V?$allocator@W4MinimapTheme@CMinimapData@@@std@@@std@@QAEXPAW4MinimapTheme@CMinimapData@@IABW434@@Z | STD | missing109 |
| 0x00B20090 | 241 | MISSING | (no map name; after 00b1ffc0 CPSCDecalRenderer::~CPSCDecalRenderer) |  |  |
| 0x0084FEA0 | 236 | MISSING | ?OnInit@CCameraPointModeBase@NCameraModes@@UAEXXZ | P1 |  |
| 0x00CA9D70 | 225 | PARTIAL | ?NonDelegatingQueryInterface@CBaseAllocator@@UAGJABU_GUID@@PAPAX@Z | LIB | manifest_row,manifest_gap |
| 0x0055A660 | 224 | MISSING | (no map name; after 0055a5d0 NUISystem::CDraggable::OnLeftClicked) |  |  |
| 0x0084FDC0 | 221 | MISSING | ?Update@CCameraPointModeBase@NCameraModes@@UAEXXZ | P1 |  |
| 0x00CB2230 | 209 | MISSING | static _ImmGetCandidateList | CAND | missing109,manifest_gap |
| 0x00DCA590 | 202 | MISSING | ?FadeObjectUp@CQ_OpeningGraveyardSecretPassageScript@NScript@@QAEXVCScriptThing@@@Z | P1 | missing109 |
| 0x0055A7C0 | 201 | MISSING | (no map name; after 0055a5d0 NUISystem::CDraggable::OnLeftClicked) |  |  |
| 0x00A3E850 | 201 | MISSING | (no map name; after 00a3e830 CSoundManagerLH::SetMonitorAllowedPostStopTailDurationMS) |  |  |
| 0x00A3E6A0 | 191 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00D16AF0 | 184 | MISSING | (no map name; after 00d169e0 NScript::CQ_BountyHuntScript::CBH_GangDeputy2::Init) |  | missing109,manifest_gap |
| 0x00404D50 | 183 | MISSING | ?Callback_DrawRect@CIME@NUISystem@@SIXHHHHK@Z | P1 | missing109 |
| 0x00E1F520 | 183 | MISSING | (no map name; after 00e1f3e0 NScript::CQR_EscortTraderScript::CAttackingBandit::Init) |  | missing109,manifest_gap |
| 0x00B11BD0 | 159 | MISSING | ?GetUpdateParam@CPSCEmitterGeneric@NParticleEngine@@UAE_NAAVC3DVector@@KM_NABV?$CParticleUpdateParameters@KK@2@K@Z | P1 |  |
| 0x00D0B2D0 | 145 | MISSING | ?Alloc@CCROWDBANDITS@CQ_BanditCampBossBattleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z | P1 | missing109 |
| 0x00D407C0 | 145 | MISSING | ?Alloc@CSpeedFriend@CQ_GuildTrainingScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z | P1 | missing109 |
| 0x00E5B2D0 | 145 | MISSING | ?Alloc@CBeggarBully@CV_BeggarAndChildScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z | P1 | missing109 |
| 0x00EA4FF0 | 145 | MISSING | ?Alloc@CLostTraderBrother@CV_LostTraderScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z | P1 | missing109 |
| 0x00ECC960 | 145 | MISSING | ?Alloc@CTalkingTrader2@CV_SickChildScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z | P1 | missing109 |
| 0x00ED16E0 | 145 | MISSING | ?Alloc@CManWithDoorName@CV_SingingStonesScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z | P1 | missing109 |
| 0x005498E0 | 136 | MISSING | (no map name; after 00549440 NUISystem::CTextSlider::ProcessEvent) |  |  |
| 0x00549970 | 136 | MISSING | (no map name; after 00549440 NUISystem::CTextSlider::ProcessEvent) |  |  |
| 0x0054B240 | 136 | MISSING | (no map name; after 0054ac90 NUISystem::CSlider::ProcessEvent) |  |  |
| 0x0054B2D0 | 136 | MISSING | (no map name; after 0054ac90 NUISystem::CSlider::ProcessEvent) |  |  |
| 0x0055BDF0 | 136 | MISSING | (no map name; after 0055bde0 NUISystem::CHoverable::OnDeactivate) |  |  |
| 0x0055BE80 | 136 | MISSING | (no map name; after 0055bde0 NUISystem::CHoverable::OnDeactivate) |  |  |
| 0x00C5DAA0 | 129 | MISSING | (no map name; after 00c5da70 _global::IsWindows9x) |  | missing109,manifest_gap |
| 0x00C5E220 | 126 | MISSING | (no map name; after 00c5e1c0 CThread::Close) |  | missing109 |
| 0x0055A740 | 125 | MISSING | ?OnUnhovered@CDraggable@NUISystem@@MAEXXZ | CAND |  |
| 0x00CB25F0 | 115 | MISSING | (no map name; after 00cb2590 _global::ComposeCandidateLine) |  | missing109,manifest_gap |
| 0x0084FF90 | 108 | MISSING | ?GetPhysicsMode@CCameraPointModeBase@NCameraModes@@UAE?AV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@XZ | P1 |  |
| 0x00C33600 | 102 | PARTIAL | (no map name; after 00c33600 CUnprovenForwarder_00c33600) |  | manifest_row |
| 0x00C5E330 | 96 | MISSING | ?NotifyProc@CSalOutputKS@@CGKPAX@Z | DESC | missing109 |
| 0x00F21660 | 96 | MISSING | (no map name; after 00f21590 NScript::CQ_ArenaScript::GetEndRoundQuestion) |  |  |
| 0x00F216C0 | 96 | MISSING | (no map name; after 00f21590 NScript::CQ_ArenaScript::GetEndRoundQuestion) |  |  |
| 0x00F21720 | 96 | MISSING | (no map name; after 00f21590 NScript::CQ_ArenaScript::GetEndRoundQuestion) |  |  |
| 0x00F21780 | 96 | MISSING | (no map name; after 00f21590 NScript::CQ_ArenaScript::GetEndRoundQuestion) |  |  |
| 0x00905690 | 93 | MISSING | ?IsToLoadRangedWeapon@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z | P1 | missing109,manifest_gap |
| 0x00A3E920 | 91 | MISSING | (no map name; after 00a3e830 CSoundManagerLH::SetMonitorAllowedPostStopTailDurationMS) |  |  |
| 0x00A3EA20 | 90 | MISSING | (no map name; after 00a3e830 CSoundManagerLH::SetMonitorAllowedPostStopTailDurationMS) |  |  |
| 0x00A3EA80 | 90 | MISSING | (no map name; after 00a3e830 CSoundManagerLH::SetMonitorAllowedPostStopTailDurationMS) |  |  |
| 0x00C5CA00 | 89 | MISSING | (no map name; after 00c5c980 _global::SpeakerToChannelIndex) |  |  |
| 0x00AF7D10 | 88 | PARTIAL | ?Alloc@CPSCRenderSprite@NParticleEngine@@SIPAVCPSCBase@2@XZ | P3 | manifest_row |
| 0x00AF7D80 | 88 | PARTIAL | ?Alloc@CPSCRenderMesh@NParticleEngine@@SIPAVCPSCBase@2@XZ | P3 | manifest_row |
| 0x00AF7ED0 | 88 | PARTIAL | ?Alloc@CPSCEmitterGeneric@NParticleEngine@@SIPAVCPSCBase@2@XZ | P3 | manifest_row |
| 0x00545370 | 87 | MISSING | (no map name; after 00544d20 NUISystem::CSpellContainerList::ProcessEvent) |  |  |
| 0x00AF7DF0 | 85 | PARTIAL | ?Alloc@CPSCSingleSprite@NParticleEngine@@SIPAVCPSCBase@2@XZ | P2 | manifest_row |
| 0x00AF7E60 | 85 | PARTIAL | ?Alloc@CPSCUpdateNormal@NParticleEngine@@SIPAVCPSCBase@2@XZ | P2 | manifest_row |
| 0x00AF7F40 | 85 | PARTIAL | ?Alloc@CPSCOrbit@NParticleEngine@@SIPAVCPSCBase@2@XZ | P3 | manifest_row |
| 0x00548AF0 | 84 | MISSING | (no map name; after 00548790 NUISystem::CTextSlider::GetValueFromProfile) |  |  |
| 0x00905C30 | 81 | MISSING | ?OnStartContinueAiming@NCombatSequenceOnStartModules@@YIXAAVCThingCreatureBase@@0@Z | P1 | missing109 |
| 0x00CA9750 | 78 | MISSING | ?NonDelegatingQueryInterface@CDynamicOutputPin@@UAGJABU_GUID@@PAPAX@Z | LIB |  |
| 0x009059D0 | 75 | MISSING | ?IsAbleToSummon@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z | P1 | missing109 |
| 0x0052F350 | 72 | MISSING | ?IsAllowedToScroll@CComponent@NUISystem@@UBE_NXZ | P1 | missing109 |
| 0x00A3E9D0 | 72 | MISSING | (no map name; after 00a3e830 CSoundManagerLH::SetMonitorAllowedPostStopTailDurationMS) |  |  |
| 0x00413880 | 71 | MISSING | ?GConsoleEnableCodeSectionLoading@@YIXABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z | STD | missing109 |
| 0x00A3E980 | 68 | MISSING | (no map name; after 00a3e830 CSoundManagerLH::SetMonitorAllowedPostStopTailDurationMS) |  |  |
| 0x00F217E0 | 67 | MISSING | (no map name; after 00f21590 NScript::CQ_ArenaScript::GetEndRoundQuestion) |  |  |
| 0x00F21830 | 67 | MISSING | (no map name; after 00f21590 NScript::CQ_ArenaScript::GetEndRoundQuestion) |  |  |
| 0x0048BC70 | 65 | MISSING | (no map name; after 0048bc40 CThing::IsIncludedInThingScans) |  | missing109,manifest_gap |
| 0x00413800 | 64 | MISSING | ?GConsoleSetLevel@@YIXABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z | STD | missing109 |
| 0x00413840 | 64 | MISSING | ?GConsoleSetStartingHolySite@@YIXABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z | STD | missing109 |
| 0x00D0B380 | 60 | MISSING | (no map name; after 00d0a830 NScript::CQ_BanditCampBossBattleScript::CBanditKing::Main) |  |  |
| 0x00CA56A0 | 58 | MISSING | ?Notify@CBaseVideoRenderer@@UAGJPAUIBaseFilter@@UtagQuality@@@Z | LIB |  |
| 0x00B239C0 | 53 | PARTIAL | ?UpdateTextureMorphCache@CEngine@@UAEXABV?$CArray@VCEngineTextureMorph@@@@_NMPBV?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@@Z | P2 | manifest_row |
| 0x00462FB1 | 51 | MISSING | ??4CUILocaleGraphicsDef@NUISystem@@QAEAAV01@ABV01@@Z | P3 | missing109 |
| 0x00A3EAE0 | 50 | MISSING | (no map name; after 00a3e830 CSoundManagerLH::SetMonitorAllowedPostStopTailDurationMS) |  |  |
| 0x00CDF130 | 48 | MISSING | (no map name; after 00cdf120 NScript::CIsThingAlive::operator()) |  |  |
| 0x00C29E00 | 47 | MISSING | (no map name; after 00c29dc0 CSoundEventGroup::GetPositionFlag) |  |  |
| 0x00C5D720 | 45 | MISSING | (no map name; after 00c5d700 CCountedSection_00c5d700::Decrement) |  | missing109,manifest_gap |
| 0x00CDD070 | 45 | MISSING | (no map name; after 00cdcf80 CPersistContext::TransferVector<bool>) |  |  |
| 0x00F29F70 | 45 | MISSING | ??4CRegionScriptDef@@QAEAAV0@ABV0@@Z | P1 |  |
| 0x0052F2D0 | 40 | MISSING | ?SetRelativeRenderZoom@CComponent@NUISystem@@UAE?AVC2DVector@@V3@@Z | P1 | missing109 |
| 0x00C29DD0 | 40 | MISSING | (no map name; after 00c29dc0 CSoundEventGroup::GetPositionFlag) |  |  |
| 0x00C29E30 | 40 | MISSING | (no map name; after 00c29dc0 CSoundEventGroup::GetPositionFlag) |  |  |
| 0x00C29E70 | 40 | MISSING | (no map name; after 00c29dc0 CSoundEventGroup::GetPositionFlag) |  |  |
| 0x00ED39A0 | 40 | MISSING | ?Alloc@CV_SingingStonesScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z | P2 | missing109 |
| 0x0055A630 | 39 | MISSING | (no map name; after 0055a5d0 NUISystem::CDraggable::OnLeftClicked) |  |  |
| 0x0099FF80 | 38 | MISSING | (no map name; after 0099ff20 CFileInstaller::CActiveFile::OnReadFinished) |  |  |
| 0x00CA5230 | 38 | MISSING | ?SetMediaType@CRendererInputPin@@UAEJPBVCMediaType@@@Z | LIB |  |
| 0x00F336A0 | 38 | MISSING | (no map name; after 00f334e0 CPersistContext::TransferVectorOfSubComponents<CConversation>) |  |  |
| 0x00643430 | 34 | MISSING | (no map name; after 00642aa0 CMinimapData::PopulateMinimapThemeList) |  |  |
| 0x00534B4E | 32 | MISSING | (no map name; after 005348e0 std::__find<unsigned long*, unsigned long>) |  |  |
| 0x00C5EE30 | 32 | MISSING | (no map name; after 00c5ee20 CVtable_012b9174::Uninitialize) |  |  |
| 0x008500B0 | 31 | MISSING | ??_GCPhysicsTargetModelGoTo@NCameraModes@@UAEPAXI@Z | P1 |  |
| 0x009055E0 | 31 | MISSING | ?IsBalverineAbleToLunge@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z | P2 | missing109,manifest_gap |
| 0x0097C740 | 31 | MISSING | ??_GCEventCreatureCharging@NEntityEvents@@UAEPAXI@Z | P1 |  |
| 0x00D0EBA0 | 31 | MISSING | (no map name; after 00d0d910 NScript::CQ_BanditCampBossBattleScript::CGate2Guard1::Main) |  |  |
| 0x00CAF460 | 30 | MISSING | (no map name; after 00caf430 CDeferredCommand::QueryInterface) |  |  |
| 0x00A42810 | 29 | MISSING | ?IsResourceLoaded@CData@CLipSyncDataBankEntry@@UBE_NXZ | P1 |  |
| 0x00F33660 | 28 | MISSING | (no map name; after 00f334e0 CPersistContext::TransferVectorOfSubComponents<CConversation>) |  |  |
| 0x00F336D0 | 28 | MISSING | (no map name; after 00f334e0 CPersistContext::TransferVectorOfSubComponents<CConversation>) |  |  |
| 0x00A3E760 | 27 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E780 | 27 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E7A0 | 27 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E7C0 | 27 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00905510 | 26 | MISSING | ?IsTargetHealthOver75Percent@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z | P2 | missing109 |
| 0x00C12040 | 26 | PARTIAL | (no map name; after 00c12040 CV_BordelloScript::HeroWorksInBrothel) |  | manifest_row |
| 0x0052F3C0 | 25 | MISSING | ?PositionParentDying@CComponent@NUISystem@@UAEXPAV12@@Z | P1 | missing109 |
| 0x0064427C | 25 | MISSING | ?ClearPrimitivesIfNecessary@CDrawRenown@NPlayerGui@@UAEXXZ | P1 |  |
| 0x00644295 | 25 | MISSING | ?ClearPrimitivesIfNecessary@CDrawMorality@NPlayerGui@@UAEXXZ | P1 |  |
| 0x0052F230 | 24 | MISSING | ?SetRelativeParentPosition@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z | P1 | missing109 |
| 0x0052F250 | 24 | MISSING | ?SetRelativeParentZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z | P1 | missing109 |
| 0x0052F270 | 24 | MISSING | ?GetRelativeRenderPosition@CComponent@NUISystem@@UAE?AVC2DVector@@XZ | P1 | missing109 |
| 0x0052F290 | 24 | MISSING | ?GetRelativeRenderZoom@CComponent@NUISystem@@UAE?AVC2DVector@@XZ | P1 | missing109 |
| 0x005455B0 | 24 | MISSING | ?SetZoomCenter@CZoomingComponent@NUISystem@@UAEXAAVC2DVector@@@Z | CAND |  |
| 0x00905530 | 24 | MISSING | ?IsMyHealthBelow30Percent@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z | P2 | missing109 |
| 0x00996BC0 | 24 | PARTIAL | ?ReserveSize@CMemoryDataOutputStream@@QAEXK@Z | P1 | manifest_row |
| 0x00A3E540 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E560 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E580 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E5A0 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E5C0 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E5E0 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E600 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E620 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E640 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E660 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E680 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00A3E7E0 | 24 | MISSING | (no map name; after 00a3e520 CSoundManagerLH::StopMusic) |  |  |
| 0x00F33680 | 24 | MISSING | (no map name; after 00f334e0 CPersistContext::TransferVectorOfSubComponents<CConversation>) |  |  |
| 0x0052F2B0 | 23 | MISSING | ?SetRelativeRenderPosition@CComponent@NUISystem@@UAEXVC2DVector@@@Z | P1 | missing109 |
| 0x00C33670 | 22 | PARTIAL | (no map name; after 00c33670 _global::Static_Enable2DSceneRendering_on_0143bb58_00c33670) |  | manifest_row |
| 0x00CDD050 | 22 | MISSING | (no map name; after 00cdcf80 CPersistContext::TransferVector<bool>) |  |  |
| 0x00404F00 | 21 | MISSING | ?Callback_OnChar@CIME@NUISystem@@SIX_W@Z | CAND | missing109,manifest_gap |
| 0x0052F210 | 21 | MISSING | ?CanMove@CComponent@NUISystem@@UAE?AVC2DVector@@ABV3@@Z | P1 | missing109 |
| 0x00CA7D80 | 20 | MISSING | ?NonDelegatingRelease@CBasePin@@UAGKXZ | CAND |  |
| 0x00ED1790 | 20 | MISSING | (no map name; after 00ed14e0 NScript::CV_SingingStonesScript::CSingingStone::Init) |  |  |
| 0x004D0055 | 19 | MISSING | (no map name; after 004cffb0 std::_Rb_tree_base<unsigned_long,_class_std::allocator<unsigned_long>>::~_Rb_tree_base<unsigned_long,_class_std::allocator<unsigned_long>>) |  |  |
| 0x00C336A0 | 18 | PARTIAL | (no map name; after 00c336a0 _global::Static_UpdateRenderState_on_0143bb58_00c336a0) |  | manifest_row |
| 0x00A3BD10 | 16 | MISSING | (no map name; after 00a3bd00 CBaseVideoRenderer::QueryInterface) |  |  |
| 0x00A3BD20 | 16 | MISSING | (no map name; after 00a3bd00 CBaseVideoRenderer::QueryInterface) |  |  |
| 0x00CA5690 | 16 | MISSING | ?SetSink@CBaseVideoRenderer@@UAGJPAUIQualityControl@@@Z | CAND |  |
| 0x00CA62E0 | 16 | MISSING | (no map name; after 00ca62d0 CBaseFilter::QueryInterface) |  |  |
| 0x00CA62F0 | 16 | MISSING | (no map name; after 00ca62d0 CBaseFilter::QueryInterface) |  |  |
| 0x00CAA480 | 16 | MISSING | (no map name; after 00caa470 CBaseAllocator::QueryInterface) |  |  |
| 0x00CAA490 | 16 | MISSING | (no map name; after 00caa470 CBaseAllocator::QueryInterface) |  |  |
| 0x00CAF440 | 16 | MISSING | (no map name; after 00caf430 CDeferredCommand::QueryInterface) |  |  |
| 0x00CAF450 | 16 | MISSING | (no map name; after 00caf430 CDeferredCommand::QueryInterface) |  |  |
| 0x00CAFC50 | 16 | MISSING | ?AddRef@CPosPassThru@@UAGKXZ | CAND |  |
| 0x00CAFC60 | 16 | MISSING | ?Release@CPosPassThru@@UAGKXZ | CAND |  |
| 0x00CAFCB0 | 16 | PARTIAL | ??_GCPosPassThru@@W7AEPAXI@Z | CAND |  |
| 0x0052F1C0 | 15 | MISSING | ?IsLayerIndependent@CComponent@NUISystem@@UBE_NXZ | P1 | missing109 |
| 0x0052F3A0 | 15 | MISSING | ?IsUsingRelativeZoom@CComponent@NUISystem@@UBE_NXZ | P1 | missing109 |
| 0x00A996D0 | 15 | PARTIAL | ??1C3DAnimFileLoader@@UAE@XZ | P1 | manifest_row |
| 0x00CA5220 | 15 | MISSING | ?Inactive@CRendererInputPin@@UAEJXZ | CAND |  |
| 0x0052F1E0 | 14 | MISSING | ?IsPositionIsCenter@CComponent@NUISystem@@UBE_NXZ | P1 | missing109 |
| 0x0052F340 | 14 | MISSING | ?HasState@CComponent@NUISystem@@UAE_NK@Z | P1 | missing109 |
| 0x0052F300 | 13 | MISSING | ?SetPositionParent@CComponent@NUISystem@@UAEXPAV12@@Z | P1 | missing109 |
| 0x0052F330 | 13 | MISSING | ?SetParent@CComponent@NUISystem@@UAEXPAV12@@Z | P1 | missing109 |
| 0x005455A0 | 13 | MISSING | (no map name; after 00544d20 NUISystem::CSpellContainerList::ProcessEvent) |  |  |
| 0x00710137 | 13 | MISSING | (no map name; after 007100a0 std::for_each) |  |  |
| 0x00A3BD60 | 13 | MISSING | ?QueryInterface@CBaseVideoRenderer@@WNE@AGJABU_GUID@@PAPAX@Z | CAND |  |
| 0x00A3BD70 | 13 | MISSING | ?AddRef@CBaseVideoRenderer@@WNE@AGKXZ | CAND |  |
| 0x00A3BD80 | 13 | MISSING | ?Release@CBaseVideoRenderer@@WNE@AGKXZ | CAND |  |
| 0x00A3BD90 | 13 | MISSING | ?QueryInterface@CBaseVideoRenderer@@WNI@AGJABU_GUID@@PAPAX@Z | CAND |  |
| 0x00A3BDA0 | 13 | MISSING | ?AddRef@CBaseVideoRenderer@@WNI@AGKXZ | CAND |  |
| 0x00A3BDB0 | 13 | MISSING | ?Release@CBaseVideoRenderer@@WNI@AGKXZ | CAND |  |
| 0x00CE10A0 | 13 | MISSING | (no map name; after 00ce1090 CActiveEntityScriptBase::OnPredicateFail) |  |  |
| 0x00D9F1A0 | 13 | PARTIAL | (no map name; after 00d9f1a0 NScript::CQ_MinionCampScript::CMC_Minion::OnPredicateFail) |  | manifest_row,manifest_gap |
| 0x0052F1D0 | 12 | MISSING | ?IsDrawFromViewport@CComponent@NUISystem@@UBE_NXZ | P1 | missing109 |
| 0x0065700A | 12 | MISSING | ?DeleteData@?$CCountedPointer@VCQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@@@SIXPAX@Z | P1 |  |
| 0x00A5FB70 | 12 | MISSING | (no map name; after 00a5fac0 CInkeyBuffer::GetChar) |  | missing109 |
| 0x00C088C0 | 12 | MISSING | (no map name; after 00c088b0 CVtable_012b1b40::Invoke) |  |  |
| 0x00CA6F80 | 12 | MISSING | ?EndOfStreamTimer@@YGXIIKKK@Z | LIB | missing109 |
| 0x0041901D | 11 | MISSING | ?DeleteData@?$CCountedPointer@VCLUA@@@@SIXPAX@Z | P1 | missing109 |
| 0x0052F3B0 | 11 | MISSING | ?IsUsingRelativePosition@CComponent@NUISystem@@UBE_NXZ | P1 | missing109 |
| 0x0065D263 | 11 | MISSING | (no map name; after 0065d258 CCountedPointer<CVillageTaskPatrol>::DeleteData) |  | missing109 |
| 0x0065D290 | 11 | MISSING | (no map name; after 0065d278 _global::CIVCountedPointer_Release_0065d278) |  | missing109,manifest_gap |
| 0x0065D29B | 11 | MISSING | (no map name; after 0065d278 _global::CIVCountedPointer_Release_0065d278) |  | missing109 |
| 0x0065D2DF | 11 | MISSING | ?DeleteData@?$CCountedPointer@VCVillageTaskCarryCrate@@@@SIXPAX@Z | P2 | manifest_gap |
| 0x00736DF0 | 11 | MISSING | (no map name; after 00736ae0 CTCCombat::FrameUpdate) |  | missing109 |
| 0x0087BBD0 | 11 | MISSING | ?IsShortenOnOcclusion@CScriptedControl@NCameraModes@@UBE_NXZ | P1 |  |
| 0x0087BBE0 | 11 | MISSING | ?IsStretchAroundHero@CScriptedControl@NCameraModes@@UBE_NXZ | P1 |  |
| 0x008C2D70 | 11 | MISSING | ?DeleteData@?$CCountedPointer@VCModeJackOfBladesFlash@NCreatureMode@@@@SIXPAX@Z | P1 | manifest_gap |
| 0x008C57E0 | 11 | MISSING | ?DeleteData@?$CCountedPointer@VCModeScorpionKingTailPlunge@NCreatureMode@@@@SIXPAX@Z | P1 | manifest_gap |
| 0x008C57F0 | 11 | MISSING | ?DeleteData@?$CCountedPointer@VCModeScorpionKingVulnerable@NCreatureMode@@@@SIXPAX@Z | P1 |  |
| 0x00A3A2F0 | 11 | MISSING | ?DeleteData@?$CCountedPointer@VCWADBankStateBlock@@@@SIXPAX@Z | P1 | manifest_gap |
| 0x00AAC6C0 | 11 | MISSING | (no map name; after 00aac5e0 CSoundEmitterLH::GetActiveSampleInfo) |  |  |
| 0x00B2DE90 | 11 | MISSING | (no map name; after 00b2de20 CCountedPointer<CCompositeSurfaceCache>::DeleteData) |  | missing109 |
| 0x00BA7990 | 11 | MISSING | (no map name; after 00ba7820 CEnginePrimitiveManagerStaticMeshesBase::CreateInternalPrimitive) |  | missing109 |
| 0x00CA5210 | 11 | MISSING | ?Active@CRendererInputPin@@UAEJXZ | CAND |  |
| 0x00A3BD30 | 10 | MISSING | (no map name; after 00a3bd00 CBaseVideoRenderer::QueryInterface) |  |  |
| 0x00A3BD40 | 10 | MISSING | (no map name; after 00a3bd00 CBaseVideoRenderer::QueryInterface) |  |  |
| 0x00A3BD50 | 10 | MISSING | (no map name; after 00a3bd00 CBaseVideoRenderer::QueryInterface) |  |  |
| 0x00CA6340 | 10 | MISSING | (no map name; after 00ca62d0 CBaseFilter::QueryInterface) |  |  |
| 0x00CA6350 | 10 | MISSING | (no map name; after 00ca62d0 CBaseFilter::QueryInterface) |  |  |
| 0x00CA6360 | 10 | MISSING | (no map name; after 00ca62d0 CBaseFilter::QueryInterface) |  |  |
| 0x00CAFC80 | 10 | MISSING | (no map name; after 00cafc40 CPosPassThru::QueryInterface) |  |  |
| 0x00CAFC90 | 10 | MISSING | (no map name; after 00cafc40 CPosPassThru::QueryInterface) |  |  |
| 0x00CAFCA0 | 10 | MISSING | (no map name; after 00cafc40 CPosPassThru::QueryInterface) |  |  |
| 0x00C271B0 | 9 | MISSING | (no map name; after 00c27130 CMailboxQueue_00c27130::PostMessage) |  | missing109,manifest_gap |
| 0x00CDD040 | 9 | MISSING | (no map name; after 00cdcf80 CPersistContext::TransferVector<bool>) |  |  |
| 0x00D3B3D0 | 9 | PARTIAL | ?Init@CQ_GuildTrainingScript@NScript@@UAEXXZ | P1 | manifest_row,manifest_gap |
| 0x00404A70 | 8 | MISSING | ?Callback_free@CIME@NUISystem@@SIXPAX@Z | CAND | missing109 |
| 0x004DDAAC | 8 | MISSING | ?GetCameraPointType@CTCCameraPointFixedPoint@@UBE?AW4ECameraPointType@@XZ | CAND |  |
| 0x005455D0 | 8 | MISSING | (no map name; after 00544d20 NUISystem::CSpellContainerList::ProcessEvent) |  |  |
| 0x005455E0 | 8 | MISSING | (no map name; after 00544d20 NUISystem::CSpellContainerList::ProcessEvent) |  |  |
| 0x00558D10 | 8 | MISSING | (no map name; after 00558c70 NUISystem::CNavButton::ChangeState) |  |  |
| 0x00558D20 | 8 | MISSING | (no map name; after 00558c70 NUISystem::CNavButton::ChangeState) |  |  |
| 0x00802640 | 8 | MISSING | ?SetFromPropertiesStruct@CTCBase@@UAEXABVCGuiVarTransferStruct@@@Z | CAND |  |
| 0x00C0F450 | 8 | MISSING | (no map name; after 00c0f440 CVtable_012b2308::GetFirst_00c0f440) |  |  |
| 0x00C0F460 | 8 | MISSING | (no map name; after 00c0f440 CVtable_012b2308::GetFirst_00c0f440) |  |  |
| 0x00C0F470 | 8 | MISSING | (no map name; after 00c0f440 CVtable_012b2308::GetFirst_00c0f440) |  |  |
| 0x00C0F480 | 8 | MISSING | (no map name; after 00c0f440 CVtable_012b2308::GetFirst_00c0f440) |  |  |
| 0x00C29E60 | 8 | MISSING | (no map name; after 00c29dc0 CSoundEventGroup::GetPositionFlag) |  |  |
| 0x00C29EA0 | 8 | MISSING | (no map name; after 00c29dc0 CSoundEventGroup::GetPositionFlag) |  |  |
| 0x00C3C4D0 | 8 | MISSING | (no map name; after 00c3c4b0 CVtable_012b4f74::SetDesc) |  |  |
| 0x00CA5260 | 8 | MISSING | ?QueryInternalConnections@CBasePin@@UAGJPAPAUIPin@@PAK@Z | CAND |  |
| 0x00CAFC70 | 8 | MISSING | ?GetMediaTime@CPosPassThru@@UAEJPA_J0@Z | CAND |  |
| 0x00CAFD60 | 8 | PARTIAL | ??_GCRendererPosPassThru@@W7AEPAXI@Z | STD | manifest_row,manifest_gap |
| 0x0052F1F0 | 7 | MISSING | ?GetDefIndex@CComponent@NUISystem@@UBEJXZ | P1 | missing109 |
| 0x0052F310 | 7 | MISSING | ?GetPositionParent@CComponent@NUISystem@@UAEPAV12@XZ | P1 | missing109 |
| 0x008B00AE | 7 | MISSING | (no map name; after 008b0020 CCombatSequence_FodderMainAttack::StatGetName) |  |  |
| 0x006953E0 | 6 | PARTIAL | ?Alloc@CActionEventTriggerParticle@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z | P2 | manifest_row,manifest_gap |
| 0x006955D0 | 6 | PARTIAL | ?Alloc@CActionEventExplosion@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z | P2 | manifest_row,manifest_gap |
| 0x00695670 | 6 | PARTIAL | ?Alloc@CActionEventAddObject@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z | P2 | manifest_row,manifest_gap |
| 0x0097C730 | 6 | MISSING | ?GetType@CEventCreatureCharging@NEntityEvents@@UBE?AW4EEventType@2@XZ | P1 |  |
| 0x006A9510 | 5 | MISSING | ?ValidateThing@CThing@@UBE_NAAVCCharString@@@Z | CAND |  |
| 0x00CDD440 | 5 | MISSING | ??_9@$B7AE | STD | manifest_gap |
| 0x00A3E3A0 | 4 | MISSING | (no map name; after 00a3e380 CSoundManagerLH::IsOutputConfigurationSetToHeadphones) |  |  |
| 0x00A3E3B0 | 4 | MISSING | (no map name; after 00a3e380 CSoundManagerLH::IsOutputConfigurationSetToHeadphones) |  |  |
| 0x00AAB9D0 | 4 | MISSING | (no map name; after 00aab9c0 CSoundEmitterLH::MovePos) |  |  |
| 0x00AAB9E0 | 4 | MISSING | (no map name; after 00aab9c0 CSoundEmitterLH::MovePos) |  |  |
| 0x00AAB9F0 | 4 | MISSING | (no map name; after 00aab9c0 CSoundEmitterLH::MovePos) |  |  |
| 0x00C574A0 | 4 | MISSING | (no map name; after 00c57490 CVtable_012b8ed4::Close) |  |  |
| 0x00D04760 | 4 | MISSING | (no map name; after 00d043a0 NScript::CQ_BanditCampBossBattleScript::CheckForSecondAreaDoorHelp) |  |  |
| 0x00D0B370 | 4 | MISSING | (no map name; after 00d0a830 NScript::CQ_BanditCampBossBattleScript::CBanditKing::Main) |  |  |
| 0x00D2C130 | 4 | MISSING | (no map name; after 00d2aa40 NScript::CQ_EndGameFocalSitesScript::Main) |  |  |
| 0x00D40860 | 4 | MISSING | (no map name; after 00d3e2e0 NScript::CQ_GuildTrainingScript::CApprenticeSpeedTest::Main) |  |  |
| 0x00E5B370 | 4 | MISSING | (no map name; after 00e58d40 NScript::CV_BeggarAndChildScript::CLookoutPointBeggar::Main) |  |  |
| 0x00EA5090 | 4 | MISSING | (no map name; after 00ea4de0 CLostTraderTrader::MakeRandomComment) |  |  |
| 0x00ECCA00 | 4 | MISSING | (no map name; after 00ecbdf0 NScript::CV_SickChildScript::CTalkingTrader1::Main) |  |  |
| 0x00ED1780 | 4 | MISSING | (no map name; after 00ed14e0 NScript::CV_SingingStonesScript::CSingingStone::Init) |  |  |
| 0x00401374 | 3 | MISSING | __matherr | P1 | missing109 |
| 0x004CD1F0 | 3 | MISSING | ?DrawGetPhysicsMesh@CThing@@UBEKXZ | P1 | missing109 |
| 0x004CD200 | 3 | MISSING | ?DrawIsShowingFacingDirection@CThing@@UBE_NXZ | P1 | missing109 |
| 0x004CD210 | 3 | MISSING | ?DrawIsDisplayingInformation@CThing@@UBE_NXZ | P1 | missing109 |
| 0x004CD240 | 3 | MISSING | ?SetThingStandingOn@CThing@@UAEXPAV1@@Z | P1 | missing109 |
| 0x004CD250 | 3 | MISSING | ?GetThingStandingOn@CThing@@UBEPBV1@XZ | P1 | missing109 |
| 0x004CD260 | 3 | MISSING | ?GetThingStandingOn@CThing@@UAEPAV1@XZ | P1 | missing109 |
| 0x004CD270 | 3 | MISSING | ?GetFloorMaterial@CThing@@UBEJXZ | P1 | missing109 |
| 0x004DDAA9 | 3 | MISSING | ?HasFrameUpdate@CTCTargetingAI@@UBE_NXZ | CAND |  |
| 0x004E0AE1 | 3 | MISSING | ?GetInterfaceType@CTCGatherPointBase@@UBE?AW4ETCInterfaceType@@XZ | CAND |  |
| 0x004E0AE5 | 3 | MISSING | ?SetFromPropertiesStruct@CTCGatherPointBase@@UAEXABVCGuiVarTransferStruct@@@Z | CAND |  |
| 0x0052F320 | 3 | MISSING | ?IsClickable@CComponent@NUISystem@@UBE_NXZ | P1 | missing109 |
| 0x00691FD0 | 3 | MISSING | ?ProcessInput@CInputProcessDebugControls@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z | CAND |  |
| 0x00733200 | 3 | MISSING | ?DrawPreparePrimitivesForRendering@CTCCombat@@UAEXABVCEnginePrimitivePrepareInfo@@@Z | P1 |  |
| 0x007F4E70 | 3 | MISSING | ?DrawPreparePrimitivesForRendering@CTCStockItem@@UAEXABVCEnginePrimitivePrepareInfo@@@Z | P1 |  |
| 0x00905500 | 3 | MISSING | ?IsTargetBlocking@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z | P1 | missing109,manifest_gap |
| 0x009A5260 | 3 | MISSING | (no map name; after 009a5020 CSystemManager::ExceptionHandler) |  | missing109 |
| 0x00C35470 | 3 | MISSING | (no map name; after 00c35460 CVirtualPlayer::Update) |  |  |
| 0x00C35480 | 3 | MISSING | (no map name; after 00c35460 CVirtualPlayer::Update) |  |  |
| 0x00C35490 | 3 | MISSING | (no map name; after 00c35460 CVirtualPlayer::Update) |  |  |
| 0x00CA6300 | 3 | MISSING | (no map name; after 00ca62d0 CBaseFilter::QueryInterface) |  |  |
| 0x00CA6310 | 3 | MISSING | (no map name; after 00ca62d0 CBaseFilter::QueryInterface) |  |  |
| 0x00BFF000 | 2 | MISSING | (no map name; after 00bfeff8 DINPUT8.DLL::DirectInput8Create) |  |  |
| 0x004CD280 | 1 | MISSING | ?OnNonKillingLevelUnload@CThing@@UAEXXZ | P1 | missing109 |
| 0x004CD290 | 1 | MISSING | ?SetPositionUsingBrain@CThing@@UAEXXZ | P1 | missing109 |
| 0x004E0AE4 | 1 | MISSING | ?GetPropertiesStruct@CTCGatherPointBase@@UBEXAAVCGuiVarTransferStruct@@@Z | CAND |  |
| 0x0052F200 | 1 | MISSING | ?OnObserverRemove@CComponent@NUISystem@@UAEXXZ | P1 | missing109 |
| 0x005BC68D | 1 | MISSING | ?ProcessButtonXPressed@CTCInventoryBase@NInventory@@UAEXXZ | P1 | missing109 |
| 0x007891F7 | 1 | MISSING | ?GlobalUpdate@CTCBase@@UAEX_N@Z | CAND |  |
| 0x00C089E0 | 1 | MISSING | (no map name; after 00c08940 _global::CTCHero_OnBlockParrySuccess) |  | missing109,manifest_gap |
| 0x00CA6320 | 1 | MISSING | (no map name; after 00ca62d0 CBaseFilter::QueryInterface) |  |  |
| 0x00CA6330 | 1 | MISSING | (no map name; after 00ca62d0 CBaseFilter::QueryInterface) |  |  |
| 0x00D40870 | 1 | MISSING | (no map name; after 00d3e2e0 NScript::CQ_GuildTrainingScript::CApprenticeSpeedTest::Main) |  |  |
| 0x00D40880 | 1 | MISSING | (no map name; after 00d3e2e0 NScript::CQ_GuildTrainingScript::CApprenticeSpeedTest::Main) |  |  |
| 0x00E5B380 | 1 | MISSING | (no map name; after 00e58d40 NScript::CV_BeggarAndChildScript::CLookoutPointBeggar::Main) |  |  |
