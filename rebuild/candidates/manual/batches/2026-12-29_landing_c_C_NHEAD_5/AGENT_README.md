# C_NHEAD_5: 73 rows on the shared classes, called and named as in the PDBs (doors, camera tags, creature modes, state groups, glow renderer, containment volumes)

Account C link-first kit, 73 rows, small switches in 16 shared headers. No function of these rows changes its bytes. Drafts of the combined order (lane 1).

**On top.**

- **19 rows keep a test that does not run the object of the row:** 0x00718390 0x007183E0 0x00730A00 0x0082CF40 0x008D75D0 0x008D9350 0x008DA610 0x008E0730 0x008E8760 0x0092ACE0 0x0092AE70 0x0092AFE0 0x0092B360 0x00A75400 0x00A75790 0x00A757F0 0x00B5EC90 0x00B5F8C0 0x00B61690. Their objects differ from HEAD's in names only, and the test holds a model of the function. MODEL_TESTS.tsv lists them. Open work.
- **Eight more rows joined the list of the order.** Rows of the order call four of them by the full name, at HEAD they carry a shorter one: 0x00718390 (`__uninitialized_copy`), 0x007183E0 (`__uninitialized_fill_n`), 0x00730A00 (`CTCDoor::PlaySoundW`) and 0x009F0DE0 (`_Rb_tree::_M_create_node`). The other four call `CAIStateGroup_GoToPub::PlayAnims`: 0x0094A0E0 0x0094A190 0x0094A200 0x0094A2B0.
- **`CAIStateGroup_GoToPub`:** both `PlayAnims` (0x00948D40 0x00948EF0) are protected now, as in the PDBs, and so all six rows change together. All six use the shared class. **0x0094A200 is `SlumpDrunk`** (HEAD: the made-up name FallAsleepAtTable). All three PDB files have the name, and the function of this name in FableWin.exe (0x02BC03A0) and in ego_r.exe (0x0096DA80) hands the same three SLUMPED_DRUNK_AT_TABLE strings to PlayAnims. DESCRIPTIVE.tsv takes the old line out.
- **0x00948EF0 looks wrong and is right:** the loop runs while the frame is LATER than the end of the time (0x00948FCF `test ah,0x41`, `jne`). With a time above 0 the animation in the middle never plays. Fable.exe does that; the test shows it.
- **Two data names of the PDBs take the place of two made-up names:** `CActionTalkBase::LastParentUID` 0x013BAD08 (was SpeakerUniqueID) and `LastTargetUID` 0x013BAD10 (was ListenerUniqueID). All three PDB files have them. DESCRIPTIVE.tsv takes the old lines out.
- **`LookFov` 0x0138CBA8 is the name of the PDBs** (HEAD: g_LookAtTurnSpeed). All three PDB files have it as a static float. In FableWin.exe it holds 0.01 and is read by the same four functions as here: 0x0092A8A0 0x0092ACE0 0x0092AE70 0x0092AFE0. In 0x0092ACE0 it is a static of the file, as at HEAD and as in the PDBs: with `extern` the compiler loads it earlier and the row differs. The other three declare it `extern`, so that one definition stays.
- **0x00868100 is a thin row of 0x00867200** (the scalar deleting destructor of `CModeExplosiveForcePushed`): that file writes the class table and with it this function.
- **The kit adds one specialization with one pragma pair, in 0x00867200:** `template<> inline bool CThing::GetTC<CTCCreatureModeManager>` between `optimize("s", on)` and `optimize("", on)`, as its home 0x005CC447 has it. Without it the file writes a copy of the member template for speed (70 bytes, as at HEAD); with it the copy has the 75 bytes of the home. Tried and not enough: the specialization without the pair (70 or 71 bytes, by its wording), and the pair with the wording of the member template (59 bytes). The row's own 1,182 bytes are equal.
- **One used copy differs, as at HEAD:** 0x00D0C410 holds the scalar deleting destructor of `CScriptGameResourceObjectMovieBase` (46 bytes; its home 0x006E7BD0 has 87) with a call of the release 0x006E7AB0 that the home has expanded. The class table of the same object refers to it. Two forms do not cure it: optimize("s") at the end of the file (three more copies differ), and optimize("s") round the header of the class (44 bytes, still the call). The row's own 5,373 bytes are equal in both.
- **One unused copy differs, as at HEAD:** 0x009F1040 has one of `_Rb_global::_M_decrement` (64 bytes, home 0x004294E2).
- **Helpers of HEAD that stay:** 0x00D0C410 keeps its three small functions in an unnamed namespace (`GetForgerAllocator`, `GetPhaseOne`, `GetNecklaceCheck`). They take the address of an inline function, so that the object holds it. The kit adds nothing to them.
- **Three rows are one file now:** 0x0092A0C0 holds `IsDummyTypeLegal`, `GetDummy` and `MoveToAppropriateDummy`; 0x00929F70 and 0x0092A220 take it in. The compiler expands the first in the other two, as in Fable.exe. In three files the two copies of `IsDummyTypeLegal` met the function of 0x00929F70 under one name, which the linker does not take.
- **0x00867200 refers to `GetType` 0x008680E0 and `GetAnimFilter` 0x008680F0** of `CModeExplosiveForcePushed` now. At HEAD its object held a second `GetAnimFilter` beside the row of that function.
- **Names.** `CTCDoor::IsClosed` 0x0082CF40 stands in FableWin.pdb and Ego_d.pdb, every other new name in all three PDB files. Six names of STLport instances stand in none: 0x00718390 0x007183E0 0x007196D0 0x009F0DE0 0x009F0FA0 0x009F1040 (searched in the files themselves).
- **16 shared headers change,** declarations and a few inline functions behind switches that are off by default. No layout changes. The list is below.
- **0x00D0C410 (`CBanditForger::Main`) joined the kit:** a switch makes `OnPersist` private, as in the PDBs, so its class table asks for the name that 0x00D0EE40 has. **0x00D0C2C0 (`CBanditForger::Alloc`) is left for a later kit:** it is equal to Fable.exe with the same switch, but 0x00D0C360, 0x00D0C370 and 0x00D0EE40 write a second `Alloc` for themselves, and the linker does not take both.
- **The other pragma pairs `optimize("s", on)`:** 0x008D88A0 gets one round engine/CAnimInit.h (new: without it the constructor copy differs from its home 0x005B33F4); 0x00730C00 and 0x00730DD0 have four lines where HEAD has two.
- **One body for `CContainmentVolume::IsContaining<TTest>`:** 0x00A75790 and 0x00A757F0 instantiate the member template, whose loop stands in engine/CContainmentVolume.h now (FABLE_RETAIL_CCONTAINMENTVOLUME_ISCONTAINING_BODY). Each of the two files had it written out. 0x00A75730, the instance for a point, still writes it out; it is not in this kit.

## What was wrong

The files of these rows declared 421 classes, structs and enums for themselves, 347 of them under a name that a shared header has. 13 are left, none of them with a shared header (counted by localdefs.py, per row). Many functions had names of helper classes (`CTCDoor_Methods`, `CContainmentVolume_Methods`, `CAIStateGroupBase_Methods`), single letters (`C::Free` for `CTCUserActionPointBase::IsActionPointFree`) or names that said something else (`ReleaseGlowTextures` for `CEngineScreenEffectGlowRenderer::FinishWithDynamicTextures`, `ComputeGlowColor` for `SetValuesFromEnvironmentTheme`). Callers that use the real names found no home for these functions.

## What to read

- **Talking:** 0x00712E40 0x00716B30 0x00716DE0 0x007167E0 are functions of `CActionTalkBase`; the camera tags are a `std::vector<CSubtitledMessage::CCameraTag>` (0x00718390 0x007183E0 0x007196D0).
- **Doors:** 0x00730A00 0x00730C00 0x00730DD0 0x0082CF40 and `CThingBuilding::LockAllDoors` 0x0082DB00. The names of the two door animations stand in an unnamed namespace, as in the PDBs.
- **Creature modes:** the `FrameUpdate` rows from 0x008D6770 to 0x008E8760, and the scalar deleting destructors 0x0073EB70 0x0073FE70 0x00740140 0x00868100, which take in the file whose class table makes the compiler write them.
- **Single functions:** 0x007EA2B0 `CTCTargeted::ReturnToDefaultTargetingFlags`, 0x007FDE60 `CTCAISummon::GetNumberMySummonLimit`, 0x007FEBF0 and 0x007FEC10 of `CTCUserActionPointBase`, 0x0088E500 `CGameScriptInterface::FixMovieSequenceCamera`.
- **An explosion hits a creature:** 0x00867200 `CCombatAction_GenericResponseToExplosion::Initialise`.
- **State groups:** the apprentice (0x00929F70 0x0092A0C0 0x0092A220 0x0092A8A0 0x0092ACE0 0x0092AE70 0x0092AFE0), skill practice (0x0092B360 0x0092B3E0), the bandit at the fire (0x0093A5C0 0x0093A8C0), and 0x008FD1B0 0x00917BB0 0x00944DB0 0x00948D40 0x00948EF0 0x00950950, with the evening in the pub 0x0094A0E0 0x0094A190 0x0094A200 0x0094A2B0.
- **Containment volumes:** 0x00A75400 0x00A75460 0x00A754A0 0x00A75790 0x00A757F0. **Glow renderer:** 0x00B5EC90 0x00B5F8C0 0x00B61690 0x00B619B0. **Code sections:** 0x009F0DE0 0x009F0FA0 0x009F1040.
- **0x007196D0 is compiled with /Gr now** (the order; CATALOG_EDITS.tsv): Fable.exe passes the arguments of the two copy functions in ecx and edx.

## Shared headers

engine/NCreatureMode_CModeCarryingWeaponStand.h and engine/NSpeechGainManager.h are used without a change in 0x008D88A0 and 0x00716B30.

| header | switch | rows that set it |
|---|---|---|
| engine/CAIStateGroup_ApprenticeHero.h | FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_DUMMY | 0x0092A0C0 0x0092A8A0 0x0092B360 0x0092B3E0 |
| engine/CAIStateGroup_BanditSitRoundCampfire.h | FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_EATDRINK | 0x0093A5C0 0x0093A8C0 |
| engine/CAIStateGroup_GoToPub.h | FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_PLAYANIMS | 0x00948D40 0x00948EF0 0x0094A0E0 0x0094A190 0x0094A200 0x0094A2B0 |
| engine/CAnimFilterOfGroup.h | FABLE_RETAIL_CANIMFILTEROFGROUP_SETCURRENTGROUPNAME_DECL | 0x008D75D0 0x008D9350 |
| engine/CContainmentVolume.h | FABLE_RETAIL_CCONTAINMENTVOLUME_ISCONTAININGSPHERE | 0x00A75460 |
| engine/CContainmentVolume.h | FABLE_RETAIL_CCONTAINMENTVOLUME_ISCONTAINING_BODY | 0x00A75790 0x00A757F0 |
| engine/CDataOutputStream.h | FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITECOMPRESSED | 0x00A75400 |
| engine/CEngineScreenEffectGlowRenderer.h | FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER_FINISHWITHDYNAMICTEXTURES | 0x00B5EC90 0x00B619B0 |
| engine/CQ_BanditCampBossBattleScript.h | FABLE_RETAIL_BANDIT_FORGER_ONPERSIST_PRIVATE | 0x00D0C410 |
| engine/CSubtitledMessage.h | FABLE_RETAIL_CSUBTITLEDMESSAGE_TAG_ACCESSORS | 0x00712E40 0x00716B30 0x00716DE0 |
| engine/CTCDoor.h | FABLE_RETAIL_CTCDOOR_PLAYSOUND | 0x00730A00 0x00730C00 0x00730DD0 |
| engine/CTCDoor.h | FABLE_RETAIL_CTCDOOR_SCRIPTTRIGGEROPEN | 0x0082DB00 |
| engine/CTCSwitchableNavigation.h | FABLE_RETAIL_CTCSWITCHABLENAVIGATION_WOULDBLOCKPOS | 0x0082DB00 |
| engine/CTCTargeted.h | FABLE_RETAIL_CTCTARGETED_RETURNTODEFAULTTARGETINGFLAGS | 0x007EA2B0 |
| engine/NCreatureMode_CModeBriarRoseConcentrate.h | FABLE_RETAIL_CMODEBRIARROSECONCENTRATE_FINDHITEVENT | 0x008E8760 |
| engine/NCreatureMode_CModeExplosiveForcePushed.h | FABLE_RETAIL_CMODEEXPLOSIVEFORCEPUSHED_GETTYPE_UNSIGNED_LONG | 0x00867200 0x008D6770 |
| engine/NCreatureMode_CModeScorpionKingTailPlunge.h | FABLE_RETAIL_CMODESCORPIONKINGTAILPLUNGE_RECOVER | 0x008E0D20 |
| engine/NTCScriptedControl_CActionTalkBase.h | FABLE_RETAIL_CACTIONTALKBASE_SPEECH_CAMERA | 0x00712E40 0x00716B30 0x00716DE0 |

0x008D9350 also sets FABLE_RETAIL_CTCTALK_GETATTITUDE_DECL. This switch of engine/CTCTalk.h is landed (C_NTEXT_9); the kit does not change that header.

engine/NCreatureMode_CModeScorpionKingTailPlunge.h has the declaration of Spike() behind FABLE_RETAIL_CMODESCORPIONKINGTAILPLUNGE_SPIKE since C_NCURE_17. The kit adds only Recover() behind a switch of its own; 0x008E0D20 sets both.

## Tests

- 54 rows have a test that runs the code of the row: 51 link the object of the row, 3 take in its source, because a name of an unnamed namespace depends on the file (0x00730C00 0x00730DD0 0x00D0C410). 19 keep a test with a model (named on top).
- **Control.** 2,564 objects with one error each in the function of the row: the tests failed on 2,239.
- In the four new tests (0x0094A0E0 0x0094A190 0x0094A200 0x0094A2B0) each store to memory without a relocation was also removed once: 12 changed objects, 12 fail. 0x0094A190 has no such store.
- The 325 changed objects that pass are listed in controls.tsv, sorted by the kind of the instruction. They are not proven one by one.
- In the 3 tests that take in the source, 190 of 197 changed sources fail.
- 0x008D6770 is one jump. No changed object can be made of it.

## Proof

- **Bytes.** All 73 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 11 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Against Fable.exe alone.** The object of every row was compared with Fable.exe itself, not with an older object of ours. Last line of exe.py: `EXE C_NHEAD_5 rows 73 equal to Fable.exe 73 other bytes 0 other target 0`. Nine of the rows use a data name that no landed row has yet; exe.py got their addresses in a list (NAMES.tsv: the names above, `GlobalUseCameraTags` 0x01380C30 and the two door animations 0x013BAD34 and 0x013BAD38).
- **Copies that the rows use.** No used copy differs from its home that is not the same at HEAD (usedcopies.py, homes.py); the one of 0x00D0C410 is named on top.
- **Copies outside the kit (step 6b).** 0 clashes. 42 names are new in the kit. The check compared six copies of them in other objects, all in rows of this kit: identical. Outside the kit three landed files write one of the names each: 0x00742430, 0x0073FDB0 and 0x007427B0, the files that the thin rows 0x0073EB70, 0x0073FE70 and 0x00740140 take in. Two pairs are as at HEAD: 0x00B61690 holds pick-any copies of the constructor 0x009D8AD0 and the destructor 0x009D8B40 of `CScopedShadersEnable`, whose own rows are strong.
- **Selection change (step 7d).** 4 homes, 0x0073EB70, 0x0073FE70, 0x00740140, 0x00868100, go from strong to pick-any. 4 of them are deleting destructors (0x0073EB70 0x0073FE70 0x00740140 0x00868100), which VC7.1 always makes pick-any. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 73 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 1228 references read, 0 to a wrong address or value.
- **Things (ROWDATA).** 73 rows read, 214 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 73 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 46 addresses that got a name: 39 end as agree_pdb, 5 end as agree_descriptive, 2 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**LEFT.tsv.** No line: the build proved all 73 rows that have a HEAD object.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C d11b1e0d51; stage sha 911753b9abd49013cfdb212fe29ad1aee5562001.

## Landing

- Queue subject: land: doors, camera tags, creature modes and state groups stand on the shared classes under their real names
- Body: 73 rows. The rows use the shared classes instead of classes written for one row, and have the names of the PDBs. 16 shared headers get declarations behind switches. 54 rows have a test that runs the code of the row.

## Local classes that stay

| row | class | why it stays |
|---|---|---|
| 0x008D75D0 0x008D9350 0x008D9410 0x008E07F0 0x008E0990 0x008E10E0 0x008E1670 | the mode class of the row | no shared header has it |
| 0x0092B360 0x0092B3E0 | CAIStateGroup_SkillPractice | no shared header has it |
| 0x00A75460 0x00A75790 | CIsContainingSphere | search class, no shared header has it |
| 0x00A754A0 0x00A757F0 | CIsContainingPartOfSphere | search class, no shared header has it |
