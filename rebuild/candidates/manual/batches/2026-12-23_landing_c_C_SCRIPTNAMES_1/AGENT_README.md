# C_SCRIPTNAMES_1: 42 functions of script entities get their retail names and the shared class headers; 50 rows

Account C kit (builder CB3), from account A's research (`name_risk/research/RS1`, group G00_NAMES). 42 rows; 21 shared headers get opt-ins that are off by default (one of them is new). No own function changes its bytes. Five constructor rows of the same classes join, so that every copy of a new name equals the function that has it.
Built with `respell_batch.py prep / build` (`--hand`, `--headers`). Built at a419f388e4, on one local throwaway commit that held only the new header `engine/CQ_HeroSoulsMotherScript.h` (the builder takes no new header; the commit was never pushed and is dropped; pre-check, tests and gate run on plain FullDecomp, `FILES.tsv` adds the header). It is gated at 1f82b32741.

The 50 rows are: 42 renamed functions, 5 constructor rows of the same classes (0x00D73220 0x00E54310 0x00E5F240 0x00E5F640 0x00E5F880), and 3 rows that are only checked, because they include a changed header (0x00DFCA90 0x00DFE0F0 0x00E54E90; their sources do not change).

## 1. What changes, and why

**Problem.** These rows were landed under made-up names, as functions of a small local class (`CClass_00cfcb20::DecrementThrough_00cfcb20`) or under the name of an unrelated class with the same bytes (`CThingSwitch`, `CEngineSubPrimitiveText`, `CLandscapeBackgroundPatch`). In Fable.exe each of them is a slot of the class table of a script entity, and both PDBs have its name. The rows whose class tables name the real functions (RS1 groups G05, 100 rows) wait for these homes.

| Row | Old name | Retail name | What it is |
|---|---|---|---|
| 0x00CDFF50 | `?OnPredicateFail@CEndGameBarrier@@QAEXXZ` | `?OnPredicateFail@CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ` | NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::OnPredicateFail |
| 0x00CE0EC0 | `?CThingSwitch_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@UAEPAXI@Z` | NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::`scalar deleting destructor' |
| 0x00CFCB20 | `?DecrementThrough_00cfcb20@CClass_00cfcb20@@QAEXXZ` | `?OnPredicateFail@CNecropolisEnemy@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ` | NScript::CQ_AwakeningTheOracleScript::CNecropolisEnemy::OnPredicateFail |
| 0x00D2D900 | `?CThingSwitch_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCPermanentBarrier@CQ_EndGameFocalSitesScript@NScript@@UAEPAXI@Z` | NScript::CQ_EndGameFocalSitesScript::CPermanentBarrier::`scalar deleting destructor' |
| 0x00D732A0 | `?CHTG_Executioner_OnPredicateFail@@YIXPAUCHTG_Executioner@@@Z` | `?OnPredicateFail@CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@EAEXXZ` | NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::OnPredicateFail |
| 0x00D732C0 | `?CEngineSubPrimitiveText_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@UAEPAXI@Z` | NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::`scalar deleting destructor' |
| 0x00D83F20 | `?OnPredicateFail@CHS_Screamer@@QAEXXZ` | `?OnPredicateFail@CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@EAEXXZ` | NScript::CQ_HeroSoulsMotherScript::CHS_Screamer::OnPredicateFail |
| 0x00D8F5B0 | `?ClearFlag_00d8f5b0@CClass_00d8f5b0@@UAEXXZ` | `?OnPredicateFail@CHobbeRoaming@CQ_HobbeCaveScript@NScript@@EAEXXZ` | NScript::CQ_HobbeCaveScript::CHobbeRoaming::OnPredicateFail |
| 0x00D8F6A0 | `?ClearFlag_00d8f6a0@CClass_00d8f6a0@@UAEXXZ` | `?OnPredicateFail@CHobbeLarder@CQ_HobbeCaveScript@NScript@@EAEXXZ` | NScript::CQ_HobbeCaveScript::CHobbeLarder::OnPredicateFail |
| 0x00D9EE20 | `?Main@CMC_SpawnPoint@NScript@@QAEXXZ` | `?Main@CMC_SpawnPoint@CQ_MinionCampScript@NScript@@EAEXXZ` | NScript::CQ_MinionCampScript::CMC_SpawnPoint::Main |
| 0x00D9F1A0 | `?Run@T@@QAEXXZ` | `?OnPredicateFail@CMC_Minion@CQ_MinionCampScript@NScript@@EAEXXZ` | NScript::CQ_MinionCampScript::CMC_Minion::OnPredicateFail |
| 0x00DA5C30 | `?Query__00da5c30@CNamedQuery_00da5c30@@QAEXXZ` | `?OnPredicateFail@CMinionFieldGenerator@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ` | NScript::CQ_MinionClifftopChaseScript::CMinionFieldGenerator::OnPredicateFail |
| 0x00DB7DB0 | `?OnPredicateFail@CNOVI_Barrel@@QAEXXZ` | `?OnPredicateFail@CNOVI_Barrel@CQ_NewOakValeIntroScript@NScript@@EAEXXZ` | NScript::CQ_NewOakValeIntroScript::CNOVI_Barrel::OnPredicateFail |
| 0x00DBFF80 | `?OnPredicateFail@COakValeBanditRaidBandit@@UAEXXZ` | `?OnPredicateFail@COakValeBanditRaidBandit@CQ_OakValeBanditRaidScript@NScript@@EAEXXZ` | NScript::CQ_OakValeBanditRaidScript::COakValeBanditRaidBandit::OnPredicateFail |
| 0x00DD6A00 | `?Query__00dd6a00@CNamedQuery_00dd6a00@@QAEXXZ` | `?OnPredicateFail@CMotherTorture@CQ_PrisonEscapeRescueMotherScript@NScript@@EAEXXZ` | NScript::CQ_PrisonEscapeRescueMotherScript::CMotherTorture::OnPredicateFail |
| 0x00DFB100 | `?OnPredicateFail@CTraderToRescue@@QAEXXZ` | `?OnPredicateFail@CTraderToRescue@CQ_TraderConflictGoodScript@NScript@@EAEXXZ` | NScript::CQ_TraderConflictGoodScript::CTraderToRescue::OnPredicateFail |
| 0x00E03B00 | `?OnPredicateFail@CDarkwoodRockTroll@@QAEXXZ` | `?OnPredicateFail@CDarkwoodRockTroll@CQ_TraderEscortScript@NScript@@EAEXXZ` | NScript::CQ_TraderEscortScript::CDarkwoodRockTroll::OnPredicateFail |
| 0x00E0DE90 | `?OnPredicateFail@CUndeadRisingZombieAttacker@@QAEXXZ` | `?OnPredicateFail@CUndeadRisingZombieAttacker@CQ_UndeadRisingScript@NScript@@EAEXXZ` | NScript::CQ_UndeadRisingScript::CUndeadRisingZombieAttacker::OnPredicateFail |
| 0x00E11D80 | `?CHornetDrone_Init@@YIXPAUCHornetDrone@@@Z` | `?Init@CHornetDrone@CQ_WaspBossScript@NScript@@EAEXXZ` | NScript::CQ_WaspBossScript::CHornetDrone::Init |
| 0x00E33660 | `?OnPredicateFail@CAC_Owner@@QAEXXZ` | `?OnPredicateFail@CAC_Owner@CV_ArcheryCompetitionScript@NScript@@EAEXXZ` | NScript::CV_ArcheryCompetitionScript::CAC_Owner::OnPredicateFail |
| 0x00E37660 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` | `??_GCV_ArcheryCompetitionScript@NScript@@UAEPAXI@Z` | NScript::CV_ArcheryCompetitionScript::`scalar deleting destructor' |
| 0x00E4A000 | `?Query__00e4a000@CNamedQuery_00e4a000@@QAEXXZ` | `?OnPredicateFail@CReluctantTrader@CV_BanditTollScript@NScript@@EAEXXZ` | NScript::CV_BanditTollScript::CReluctantTrader::OnPredicateFail |
| 0x00E4A250 | `?SetFlag_00e4a250@CClass_00e4a250@@UAEXXZ` | `?OnPredicateFail@CSafeTrader@CV_BanditTollScript@NScript@@EAEXXZ` | NScript::CV_BanditTollScript::CSafeTrader::OnPredicateFail |
| 0x00E4A990 | `?Query__00e4a990@CNamedQuery_00e4a990@@QAEXXZ` | `?OnPredicateFail@CBanditLeader@CV_BanditTollScript@NScript@@EAEXXZ` | NScript::CV_BanditTollScript::CBanditLeader::OnPredicateFail |
| 0x00E54990 | `?Init@CV_BookCollectingScript@NScript@@QAEXXZ` | `?Init@CV_BookCollectingScript@NScript@@UAEXXZ` | NScript::CV_BookCollectingScript::Init |
| 0x00E57A80 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` | `??_GCV_BookCollectingScript@NScript@@UAEPAXI@Z` | NScript::CV_BookCollectingScript::`scalar deleting destructor' |
| 0x00E5FCB0 | `?CEngineSubPrimitiveText_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCHenchmanComment@CV_BodyGuardScript@NScript@@UAEPAXI@Z` | NScript::CV_BodyGuardScript::CHenchmanComment::`scalar deleting destructor' |
| 0x00E5FCE0 | `?CEngineSubPrimitiveText_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCHenchmanRegionEntranceComment@CV_BodyGuardScript@NScript@@UAEPAXI@Z` | NScript::CV_BodyGuardScript::CHenchmanRegionEntranceComment::`scalar deleting destructor' |
| 0x00E5FD10 | `?CEngineSubPrimitiveText_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCHenchmanRegionExitComment@CV_BodyGuardScript@NScript@@UAEPAXI@Z` | NScript::CV_BodyGuardScript::CHenchmanRegionExitComment::`scalar deleting destructor' |
| 0x00E7BB00 | `?DecrementThrough_00e7bb00@CClass_00e7bb00@@QAEXXZ` | `?OnPredicateFail@CFishermanWasp@CV_FishermanScript@NScript@@EAEXXZ` | NScript::CV_FishermanScript::CFishermanWasp::OnPredicateFail |
| 0x00E82940 | `?Run@T@@QAEXXZ` | `?OnPredicateFail@CFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@EAEXXZ` | NScript::CV_FisticuffsClubScript::CFisticuffsClubRing::OnPredicateFail |
| 0x00E83840 | `?OnPredicateFail@CFisticuffsMember@@QAEXXZ` | `?OnPredicateFail@CRingFighter@CV_FisticuffsClubScript@NScript@@EAEXXZ` | NScript::CV_FisticuffsClubScript::CRingFighter::OnPredicateFail |
| 0x00E83990 | `?OnPredicateFail_00e83990@CFisticuffsMember@@QAEXXZ` | `?OnPredicateFail@CFisticuffsMember@CV_FisticuffsClubScript@NScript@@EAEXXZ` | NScript::CV_FisticuffsClubScript::CFisticuffsMember::OnPredicateFail |
| 0x00E839D0 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` | `??_GCFisticuffsMember@CV_FisticuffsClubScript@NScript@@UAEPAXI@Z` | NScript::CV_FisticuffsClubScript::CFisticuffsMember::`scalar deleting destructor' |
| 0x00E93020 | `?OnPredicateFail@CM_HiddenBooty@@QAEXXZ` | `?OnPredicateFail@CM_HiddenBooty@CV_HiddenBootyScript@NScript@@EAEXXZ` | NScript::CV_HiddenBootyScript::CM_HiddenBooty::OnPredicateFail |
| 0x00EA0AB0 | `?Query__00ea0ab0@CNamedQuery_00ea0ab0@@QAEXXZ` | `?OnPredicateFail@CKGG_SurpriseBalverine@CV_KnotholeGladeGatesScript@NScript@@EAEXXZ` | NScript::CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine::OnPredicateFail |
| 0x00EA7B40 | `?Main@CHistoryBookcase@@QAEXXZ` | `?Main@CHistoryBookcase@CV_MazeResearchScript@NScript@@EAEXXZ` | NScript::CV_MazeResearchScript::CHistoryBookcase::Main |
| 0x00EB3D10 | `?OnPredicateFail@CMurderTwistAssassin@@UAEXXZ` | `?OnPredicateFail@CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@EAEXXZ` | NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin::OnPredicateFail |
| 0x00EB7990 | `?Query__00eb7990@CNamedQuery_00eb7990@@QAEXXZ` | `?OnPredicateFail@CLadyGrey@CV_MayorsInvitationScript@NScript@@EAEXXZ` | NScript::CV_MayorsInvitationScript::CLadyGrey::OnPredicateFail |
| 0x00EBFC10 | `?OnPredicateFail@CSecretWhisperingMan@@QAEXXZ` | `?OnPredicateFail@CSecretWhisperingMan@CV_ParanoidWhispersScript@NScript@@EAEXXZ` | NScript::CV_ParanoidWhispersScript::CSecretWhisperingMan::OnPredicateFail |
| 0x00EC80C0 | `?Init@CWitch@@QAEXXZ` | `?Init@CWitch@CV_SickChildScript@NScript@@EAEXXZ` | NScript::CV_SickChildScript::CWitch::Init |
| 0x00EE1BE0 | `?CThingSwitch_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTH_SnowTroll@CV_TravellingHeroesScript@NScript@@UAEPAXI@Z` | NScript::CV_TravellingHeroesScript::CTH_SnowTroll::`scalar deleting destructor' |

**Edit.** Each row now includes the shared header of its script and defines the member function there; the local class is gone. The statements are the old ones with the PDB's member names. The deleting destructors come from the compiler: the row makes one object through a constructor that exists only for this, so that the unit emits the class table and with it the destructor (the form of the landed 0x00CEF9A0); the text says that this constructor is not retail's.

**Headers** (all add-only, off by default):

| Header (`rebuild/include/engine/`) | Opt-in | Used by |
|---|---|---|
| `CPersonalScript_GlobalThingsScript.h` | `FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_EMIT_VFTABLE` | 0x00CE0EC0 |
| `CPersonalScript_GlobalThingsScript.h` | `FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_VIRTUALS` | 0x00CDFF50 0x00CE0EC0 |
| `CQ_AwakeningTheOracleScript.h` | `FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISENEMY` | 0x00CFCB20 |
| `CQ_EndGameFocalSitesScript.h` | `FABLE_RETAIL_CQ_ENDGAMEFOCALSITESSCRIPT_CPERMANENTBARRIER_EMIT_VFTABLE` | 0x00D2D900 |
| `CQ_HangingTreeGoodScript.h` | `FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_EMIT_VFTABLE` | 0x00D732C0 |
| `CQ_HobbeCaveScript.h` | `FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBELARDER` | 0x00D8F6A0 |
| `CQ_MinionCampScript.h` | `FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION` | 0x00D9F1A0 |
| `CQ_MinionCampScript.h` | `FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_SPAWNPOINT` | 0x00D9EE20 |
| `CQ_MinionCampScript.h` | `FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_MINIONSPAWN` | 0x00D9F1A0 0x00D9EE20 |
| `CQ_MinionClifftopChaseScript.h` | `FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_CMINIONFIELDGENERATOR` | 0x00DA5C30 |
| `CQ_TraderConflictGoodScript.h` | `FABLE_RETAIL_CQ_TRADERCONFLICTGOODSCRIPT_CTRADERTORESCUE_VIRTUALS` | 0x00DFB100 |
| `CQ_UndeadRisingScript.h` | `FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CUNDEADRISINGZOMBIEATTACKER` | 0x00E0DE90 |
| `CV_ArcheryCompetitionScript.h` | `FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_EMIT_VFTABLE` | 0x00E37660 |
| `CV_BanditTollScript.h` | `FABLE_RETAIL_CV_BANDITTOLLSCRIPT_CBANDITLEADER_VIRTUALS` | 0x00E4A990 |
| `CV_BanditTollScript.h` | `FABLE_RETAIL_CV_BANDITTOLLSCRIPT_CRELUCTANTTRADER_VIRTUALS` | 0x00E4A000 |
| `CV_BanditTollScript.h` | `FABLE_RETAIL_CV_BANDITTOLLSCRIPT_CSAFETRADER_VIRTUALS` | 0x00E4A250 |
| `CV_BodyGuardScript.h` | `FABLE_RETAIL_CV_BODYGUARDSCRIPT_HENCHMAN_EMIT_VFTABLE` | 0x00E5FCB0 0x00E5FCE0 0x00E5FD10 |
| `CV_BookCollectingScript.h` | `FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_CTOR` | 0x00E54310 |
| `CV_BookCollectingScript.h` | `FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_EMIT_VFTABLE` | 0x00E57A80 |
| `CV_BookCollectingScript.h` | `FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_VIRTUALS` | 0x00E57A80 0x00E54990 0x00E54310 |
| `CV_FishermanScript.h` | `FABLE_RETAIL_CV_FISHERMANSCRIPT_CFISHERMANWASP` | 0x00E7BB00 |
| `CV_FisticuffsClubScript.h` | `FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSCLUBRING` | 0x00E82940 |
| `CV_FisticuffsClubScript.h` | `FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSMEMBER_EMIT_VFTABLE` | 0x00E839D0 |
| `CV_FisticuffsClubScript.h` | `FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CRINGFIGHTER` | 0x00E83840 |
| `CV_HiddenBootyScript.h` | `FABLE_RETAIL_CV_HIDDENBOOTYSCRIPT_CM_HIDDENBOOTY_VIRTUALS` | 0x00E93020 |
| `CV_KnotholeGladeGatesScript.h` | `FABLE_RETAIL_CV_KNOTHOLEGLADEGATESSCRIPT_CKGG_SURPRISEBALVERINE` | 0x00EA0AB0 |
| `CV_MazeResearchScript.h` | `FABLE_RETAIL_CV_MAZERESEARCHSCRIPT_CHISTORYBOOKCASE` | 0x00EA7B40 |
| `CV_TravellingHeroesScript.h` | `FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_CTH_SNOWTROLL_EMIT_VFTABLE` | 0x00EE1BE0 |
| `CV_TravellingHeroesScript.h` | `FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_CTH_SNOWTROLL_VIRTUALS` | 0x00EE1BE0 |
| `NScript_CQ_WaspBossScript.h` | `FABLE_RETAIL_CQ_WASPBOSSSCRIPT_HORNETDRONE` | 0x00E11D80 |
| `CQ_HeroSoulsMotherScript.h` | new file; members of the PDB at retail's offsets, sizes checked (0x6c, entity 0x2c) | 0x00D83F20 |

Each opt-in is one of three kinds: the PDB's nested class with its real members and virtual functions in table order and a size check; virtual functions that the header's class did not declare yet; or the constructor for the class table. In `CV_BookCollectingScript.h` the opt-in also gives the two `vector<bool>` members the size they have in retail (12 bytes; the header holds the 20 bytes of the PDB build), so the class is 0xB8 bytes, as the landed 0x00E57A50 allocates it.

**Five constructor rows** (0x00D73220 0x00E54310 0x00E5F240 0x00E5F640 0x00E5F880; version 2 of the kit). They construct the entities and the script whose deleting destructors get their names here, and each holds a copy of that deleting destructor, in slot 0 of the class table it stores. Their local class had a vector without a destructor, so the copy did not destroy the vector (30 bytes for 40, in 0x00E54310 48 for 30) and differed from the function that now has the name.

- 0x00D73220 0x00E5F240 0x00E5F640 0x00E5F880: the local `std::vector` declares its destructor, which Fable.exe has out of line for `CScriptThing` at 0x008AC970. One line per row; the rest of the local template stays.
- 0x00E54310: the local class goes; the row uses the shared `engine/CV_BookCollectingScript.h` with its virtual functions, members and vectors, and defines the constructor there (opt-in `FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_CTOR`, a declaration).
- After the edit each of the five copies has the bytes and the calls of its home (compared with Fable.exe at 0x00D732C0 0x00E57A80 0x00E5FCB0 0x00E5FCE0 0x00E5FD10), and the constructors keep their bytes.
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - The trailing comment of a replaced line stays as a comment line of its own (43 rows).
  - `// Leaf:` comments: all 42 rows name the retail symbol now; 16 rows had no such line.
  - An enum is declared in place of `typedef long` for it, because the slot names carry the enum (1 row: 0x00CDFF50).
  - Empty lines came where a line was replaced (21 rows).

**COMDAT selection.** Ten rows change from "one definition only" to "pick any": the compiler emits a deleting destructor itself and always marks it so. They are the ten `??_G` rows of the table: 0x00CE0EC0 0x00D2D900 0x00D732C0 0x00E37660 0x00E57A80 0x00E5FCB0 0x00E5FCE0 0x00E5FD10 0x00E839D0 0x00EE1BE0. The gate's own report (`home_change.py --report`) finds no other change of this kind.

0x00E37660 takes its text from `CV_ArcheryCompetitionScript.h`: its opt-in `FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_EMIT_VFTABLE` also declares the virtual `RegisterMain`, which the class table of the PDBs has and the header lacked.

## 2. Evidence

- Names: slot of the class table in Fable.exe and the function's name in both PDBs (Ego_r and FableWin), row by row in RS1 `EDITS.tsv`, group G00_NAMES.
- The builder compared each function with the landed one: bytes equal (`LEAFEQ.tsv`).
- Headers: every landed row that includes one of them was preprocessed before and after (gate step 4b). Three rows outside the list, 0x00DFCA90 0x00DFE0F0 (`CQ_TraderConflictGoodScript.h`) and 0x00E54E90 (`CV_BookCollectingScript.h`), include a changed header and are checked with the kit: their sources do not change, and every function, class table and relocation of their objects is the same before and after.
- Class tables, read from Fable.exe by gate step 6: 43 OK, 7 BETTER.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_SCRIPTNAMES_1 50 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, G00_NAMES: 42 of 112 names closed.

## 4. Not checked, and left out

- 0x00D907B0 and 0x00D90B30 (James and the nymph in the Hobbe cave) are not in the kit. Their natural text does not give the bytes with any flag tried (`LEFT.tsv` lists the range and the nearest result: the first exit stays a call where Fable.exe expands it). Two `inline_depth` regions do give them, but then the row's copy of `??_GCIsThingAlive` is one byte longer than 0x00CDF160, and today it is equal. They come later.
- 0x00E1BC70 and 0x00EF3F00 (`Main` of the screamer point and of the leader) are not in the kit. Their natural text gives the bytes only with `/d2inlT62` (61 to 63). With that flag the compiler no longer expands `~CScriptThing` in the row's own copy of `??_GCScriptThing`: 30 bytes with a call against the 87 bytes of the home 0x004AB170. The copy would be new, so the builder refuses it. From 64 on the copy is equal to the home, but the function itself is not (741 bytes for 751, 544 for 547).
- 0x00D8F6D0, 0x00E02950, 0x00E0D6A0 wait for names of other rows.
- Most of the behaviour tests hold a model of their own of the function; they were not changed. Two tests called the row's function by its old name and get the new one with the PDB's nested class: the tests of 0x00D732A0 and 0x00DFB100.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 50 rows, 5 such copies, each equal to Fable.exe at its address. They need no line in `NOHOME_BOOK.tsv`, because the row at that address gets the name in this kit: `??_GCHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@UAEPAXI@Z` at 0x00D732C0 (rows 0x00D73220); `??_GCV_BookCollectingScript@NScript@@UAEPAXI@Z` at 0x00E57A80 (rows 0x00E54310); `??_GCHenchmanComment@CV_BodyGuardScript@NScript@@UAEPAXI@Z` at 0x00E5FCB0 (rows 0x00E5F240); `??_GCHenchmanRegionEntranceComment@CV_BodyGuardScript@NScript@@UAEPAXI@Z` at 0x00E5FCE0 (rows 0x00E5F640); `??_GCHenchmanRegionExitComment@CV_BodyGuardScript@NScript@@UAEPAXI@Z` at 0x00E5FD10 (rows 0x00E5F880). Nothing else.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 14 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run.

| Copy | Landed function | Rows |
|---|---|---|
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 2: 0x00D9EE20 0x00DFE0F0 |
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 1: 0x00DFE0F0 |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 1: 0x00DFE0F0 |
| `??1CSpawnedFuncBase@@UAE@XZ` | 0x00CDD4C0 | 1: 0x00E0DE90 |
| `?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z` | 0x0043336A | 1: 0x00E54990 |
| `?erase@?$vector@_NV?$allocator@_N@std@@@std@@QAEPA_NPA_N0@Z` | 0x004676BB | 1: 0x00E54990 |
| `?resize@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXI@Z` | 0x0049B760 | 1: 0x00E54990 |
| `?resize@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXIABVCCharString@@@Z` | 0x0043332C | 1: 0x00E54990 |
| `?resize@?$vector@_NV?$allocator@_N@std@@@std@@QAEXIAB_N@Z` | 0x00467686 | 1: 0x00E54990 |
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 1: 0x00E54E90 |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 1: 0x00E54E90 |
| `??BCDefString@@QBE?AVCCharString@@XZ` | 0x00415DD0 | 1: 0x00EB3D10 |
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | 1: 0x00EC80C0 |

## Outside copies

None is left. Gate step 6b finds eight landed objects that hold a copy of a new name, five of them in the kit, and all eight are identical to the function that has the name. Version 1 of the kit had listed five that were not: `??_GCHTG_Executioner` in 0x00D73220, `??_GCV_BookCollectingScript` in 0x00E54310, `??_GCHenchmanComment` in 0x00E5F240, `??_GCHenchmanRegionEntranceComment` in 0x00E5F640 and `??_GCHenchmanRegionExitComment` in 0x00E5F880. Each stood in slot 0 of the class table its row stores, and before its home in the link. These five rows are now in the kit (see "Five constructor rows" in section 1).

## Landing
- Queue subject: `land: 42 script entity functions get their retail names and the shared class headers, 50 rows (C_SCRIPTNAMES_1)`
- Body: `Name-risk work, account C with the research of account A (RS1 G00_NAMES). OnPredicateFail, Init, Main and deleting destructors of script entities stood under made-up names over local classes. They are now members of the shared script headers, named as in both PDBs. 21 headers get opt-ins, off by default, one header is new. Five constructor rows of the same classes get the destructor of a member, so every copy of a new name is equal to its function. Bytes unchanged.`
