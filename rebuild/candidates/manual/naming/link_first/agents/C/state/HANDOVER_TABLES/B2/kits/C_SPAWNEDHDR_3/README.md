# C_SPAWNEDHDR_3: 101 script rows call the destructor of the thread's predicate pointer, as Fable.exe does

Account C kit, made on C's second machine. The third kit after C_SPAWNEDHDR_1 (landed in fee70ac390), with the same line. 101 rows, one line more in each, 0 test changed. No shared header, no name and no compiler flag changes. No home changes its selection (strong or pick-any). No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 0c7aad990f, gated at 1914142b2f.

**On top: what needs reading**

- **Made anew from HEAD's text.** Older drafts of the kits C_SPAWNEDHDR_2, _3 and _4 exist; nothing of them is used. Each row is HEAD's text plus one line.
- **Comment besides the one line:** the build wrote the full `// Leaf:` name of the function into 3 rows: 0x00EA1090 (new), 0x00EA1630 (new), 0x00EB94A0 (new). The names are the ones the rows are landed under.
- **The line is scaffolding, not retail (declared only):** `#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY`. The switch is in engine/CSpawnedFuncBase.h since C_SPAWNEDHDR_1.
- **One exception, the same in 101 of 101 objects:** the copy of `??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ` goes, and the object calls the landed row 0x00CDD4F0 instead (section 2).
- **99 of 101 rows have every class table right now; 2 keep one wrong table**, as at HEAD (section 3).
- **The kit corrects copies and tables; it cures no fault in behaviour.** The copy before released the predicate in the same way, written out in place.

## 1. What changes, and why

**Problem.** Each of these objects holds a copy of `??1CSpawnedFuncBase@@UAE@XZ` (home 0x00CDD4C0), and the deleting destructor of the row's thread class calls it. That deleting destructor stands in slot 0 of a class table. Fable.exe's function has 35 bytes and calls the destructor of its predicate pointer at 0x00CDD4F0. The copies had 76 bytes with that destructor expanded.

**Cure.** With the switch the header declares the pointer's destructor without a body, so the compiler calls it. The copy of `~CSpawnedFuncBase` equals 0x00CDD4C0 in all 101 objects.

## 2. Evidence

- **HEAD's object against the new one, every row** (all sections except debug data; logs/control/SPAWNED_COPIES.tsv, made by logs/hdrcmp.py of C_SPAWNEDHDR_1): only `~CSpawnedFuncBase` changes, only the copy of the pointer's destructor goes, nothing comes.
- **The function that is called now is landed under exactly this name.** 0x00CDD4F0 has the name in self_symbols.tsv and in reloc_bindings.tsv. Its source is `rebuild/src/compiled/00/cd/DestvalstdallocatorCCountedPointerQuadricOptimiserInternalsCOptimisedPrimitiveCC_COptimisedPrimitive_00cdd4f0.cpp`. The file name is old; the text defines `template CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer();`.
- **Fable.exe calls the home.** 102 deleting destructors in the 101 rows refer to `~CSpawnedFuncBase`; each call in Fable.exe goes to 0x00CDD4C0. Table below.
- **Before the build, on 4b37a93047:** own functions equal in 101 of 101 rows; calls and data targets of 439 functions compared with their homes, 0 new wrong names, 1 as at HEAD (the constructor of the cast map, 0x00CDBF70, in 0x00EA8130); 1,018 symbols that stand in both objects keep their selection; strong-definition check 0 clashes; 0 new class models in the rows.
- **On the built objects:** the comparison above, 101 of 101 rows. Access letters of every name in the objects against the PDBs (access_def.py): objects 101 of 101 missing none | names with another letter 0.
- **Tests.** 101 rows keep their landed test. No test changes.

| Row | Own function | Function that refers to 0x00CDD4C0 | It stands at | Call to 0x00CDD4C0 at |
|---|---|---|---|---|
| 0x00E39AA0 | equal | `??_G?$CSpawnedFunc@VCV_BordelloScript@NScript@@@@UAEPAXI@Z` | 0x00E3B8A0 | 0x00E3B8A3 |
| 0x00E39B40 | equal | `??_G?$CSpawnedFunc@VCV_BordelloScript@NScript@@@@UAEPAXI@Z` | 0x00E3B8A0 | 0x00E3B8A3 |
| 0x00E3B8A0 | equal | `??_G?$CSpawnedFunc@VCV_BordelloScript@NScript@@@@UAEPAXI@Z` | 0x00E3B8A0 | 0x00E3B8A3 |
| 0x00E46C40 | equal | `??_G?$CSpawnedFunc@VCV_BanditCampPathScript@NScript@@@@UAEPAXI@Z` | 0x00E46CE0 | 0x00E46CE3 |
| 0x00E46CE0 | equal | `??_G?$CSpawnedFunc@VCV_BanditCampPathScript@NScript@@@@UAEPAXI@Z` | 0x00E46CE0 | 0x00E46CE3 |
| 0x00E47910 | equal | `??_G?$CSpawnedFunc@VCV_BanditTollScript@NScript@@@@UAEPAXI@Z` | 0x00E4B330 | 0x00E4B333 |
| 0x00E479B0 | equal | `??_G?$CSpawnedFunc@VCV_BanditTollScript@NScript@@@@UAEPAXI@Z` | 0x00E4B330 | 0x00E4B333 |
| 0x00E4B330 | equal | `??_G?$CSpawnedFunc@VCV_BanditTollScript@NScript@@@@UAEPAXI@Z` | 0x00E4B330 | 0x00E4B333 |
| 0x00E4F730 | equal | `??_G?$CSpawnedFunc@VCV_BeardyBaldyScript@NScript@@@@UAEPAXI@Z` | 0x00E4F7D0 | 0x00E4F7D3 |
| 0x00E4F7D0 | equal | `??_G?$CSpawnedFunc@VCV_BeardyBaldyScript@NScript@@@@UAEPAXI@Z` | 0x00E4F7D0 | 0x00E4F7D3 |
| 0x00E543B0 | equal | `??_G?$CSpawnedFunc@VCV_BookCollectingScript@NScript@@@@UAEPAXI@Z` | 0x00E54830 | 0x00E54833 |
| 0x00E54830 | equal | `??_G?$CSpawnedFunc@VCV_BookCollectingScript@NScript@@@@UAEPAXI@Z` | 0x00E54830 | 0x00E54833 |
| 0x00E55CE0 | equal | `??_G?$CSpawnedFunc1@VCV_BookCollectingScript@NScript@@J@@UAEPAXI@Z` | 0x00E57000 | 0x00E57003 |
| 0x00E57000 | equal | `??_G?$CSpawnedFunc1@VCV_BookCollectingScript@NScript@@J@@UAEPAXI@Z` | 0x00E57000 | 0x00E57003 |
| 0x00E57C60 | equal | `??_G?$CSpawnedFunc@VCV_BeggarAndChildScript@NScript@@@@UAEPAXI@Z` | 0x00E57D00 | 0x00E57D03 |
| 0x00E57D00 | equal | `??_G?$CSpawnedFunc@VCV_BeggarAndChildScript@NScript@@@@UAEPAXI@Z` | 0x00E57D00 | 0x00E57D03 |
| 0x00E5D240 | equal | `??_G?$CSpawnedFunc@VCV_BodyGuardScript@NScript@@@@UAEPAXI@Z` | 0x00E5D2E0 | 0x00E5D2E3 |
| 0x00E5D2E0 | equal | `??_G?$CSpawnedFunc@VCV_BodyGuardScript@NScript@@@@UAEPAXI@Z` | 0x00E5D2E0 | 0x00E5D2E3 |
| 0x00E628E0 | equal | `??_G?$CSpawnedFunc@VCV_ChickenKickingScript@NScript@@@@UAEPAXI@Z` | 0x00E62980 | 0x00E62983 |
| 0x00E62980 | equal | `??_G?$CSpawnedFunc@VCV_ChickenKickingScript@NScript@@@@UAEPAXI@Z` | 0x00E62980 | 0x00E62983 |
| 0x00E69030 | equal | `??_G?$CSpawnedFunc@VCV_ChapelOfEvilScript@NScript@@@@UAEPAXI@Z` | 0x00E690D0 | 0x00E690D3 |
| 0x00E690D0 | equal | `??_G?$CSpawnedFunc@VCV_ChapelOfEvilScript@NScript@@@@UAEPAXI@Z` | 0x00E690D0 | 0x00E690D3 |
| 0x00E693F0 | equal | `??_G?$CSpawnedFunc@VCV_ChapelOfEvilScript@NScript@@@@UAEPAXI@Z` | 0x00E690D0 | 0x00E690D3 |
| 0x00E6A7F0 | equal | `??_G?$CSpawnedFunc@VCV_ChapelOfEvilScript@NScript@@@@UAEPAXI@Z` | 0x00E690D0 | 0x00E690D3 |
| 0x00E6E2E0 | equal | `??_G?$CSpawnedFunc@VCV_DemonDoorsScript@NScript@@@@UAEPAXI@Z` | 0x00E74D20 | 0x00E74D23 |
| 0x00E74D20 | equal | `??_G?$CSpawnedFunc@VCV_DemonDoorsScript@NScript@@@@UAEPAXI@Z` | 0x00E74D20 | 0x00E74D23 |
| 0x00E756D0 | equal | `??_G?$CSpawnedFunc@VCV_ExposeMayorScript@NScript@@@@UAEPAXI@Z` | 0x00E75770 | 0x00E75773 |
| 0x00E75770 | equal | `??_G?$CSpawnedFunc@VCV_ExposeMayorScript@NScript@@@@UAEPAXI@Z` | 0x00E75770 | 0x00E75773 |
| 0x00E76920 | equal | `??_G?$CSpawnedFunc0@VCV_ExposeMayorScript@NScript@@@@UAEPAXI@Z` (slot 0 of 0x012E96E0) | 0x00E75770 | 0x00E75773 |
| 0x00E76920 | equal | `??_G?$CSpawnedFunc1@VCV_ExposeMayorScript@NScript@@J@@UAEPAXI@Z` | 0x00E77640 | 0x00E77643 |
| 0x00E77640 | equal | `??_G?$CSpawnedFunc1@VCV_ExposeMayorScript@NScript@@J@@UAEPAXI@Z` | 0x00E77640 | 0x00E77643 |
| 0x00E7B440 | equal | `??_G?$CSpawnedFunc@VCV_FishermanScript@NScript@@@@UAEPAXI@Z` | 0x00E7C810 | 0x00E7C813 |
| 0x00E7C810 | equal | `??_G?$CSpawnedFunc@VCV_FishermanScript@NScript@@@@UAEPAXI@Z` | 0x00E7C810 | 0x00E7C813 |
| 0x00E7E150 | equal | `??_G?$CSpawnedFunc@VCV_FishingCompetitionScript@NScript@@@@UAEPAXI@Z` | 0x00E7E1F0 | 0x00E7E1F3 |
| 0x00E7E1F0 | equal | `??_G?$CSpawnedFunc@VCV_FishingCompetitionScript@NScript@@@@UAEPAXI@Z` | 0x00E7E1F0 | 0x00E7E1F3 |
| 0x00E7F030 | equal | `??_G?$CSpawnedFunc0@VCV_FishingCompetitionScript@NScript@@@@UAEPAXI@Z` (slot 0 of 0x012EA48C) | 0x00E7E1F0 | 0x00E7E1F3 |
| 0x00E820D0 | equal | `??_G?$CSpawnedFunc@VCV_FisticuffsClubScript@NScript@@@@UAEPAXI@Z` | 0x00E82170 | 0x00E82173 |
| 0x00E82170 | equal | `??_G?$CSpawnedFunc@VCV_FisticuffsClubScript@NScript@@@@UAEPAXI@Z` | 0x00E82170 | 0x00E82173 |
| 0x00E8B8A0 | equal | `??_G?$CSpawnedFunc@VCV_GhostGrannyNecklaceScript@NScript@@@@UAEPAXI@Z` | 0x00E8B940 | 0x00E8B943 |
| 0x00E8B940 | equal | `??_G?$CSpawnedFunc@VCV_GhostGrannyNecklaceScript@NScript@@@@UAEPAXI@Z` | 0x00E8B940 | 0x00E8B943 |
| 0x00E90790 | equal | `??_G?$CSpawnedFunc@VCV_GuildMasterScript@NScript@@@@UAEPAXI@Z` | 0x00E90B90 | 0x00E90B93 |
| 0x00E90B90 | equal | `??_G?$CSpawnedFunc@VCV_GuildMasterScript@NScript@@@@UAEPAXI@Z` | 0x00E90B90 | 0x00E90B93 |
| 0x00E929B0 | equal | `??_G?$CSpawnedFunc@VCV_HiddenBootyScript@NScript@@@@UAEPAXI@Z` | 0x00E93BC0 | 0x00E93BC3 |
| 0x00E93BC0 | equal | `??_G?$CSpawnedFunc@VCV_HiddenBootyScript@NScript@@@@UAEPAXI@Z` | 0x00E93BC0 | 0x00E93BC3 |
| 0x00E93DA0 | equal | `??_G?$CSpawnedFunc@VCV_HauntedHouseScript@NScript@@@@UAEPAXI@Z` | 0x00E93E40 | 0x00E93E43 |
| 0x00E93E40 | equal | `??_G?$CSpawnedFunc@VCV_HauntedHouseScript@NScript@@@@UAEPAXI@Z` | 0x00E93E40 | 0x00E93E43 |
| 0x00E96E70 | equal | `??_G?$CSpawnedFunc@VCV_HeroDollsScript@NScript@@@@UAEPAXI@Z` | 0x00E985C0 | 0x00E985C3 |
| 0x00E985C0 | equal | `??_G?$CSpawnedFunc@VCV_HeroDollsScript@NScript@@@@UAEPAXI@Z` | 0x00E985C0 | 0x00E985C3 |
| 0x00E98700 | equal | `??_G?$CSpawnedFunc@VCV_HeroDuelScript@NScript@@@@UAEPAXI@Z` | 0x00E987A0 | 0x00E987A3 |
| 0x00E987A0 | equal | `??_G?$CSpawnedFunc@VCV_HeroDuelScript@NScript@@@@UAEPAXI@Z` | 0x00E987A0 | 0x00E987A3 |
| 0x00E987C0 | equal | `??_G?$CSpawnedFunc@VCV_HeroDuelScript@NScript@@@@UAEPAXI@Z` | 0x00E987A0 | 0x00E987A3 |
| 0x00E9C410 | equal | `??_G?$CSpawnedFunc@VCV_IntroductionToTrophiesScript@NScript@@@@UAEPAXI@Z` | 0x00E9E090 | 0x00E9E093 |
| 0x00E9E090 | equal | `??_G?$CSpawnedFunc@VCV_IntroductionToTrophiesScript@NScript@@@@UAEPAXI@Z` | 0x00E9E090 | 0x00E9E093 |
| 0x00E9FC10 | equal | `??_G?$CSpawnedFunc@VCV_KnotholeGladeGatesScript@NScript@@@@UAEPAXI@Z` | 0x00E9FCB0 | 0x00E9FCB3 |
| 0x00E9FCB0 | equal | `??_G?$CSpawnedFunc@VCV_KnotholeGladeGatesScript@NScript@@@@UAEPAXI@Z` | 0x00E9FCB0 | 0x00E9FCB3 |
| 0x00EA1090 | equal | `??_G?$CSpawnedFunc@VCV_KnotholeGladeGatesScript@NScript@@@@UAEPAXI@Z` | 0x00E9FCB0 | 0x00E9FCB3 |
| 0x00EA1630 | equal | `??_G?$CSpawnedFunc@VCV_KnotholeGladeGatesScript@NScript@@@@UAEPAXI@Z` | 0x00E9FCB0 | 0x00E9FCB3 |
| 0x00EA2DE0 | equal | `??_G?$CSpawnedFunc@VCV_LostTraderScript@NScript@@@@UAEPAXI@Z` | 0x00EA58E0 | 0x00EA58E3 |
| 0x00EA2E80 | equal | `??_G?$CSpawnedFunc@VCV_LostTraderScript@NScript@@@@UAEPAXI@Z` | 0x00EA58E0 | 0x00EA58E3 |
| 0x00EA58E0 | equal | `??_G?$CSpawnedFunc@VCV_LostTraderScript@NScript@@@@UAEPAXI@Z` | 0x00EA58E0 | 0x00EA58E3 |
| 0x00EA7650 | equal | `??_G?$CSpawnedFunc1@VCV_LostTraderScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00EA7650 | 0x00EA765D |
| 0x00EA7760 | equal | `??_G?$CSpawnedFunc@VCV_MazeResearchScript@NScript@@@@UAEPAXI@Z` | 0x00EA8050 | 0x00EA8053 |
| 0x00EA8050 | equal | `??_G?$CSpawnedFunc@VCV_MazeResearchScript@NScript@@@@UAEPAXI@Z` | 0x00EA8050 | 0x00EA8053 |
| 0x00EA8130 | equal | `??_G?$CSpawnedFunc@VCV_MazeResearchScript@NScript@@@@UAEPAXI@Z` | 0x00EA8050 | 0x00EA8053 |
| 0x00EA8740 | equal | `??_G?$CSpawnedFunc@VCV_MurderTwistScript@NScript@@@@UAEPAXI@Z` | 0x00EA87E0 | 0x00EA87E3 |
| 0x00EA87E0 | equal | `??_G?$CSpawnedFunc@VCV_MurderTwistScript@NScript@@@@UAEPAXI@Z` | 0x00EA87E0 | 0x00EA87E3 |
| 0x00EAE980 | equal | `??_G?$CSpawnedFunc@VCV_MurderTwistFinalScript@NScript@@@@UAEPAXI@Z` | 0x00EB64D0 | 0x00EB64D3 |
| 0x00EB64D0 | equal | `??_G?$CSpawnedFunc@VCV_MurderTwistFinalScript@NScript@@@@UAEPAXI@Z` | 0x00EB64D0 | 0x00EB64D3 |
| 0x00EB6CB0 | equal | `??_G?$CSpawnedFunc@VCV_MayorsInvitationScript@NScript@@@@UAEPAXI@Z` | 0x00EB6D50 | 0x00EB6D53 |
| 0x00EB6D50 | equal | `??_G?$CSpawnedFunc@VCV_MayorsInvitationScript@NScript@@@@UAEPAXI@Z` | 0x00EB6D50 | 0x00EB6D53 |
| 0x00EB94A0 | equal | `??_G?$CSpawnedFunc@VCV_MayorsInvitationScript@NScript@@@@UAEPAXI@Z` | 0x00EB6D50 | 0x00EB6D53 |
| 0x00EBCCD0 | equal | `??_G?$CSpawnedFunc@VCV_OracleScript@NScript@@@@UAEPAXI@Z` | 0x00EBED50 | 0x00EBED53 |
| 0x00EBED50 | equal | `??_G?$CSpawnedFunc@VCV_OracleScript@NScript@@@@UAEPAXI@Z` | 0x00EBED50 | 0x00EBED53 |
| 0x00EBEEE0 | equal | `??_G?$CSpawnedFunc@VCV_ParanoidWhispersScript@NScript@@@@UAEPAXI@Z` | 0x00EC1160 | 0x00EC1163 |
| 0x00EBEF80 | equal | `??_G?$CSpawnedFunc@VCV_ParanoidWhispersScript@NScript@@@@UAEPAXI@Z` | 0x00EC1160 | 0x00EC1163 |
| 0x00EC1160 | equal | `??_G?$CSpawnedFunc@VCV_ParanoidWhispersScript@NScript@@@@UAEPAXI@Z` | 0x00EC1160 | 0x00EC1163 |
| 0x00EC1240 | equal | `??_G?$CSpawnedFunc@VCV_PicnicAreaAfterWaspBossScript@NScript@@@@UAEPAXI@Z` | 0x00EC1730 | 0x00EC1733 |
| 0x00EC1730 | equal | `??_G?$CSpawnedFunc@VCV_PicnicAreaAfterWaspBossScript@NScript@@@@UAEPAXI@Z` | 0x00EC1730 | 0x00EC1733 |
| 0x00EC1850 | equal | `??_G?$CSpawnedFunc@VCV_RandomPopulationSimScript@NScript@@@@UAEPAXI@Z` | 0x00EC18F0 | 0x00EC18F3 |
| 0x00EC18F0 | equal | `??_G?$CSpawnedFunc@VCV_RandomPopulationSimScript@NScript@@@@UAEPAXI@Z` | 0x00EC18F0 | 0x00EC18F3 |
| 0x00EC3CA0 | equal | `??_G?$CSpawnedFunc@VCV_RockTrollFirstEncounterScript@NScript@@@@UAEPAXI@Z` | 0x00EC4920 | 0x00EC4923 |
| 0x00EC4920 | equal | `??_G?$CSpawnedFunc@VCV_RockTrollFirstEncounterScript@NScript@@@@UAEPAXI@Z` | 0x00EC4920 | 0x00EC4923 |
| 0x00EC5330 | equal | `??_G?$CSpawnedFunc1@VCV_RockTrollFirstEncounterScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00EC5330 | 0x00EC533D |
| 0x00EC5440 | equal | `??_G?$CSpawnedFunc@VCV_SickChildScript@NScript@@@@UAEPAXI@Z` | 0x00ECD760 | 0x00ECD763 |
| 0x00ECD760 | equal | `??_G?$CSpawnedFunc@VCV_SickChildScript@NScript@@@@UAEPAXI@Z` | 0x00ECD760 | 0x00ECD763 |
| 0x00ED0F50 | equal | `??_G?$CSpawnedFunc@VCV_SingingStonesScript@NScript@@@@UAEPAXI@Z` | 0x00ED0FF0 | 0x00ED0FF3 |
| 0x00ED0FF0 | equal | `??_G?$CSpawnedFunc@VCV_SingingStonesScript@NScript@@@@UAEPAXI@Z` | 0x00ED0FF0 | 0x00ED0FF3 |
| 0x00ED3A90 | equal | `??_G?$CSpawnedFunc@VCV_StatueMasterScript@NScript@@@@UAEPAXI@Z` | 0x00ED49F0 | 0x00ED49F3 |
| 0x00ED49F0 | equal | `??_G?$CSpawnedFunc@VCV_StatueMasterScript@NScript@@@@UAEPAXI@Z` | 0x00ED49F0 | 0x00ED49F3 |
| 0x00ED4B90 | equal | `??_G?$CSpawnedFunc@VCV_SwordInTheStoneScript@NScript@@@@UAEPAXI@Z` | 0x00ED4C30 | 0x00ED4C33 |
| 0x00ED4C30 | equal | `??_G?$CSpawnedFunc@VCV_SwordInTheStoneScript@NScript@@@@UAEPAXI@Z` | 0x00ED4C30 | 0x00ED4C33 |
| 0x00ED7790 | equal | `??_G?$CSpawnedFunc@VCV_TalentlessBardScript@NScript@@@@UAEPAXI@Z` | 0x00ED8370 | 0x00ED8373 |
| 0x00ED8370 | equal | `??_G?$CSpawnedFunc@VCV_TalentlessBardScript@NScript@@@@UAEPAXI@Z` | 0x00ED8370 | 0x00ED8373 |
| 0x00ED99A0 | equal | `??_G?$CSpawnedFunc1@VCV_TalentlessBardScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00ED99A0 | 0x00ED99AD |
| 0x00EDAE70 | equal | `??_G?$CSpawnedFunc@VCV_TempleOfLightScript@NScript@@@@UAEPAXI@Z` | 0x00EDAF10 | 0x00EDAF13 |
| 0x00EDAF10 | equal | `??_G?$CSpawnedFunc@VCV_TempleOfLightScript@NScript@@@@UAEPAXI@Z` | 0x00EDAF10 | 0x00EDAF13 |
| 0x00EDB190 | equal | `??_G?$CSpawnedFunc@VCV_TempleOfLightScript@NScript@@@@UAEPAXI@Z` | 0x00EDAF10 | 0x00EDAF13 |
| 0x00EDC450 | equal | `??_G?$CSpawnedFunc@VCV_TempleOfLightScript@NScript@@@@UAEPAXI@Z` | 0x00EDAF10 | 0x00EDAF13 |
| 0x00EDEC70 | equal | `??_G?$CSpawnedFunc@VCV_TravellingHeroesScript@NScript@@@@UAEPAXI@Z` | 0x00EE1D70 | 0x00EE1D73 |
| 0x00EE1D70 | equal | `??_G?$CSpawnedFunc@VCV_TravellingHeroesScript@NScript@@@@UAEPAXI@Z` | 0x00EE1D70 | 0x00EE1D73 |
| 0x00EE4710 | equal | `??_G?$CSpawnedFunc@VCV_TourGuideScript@NScript@@@@UAEPAXI@Z` | 0x00EE56D0 | 0x00EE56D3 |
| 0x00EE47B0 | equal | `??_G?$CSpawnedFunc@VCV_TourGuideScript@NScript@@@@UAEPAXI@Z` | 0x00EE56D0 | 0x00EE56D3 |

## 3. Counts by list entry

A table counts as right only when all its slots have the right names and no function that it reaches in the object differs from its home: slot functions and the functions they call. Counted by table and with uc_count.py (all used copies that differ).

- **Every class table right: 99 rows**, all but the 2 below.
- **One table still wrong, as at HEAD: 2 rows.** Their thread's table is cured of `~CSpawnedFuncBase`; another used copy differs from its home:

- 0x00E76920: `?SuspendableProcess@?$CSpawnedFunc0@VCV_ExposeMayorScript@NScript@@@@UAEXXZ` (home 0x00E75760)
- 0x00E7F030: `?SuspendableProcess@?$CSpawnedFunc0@VCV_FishingCompetitionScript@NScript@@@@UAEXXZ` (home 0x00E7E1E0)

## 4. Not checked, and left out

- The copies named above are not cured here; a later kit takes them.
- 40 more rows have the wrong `~CSpawnedFuncBase` and a second wrong copy; they follow later.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 7 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 2 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 5.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 1: 0x00E55CE0 | none |
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 2: 0x00E693F0 0x00EDB190 | none |
| `?SuspendableProcess@?$CSpawnedFunc0@VCV_ExposeMayorScript@NScript@@@@UAEXXZ` | 0x00E75760 | 1: 0x00E76920 | 0x00E76920 |
| `?SuspendableProcess@?$CSpawnedFunc0@VCV_FishingCompetitionScript@NScript@@@@UAEXXZ` | 0x00E7E1E0 | 1: 0x00E7F030 | 0x00E7F030 |
| `??0?$CSpawnedFunc@VCV_HauntedHouseScript@NScript@@@@QAE@ABVCCharString@@KPAVCV_HauntedHouseScript@NScript@@P823@AEXXZ@Z` | 0x00E95F10 | 2: 0x00E93DA0 0x00E93E40 | none |

## Landing
- Queue subject: `land: 101 more script rows make retail's own ~CSpawnedFuncBase (C_SPAWNEDHDR_3)`
- Body: `Retail's ~CSpawnedFuncBase calls the destructor of its predicate pointer; the copies in these rows had it written out. The rows set the switch that C_SPAWNEDHDR_1 brought; no own function changes.`
