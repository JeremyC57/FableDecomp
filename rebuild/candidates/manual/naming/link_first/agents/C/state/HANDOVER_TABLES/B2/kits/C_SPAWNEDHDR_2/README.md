# C_SPAWNEDHDR_2: 101 script rows call the destructor of the thread's predicate pointer, as Fable.exe does

Account C kit, made on C's second machine. The second kit after C_SPAWNEDHDR_1 (landed in fee70ac390), with the same line. 101 rows, one line of code more in each, 1 test changed. In 5 rows the `// Leaf:` comment is written in full as well. No shared header, no name and no compiler flag changes. No home changes its selection (strong or pick-any). No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at a2d0149472, gated at ac767696ae.

**On top: what needs reading**

- **Made anew from HEAD's text.** Older drafts of the kits C_SPAWNEDHDR_2, _3 and _4 exist; nothing of them is used. Each row is HEAD's text plus one line. In 5 rows the comment `// Leaf:` changes too: 0x00DA05D0 and 0x00DF4E00 had none, 0x00DBDE40, 0x00DEFF60 and 0x00E1C0F0 had only `DoMission`; the comment now gives the name that self_symbols.tsv has for the row.
- **The line is scaffolding, not retail (declared only):** `#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY`. The switch is in engine/CSpawnedFuncBase.h since C_SPAWNEDHDR_1.
- **One exception, the same in 101 of 101 objects:** the copy of `??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ` goes, and the object calls the landed row 0x00CDD4F0 instead (section 2).
- **98 of 101 rows have every class table right now; 3 keep one wrong table**, as at HEAD (section 3).
- **The kit corrects copies and tables; it cures no fault in behaviour.** The copy before released the predicate in the same way, written out in place.

## 1. What changes, and why

**Problem.** Each of these objects holds a copy of `??1CSpawnedFuncBase@@UAE@XZ` (home 0x00CDD4C0), and the deleting destructor of the row's thread class calls it. That deleting destructor stands in slot 0 of a class table. Fable.exe's function has 35 bytes and calls the destructor of its predicate pointer at 0x00CDD4F0. The copies had 76 bytes with that destructor expanded.

**Cure.** With the switch the header declares the pointer's destructor without a body, so the compiler calls it. The copy of `~CSpawnedFuncBase` equals 0x00CDD4C0 in all 101 objects.

## 2. Evidence

- **HEAD's object against the new one, every row** (all sections except debug data; logs/control/SPAWNED_COPIES.tsv, made by logs/hdrcmp.py of C_SPAWNEDHDR_1): only `~CSpawnedFuncBase` changes, only the copy of the pointer's destructor goes, nothing comes.
- **The function that is called now is landed under exactly this name.** 0x00CDD4F0 has the name in self_symbols.tsv and in reloc_bindings.tsv. Its source is `rebuild/src/compiled/00/cd/DestvalstdallocatorCCountedPointerQuadricOptimiserInternalsCOptimisedPrimitiveCC_COptimisedPrimitive_00cdd4f0.cpp`. The file name is old; the text defines `template CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer();`.
- **Fable.exe calls the home.** 102 deleting destructors in the 101 rows refer to `~CSpawnedFuncBase`; each call in Fable.exe goes to 0x00CDD4C0. Table below.
- **Before the build, on 4b3c0da8ff:** own functions equal in 101 of 101 rows; calls and data targets of 508 functions compared with their homes, 0 new wrong names, 1 as at HEAD (the constructor of the cast map, 0x00CDBF70, in 0x00DA0230); 1,412 symbols that stand in both objects keep their selection; strong-definition check 0 clashes; 0 new class models in the rows.
- **On the built objects:** the comparison above, 101 of 101 rows. Access letters of every name in the objects against the PDBs (access_def.py): objects 101 of 101 missing none | names with another letter 0.
- **Tests.** 100 rows keep their landed test. The test of 0x00DDAE40 links the row's object alone and gets one line, a stand-in (its trap) for the pointer's destructor, as 0x00D3A4A0 got in C_SPAWNEDHDR_1. The test never runs it.

| Row | Own function | Function that refers to 0x00CDD4C0 | It stands at | Call to 0x00CDD4C0 at |
|---|---|---|---|---|
| 0x00D9A0A0 | equal | `??_G?$CSpawnedFunc@VCQ_HobbeToothContestScript@NScript@@@@UAEPAXI@Z` | 0x00D9A140 | 0x00D9A143 |
| 0x00D9A140 | equal | `??_G?$CSpawnedFunc@VCQ_HobbeToothContestScript@NScript@@@@UAEPAXI@Z` | 0x00D9A140 | 0x00D9A143 |
| 0x00D9A190 | equal | `??_G?$CSpawnedFunc@VCQ_HobbeToothContestScript@NScript@@@@UAEPAXI@Z` | 0x00D9A140 | 0x00D9A143 |
| 0x00D9DA90 | equal | `??_G?$CSpawnedFunc1@VCQ_HobbeToothContestScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00D9DA90 | 0x00D9DA9D |
| 0x00D9E520 | equal | `??_G?$CSpawnedFunc@VCQ_MinionCampScript@NScript@@@@UAEPAXI@Z` | 0x00D9E5C0 | 0x00D9E5C3 |
| 0x00D9E5C0 | equal | `??_G?$CSpawnedFunc@VCQ_MinionCampScript@NScript@@@@UAEPAXI@Z` | 0x00D9E5C0 | 0x00D9E5C3 |
| 0x00DA0230 | equal | `??_G?$CSpawnedFunc@VCQ_MinionCampScript@NScript@@@@UAEPAXI@Z` | 0x00D9E5C0 | 0x00D9E5C3 |
| 0x00DA05D0 | equal | `??_G?$CSpawnedFunc@VCQ_MinionCampScript@NScript@@@@UAEPAXI@Z` | 0x00D9E5C0 | 0x00D9E5C3 |
| 0x00DA0EF0 | equal | `??_G?$CSpawnedFunc1@VCQ_MinionCampScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00DA29F0 | 0x00DA29FD |
| 0x00DA0EF0 | equal | `??_G?$CSpawnedFunc@VCQ_MinionCampScript@NScript@@@@UAEPAXI@Z` | 0x00D9E5C0 | 0x00D9E5C3 |
| 0x00DA29F0 | equal | `??_G?$CSpawnedFunc1@VCQ_MinionCampScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00DA29F0 | 0x00DA29FD |
| 0x00DA33A0 | equal | `??_G?$CSpawnedFunc@VCQ_MinionClifftopChaseScript@NScript@@@@UAEPAXI@Z` | 0x00DA3440 | 0x00DA3443 |
| 0x00DA3440 | equal | `??_G?$CSpawnedFunc@VCQ_MinionClifftopChaseScript@NScript@@@@UAEPAXI@Z` | 0x00DA3440 | 0x00DA3443 |
| 0x00DA34B0 | equal | `??_G?$CSpawnedFunc@VCQ_MinionClifftopChaseScript@NScript@@@@UAEPAXI@Z` | 0x00DA3440 | 0x00DA3443 |
| 0x00DAACE0 | equal | `??_G?$CSpawnedFunc@VCQ_NewOakValeIntroScript@NScript@@@@UAEPAXI@Z` | 0x00DAAD80 | 0x00DAAD83 |
| 0x00DAAD80 | equal | `??_G?$CSpawnedFunc@VCQ_NewOakValeIntroScript@NScript@@@@UAEPAXI@Z` | 0x00DAAD80 | 0x00DAAD83 |
| 0x00DABAC0 | equal | `??_G?$CSpawnedFunc@VCQ_NewOakValeIntroScript@NScript@@@@UAEPAXI@Z` | 0x00DAAD80 | 0x00DAAD83 |
| 0x00DBDE40 | equal | `??_G?$CSpawnedFunc@VCQ_NewOakValeIntroScript@NScript@@@@UAEPAXI@Z` | 0x00DAAD80 | 0x00DAAD83 |
| 0x00DBF210 | equal | `??_G?$CSpawnedFunc@VCQ_OakValeBanditRaidScript@NScript@@@@UAEPAXI@Z` | 0x00DBF2B0 | 0x00DBF2B3 |
| 0x00DBF2B0 | equal | `??_G?$CSpawnedFunc@VCQ_OakValeBanditRaidScript@NScript@@@@UAEPAXI@Z` | 0x00DBF2B0 | 0x00DBF2B3 |
| 0x00DC26B0 | equal | `??_G?$CSpawnedFunc@VCQ_OpeningGraveyardSecretPassageScript@NScript@@@@UAEPAXI@Z` | 0x00DC2750 | 0x00DC2753 |
| 0x00DC2750 | equal | `??_G?$CSpawnedFunc@VCQ_OpeningGraveyardSecretPassageScript@NScript@@@@UAEPAXI@Z` | 0x00DC2750 | 0x00DC2753 |
| 0x00DC27C0 | equal | `??_G?$CSpawnedFunc@VCQ_OpeningGraveyardSecretPassageScript@NScript@@@@UAEPAXI@Z` | 0x00DC2750 | 0x00DC2753 |
| 0x00DCA6A0 | equal | `??_G?$CSpawnedFunc1@VCQ_OpeningGraveyardSecretPassageScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00DCA6A0 | 0x00DCA6AD |
| 0x00DCC660 | equal | `??_G?$CSpawnedFunc@VCQ_OrchardFarmRaidScript@NScript@@@@UAEPAXI@Z` | 0x00DCC700 | 0x00DCC703 |
| 0x00DCC700 | equal | `??_G?$CSpawnedFunc@VCQ_OrchardFarmRaidScript@NScript@@@@UAEPAXI@Z` | 0x00DCC700 | 0x00DCC703 |
| 0x00DD2240 | equal | `??_G?$CSpawnedFunc@VCQ_OrchardFarmRaidEvilScript@NScript@@@@UAEPAXI@Z` | 0x00DD22E0 | 0x00DD22E3 |
| 0x00DD22E0 | equal | `??_G?$CSpawnedFunc@VCQ_OrchardFarmRaidEvilScript@NScript@@@@UAEPAXI@Z` | 0x00DD22E0 | 0x00DD22E3 |
| 0x00DD25C0 | equal | `??_G?$CSpawnedFunc@VCQ_OrchardFarmRaidGoodScript@NScript@@@@UAEPAXI@Z` | 0x00DD2660 | 0x00DD2663 |
| 0x00DD2660 | equal | `??_G?$CSpawnedFunc@VCQ_OrchardFarmRaidGoodScript@NScript@@@@UAEPAXI@Z` | 0x00DD2660 | 0x00DD2663 |
| 0x00DD2BC0 | equal | `??_G?$CSpawnedFunc@VCQ_PrisonEscapeRescueMotherScript@NScript@@@@UAEPAXI@Z` | 0x00DD2C60 | 0x00DD2C63 |
| 0x00DD2C60 | equal | `??_G?$CSpawnedFunc@VCQ_PrisonEscapeRescueMotherScript@NScript@@@@UAEPAXI@Z` | 0x00DD2C60 | 0x00DD2C63 |
| 0x00DD2CE0 | equal | `??_G?$CSpawnedFunc@VCQ_PrisonEscapeRescueMotherScript@NScript@@@@UAEPAXI@Z` | 0x00DD2C60 | 0x00DD2C63 |
| 0x00DDADA0 | equal | `??_G?$CSpawnedFunc@VCQ_PrisonRaceScript@NScript@@@@UAEPAXI@Z` | 0x00DDC930 | 0x00DDC933 |
| 0x00DDAE40 | equal | `??_G?$CSpawnedFunc@VCQ_PrisonRaceScript@NScript@@@@UAEPAXI@Z` | 0x00DDC930 | 0x00DDC933 |
| 0x00DDC930 | equal | `??_G?$CSpawnedFunc@VCQ_PrisonRaceScript@NScript@@@@UAEPAXI@Z` | 0x00DDC930 | 0x00DDC933 |
| 0x00DDDD80 | equal | `??_G?$CSpawnedFunc@VCQ_PrisonWardenGameScript@NScript@@@@UAEPAXI@Z` | 0x00DDF040 | 0x00DDF043 |
| 0x00DDF040 | equal | `??_G?$CSpawnedFunc@VCQ_PrisonWardenGameScript@NScript@@@@UAEPAXI@Z` | 0x00DDF040 | 0x00DDF043 |
| 0x00DE0790 | equal | `??_G?$CSpawnedFunc@VCQ_RansomVictimScript@NScript@@@@UAEPAXI@Z` | 0x00DE0830 | 0x00DE0833 |
| 0x00DE0830 | equal | `??_G?$CSpawnedFunc@VCQ_RansomVictimScript@NScript@@@@UAEPAXI@Z` | 0x00DE0830 | 0x00DE0833 |
| 0x00DE0850 | equal | `??_G?$CSpawnedFunc@VCQ_RansomVictimScript@NScript@@@@UAEPAXI@Z` | 0x00DE0830 | 0x00DE0833 |
| 0x00DE8340 | equal | `??_G?$CSpawnedFunc1@VCQ_RansomVictimScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00DE8340 | 0x00DE834D |
| 0x00DEBE50 | equal | `??_G?$CSpawnedFunc@VCQ_RansomVictimChiefsHouseScript@NScript@@@@UAEPAXI@Z` | 0x00DEC710 | 0x00DEC713 |
| 0x00DEC710 | equal | `??_G?$CSpawnedFunc@VCQ_RansomVictimChiefsHouseScript@NScript@@@@UAEPAXI@Z` | 0x00DEC710 | 0x00DEC713 |
| 0x00DECA10 | equal | `??_G?$CSpawnedFunc@VCQ_SecretPassageScript@NScript@@@@UAEPAXI@Z` | 0x00DECAB0 | 0x00DECAB3 |
| 0x00DECAB0 | equal | `??_G?$CSpawnedFunc@VCQ_SecretPassageScript@NScript@@@@UAEPAXI@Z` | 0x00DECAB0 | 0x00DECAB3 |
| 0x00DECAD0 | equal | `??_G?$CSpawnedFunc@VCQ_SecretPassageScript@NScript@@@@UAEPAXI@Z` | 0x00DECAB0 | 0x00DECAB3 |
| 0x00DEF760 | equal | `??_G?$CSpawnedFunc@VCQ_SecretPassageScript@NScript@@@@UAEPAXI@Z` | 0x00DECAB0 | 0x00DECAB3 |
| 0x00DEFF60 | equal | `??_G?$CSpawnedFunc@VCQ_SecretPassageScript@NScript@@@@UAEPAXI@Z` | 0x00DECAB0 | 0x00DECAB3 |
| 0x00DF12E0 | equal | `??_G?$CSpawnedFunc@VCQ_SummoningTheShipScript@NScript@@@@UAEPAXI@Z` | 0x00DF1380 | 0x00DF1383 |
| 0x00DF1380 | equal | `??_G?$CSpawnedFunc@VCQ_SummoningTheShipScript@NScript@@@@UAEPAXI@Z` | 0x00DF1380 | 0x00DF1383 |
| 0x00DF4150 | equal | `??_G?$CSpawnedFunc@VCQ_TentacleKrakenBossFightScript@NScript@@@@UAEPAXI@Z` | 0x00DF41F0 | 0x00DF41F3 |
| 0x00DF41F0 | equal | `??_G?$CSpawnedFunc@VCQ_TentacleKrakenBossFightScript@NScript@@@@UAEPAXI@Z` | 0x00DF41F0 | 0x00DF41F3 |
| 0x00DF4E00 | equal | `??_G?$CSpawnedFunc@VCQ_TentacleKrakenBossFightScript@NScript@@@@UAEPAXI@Z` | 0x00DF41F0 | 0x00DF41F3 |
| 0x00DF5F50 | equal | `??_G?$CSpawnedFunc@VCQ_TraderConflictEvilScript@NScript@@@@UAEPAXI@Z` | 0x00DF5FF0 | 0x00DF5FF3 |
| 0x00DF5FF0 | equal | `??_G?$CSpawnedFunc@VCQ_TraderConflictEvilScript@NScript@@@@UAEPAXI@Z` | 0x00DF5FF0 | 0x00DF5FF3 |
| 0x00DF6010 | equal | `??_G?$CSpawnedFunc@VCQ_TraderConflictEvilScript@NScript@@@@UAEPAXI@Z` | 0x00DF5FF0 | 0x00DF5FF3 |
| 0x00DFA390 | equal | `??_G?$CSpawnedFunc@VCQ_TraderConflictGoodScript@NScript@@@@UAEPAXI@Z` | 0x00DFA430 | 0x00DFA433 |
| 0x00DFA430 | equal | `??_G?$CSpawnedFunc@VCQ_TraderConflictGoodScript@NScript@@@@UAEPAXI@Z` | 0x00DFA430 | 0x00DFA433 |
| 0x00E00C20 | equal | `??_G?$CSpawnedFunc@VCQ_TraderEscortScript@NScript@@@@UAEPAXI@Z` | 0x00E00CC0 | 0x00E00CC3 |
| 0x00E00CC0 | equal | `??_G?$CSpawnedFunc@VCQ_TraderEscortScript@NScript@@@@UAEPAXI@Z` | 0x00E00CC0 | 0x00E00CC3 |
| 0x00E00DB0 | equal | `??_G?$CSpawnedFunc@VCQ_TraderEscortScript@NScript@@@@UAEPAXI@Z` | 0x00E00CC0 | 0x00E00CC3 |
| 0x00E0B0A0 | equal | `??_G?$CSpawnedFunc@VCQ_UndeadRisingScript@NScript@@@@UAEPAXI@Z` | 0x00E0B140 | 0x00E0B143 |
| 0x00E0B140 | equal | `??_G?$CSpawnedFunc@VCQ_UndeadRisingScript@NScript@@@@UAEPAXI@Z` | 0x00E0B140 | 0x00E0B143 |
| 0x00E0DE90 | equal | `??_G?$CSpawnedFunc@VCQ_UndeadRisingScript@NScript@@@@UAEPAXI@Z` | 0x00E0B140 | 0x00E0B143 |
| 0x00E0E8E0 | equal | `??_G?$CSpawnedFunc@VCQ_WaspBossScript@NScript@@@@UAEPAXI@Z` | 0x00E0E980 | 0x00E0E983 |
| 0x00E0E980 | equal | `??_G?$CSpawnedFunc@VCQ_WaspBossScript@NScript@@@@UAEPAXI@Z` | 0x00E0E980 | 0x00E0E983 |
| 0x00E13E20 | equal | `??_G?$CSpawnedFunc@VCQ_WhiteBalverineKnotholeGladeScript@NScript@@@@UAEPAXI@Z` | 0x00E13EC0 | 0x00E13EC3 |
| 0x00E13EC0 | equal | `??_G?$CSpawnedFunc@VCQ_WhiteBalverineKnotholeGladeScript@NScript@@@@UAEPAXI@Z` | 0x00E13EC0 | 0x00E13EC3 |
| 0x00E13F10 | equal | `??_G?$CSpawnedFunc@VCQ_WhiteBalverineKnotholeGladeScript@NScript@@@@UAEPAXI@Z` | 0x00E13EC0 | 0x00E13EC3 |
| 0x00E18570 | equal | `??_G?$CSpawnedFunc@VCQ_WhiteBalverineWWScript@NScript@@@@UAEPAXI@Z` | 0x00E18610 | 0x00E18613 |
| 0x00E18610 | equal | `??_G?$CSpawnedFunc@VCQ_WhiteBalverineWWScript@NScript@@@@UAEPAXI@Z` | 0x00E18610 | 0x00E18613 |
| 0x00E1A8D0 | equal | `??_G?$CSpawnedFunc@VCQ_WizardBattleScript@NScript@@@@UAEPAXI@Z` | 0x00E1A970 | 0x00E1A973 |
| 0x00E1A970 | equal | `??_G?$CSpawnedFunc@VCQ_WizardBattleScript@NScript@@@@UAEPAXI@Z` | 0x00E1A970 | 0x00E1A973 |
| 0x00E1C0F0 | equal | `??_G?$CSpawnedFunc@VCQ_WizardBattleScript@NScript@@@@UAEPAXI@Z` | 0x00E1A970 | 0x00E1A973 |
| 0x00E1C580 | equal | `??_G?$CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` (slot 0 of 0x012E11CC) | 0x00E1CD20 | 0x00E1CD23 |
| 0x00E1CD20 | equal | `??_G?$CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@AAVCScriptThing@@@@UAEPAXI@Z` | 0x00E1CD20 | 0x00E1CD23 |
| 0x00E1DC30 | equal | `??_G?$CSpawnedFunc@VCQR_EscortTraderScript@NScript@@@@UAEPAXI@Z` | 0x00E1DCD0 | 0x00E1DCD3 |
| 0x00E1DCD0 | equal | `??_G?$CSpawnedFunc@VCQR_EscortTraderScript@NScript@@@@UAEPAXI@Z` | 0x00E1DCD0 | 0x00E1DCD3 |
| 0x00E1F0C0 | equal | `??_G?$CSpawnedFunc@VCQR_EscortTraderScript@NScript@@@@UAEPAXI@Z` | 0x00E1DCD0 | 0x00E1DCD3 |
| 0x00E25690 | equal | `??_G?$CSpawnedFunc@VCQR_EscortTrader_ManagerScript@NScript@@@@UAEPAXI@Z` | 0x00E25730 | 0x00E25733 |
| 0x00E25730 | equal | `??_G?$CSpawnedFunc@VCQR_EscortTrader_ManagerScript@NScript@@@@UAEPAXI@Z` | 0x00E25730 | 0x00E25733 |
| 0x00E25A10 | equal | `??_G?$CSpawnedFunc@VCQS_GuardianSisterInfoScript@NScript@@@@UAEPAXI@Z` | 0x00E25EF0 | 0x00E25EF3 |
| 0x00E25EF0 | equal | `??_G?$CSpawnedFunc@VCQS_GuardianSisterInfoScript@NScript@@@@UAEPAXI@Z` | 0x00E25EF0 | 0x00E25EF3 |
| 0x00E26820 | equal | `??_G?$CSpawnedFunc@VCQS_GuardianSisterInfo2_SisterInBanditCampScript@NScript@@@@UAEPAXI@Z` | 0x00E26DB0 | 0x00E26DB3 |
| 0x00E26DB0 | equal | `??_G?$CSpawnedFunc@VCQS_GuardianSisterInfo2_SisterInBanditCampScript@NScript@@@@UAEPAXI@Z` | 0x00E26DB0 | 0x00E26DB3 |
| 0x00E27880 | equal | `??_G?$CSpawnedFunc@VCQS_GuardianTrophyDealerInfoScript@NScript@@@@UAEPAXI@Z` | 0x00E27E10 | 0x00E27E13 |
| 0x00E27E10 | equal | `??_G?$CSpawnedFunc@VCQS_GuardianTrophyDealerInfoScript@NScript@@@@UAEPAXI@Z` | 0x00E27E10 | 0x00E27E13 |
| 0x00E28D40 | equal | `??_G?$CSpawnedFunc@VCQS_MeetSisterScript@NScript@@@@UAEPAXI@Z` | 0x00E29270 | 0x00E29273 |
| 0x00E29270 | equal | `??_G?$CSpawnedFunc@VCQS_MeetSisterScript@NScript@@@@UAEPAXI@Z` | 0x00E29270 | 0x00E29273 |
| 0x00E29A80 | equal | `??_G?$CSpawnedFunc@VCQS_ScytheInfoScript@NScript@@@@UAEPAXI@Z` | 0x00E2A2D0 | 0x00E2A2D3 |
| 0x00E2A2D0 | equal | `??_G?$CSpawnedFunc@VCQS_ScytheInfoScript@NScript@@@@UAEPAXI@Z` | 0x00E2A2D0 | 0x00E2A2D3 |
| 0x00E2AC90 | equal | `??_G?$CSpawnedFunc@VCV_AmbushScamScript@NScript@@@@UAEPAXI@Z` | 0x00E2AD30 | 0x00E2AD33 |
| 0x00E2AD30 | equal | `??_G?$CSpawnedFunc@VCV_AmbushScamScript@NScript@@@@UAEPAXI@Z` | 0x00E2AD30 | 0x00E2AD33 |
| 0x00E2B090 | equal | `??_G?$CSpawnedFunc@VCV_AmbushScamScript@NScript@@@@UAEPAXI@Z` | 0x00E2AD30 | 0x00E2AD33 |
| 0x00E324A0 | equal | `??_G?$CSpawnedFunc@VCV_ArcheryCompetitionScript@NScript@@@@UAEPAXI@Z` | 0x00E374A0 | 0x00E374A3 |
| 0x00E32540 | equal | `??_G?$CSpawnedFunc@VCV_ArcheryCompetitionScript@NScript@@@@UAEPAXI@Z` | 0x00E374A0 | 0x00E374A3 |
| 0x00E374A0 | equal | `??_G?$CSpawnedFunc@VCV_ArcheryCompetitionScript@NScript@@@@UAEPAXI@Z` | 0x00E374A0 | 0x00E374A3 |
| 0x00E37730 | equal | `??_G?$CSpawnedFunc@VCV_AssassinAttacksScript@NScript@@@@UAEPAXI@Z` | 0x00E38D30 | 0x00E38D33 |
| 0x00E38D30 | equal | `??_G?$CSpawnedFunc@VCV_AssassinAttacksScript@NScript@@@@UAEPAXI@Z` | 0x00E38D30 | 0x00E38D33 |
| 0x00E39510 | equal | `??_G?$CSpawnedFunc1@VCV_AssassinAttacksScript@NScript@@VCScriptThing@@@@UAEPAXI@Z` | 0x00E39510 | 0x00E3951D |
| 0x00E39540 | equal | `??_G?$CSpawnedFunc0@VCV_AssassinAttacksScript@NScript@@@@UAEPAXI@Z` (slot 0 of 0x012E35C4) | 0x00E38D30 | 0x00E38D33 |

## 3. Counts by list entry

A table counts as right only when all its slots have the right names and no function that it reaches in the object differs from its home: slot functions and the functions they call. Counted by table and with uc_count.py (all used copies that differ).

- **Every class table right: 98 rows**, all but the 3 below.
- **One table still wrong, as at HEAD: 3 rows.** Their thread's table is cured of `~CSpawnedFuncBase`; another used copy differs from its home:

- 0x00DF6010: `?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ` (home 0x004AA900)
- 0x00E1C580: `?SuspendableProcess@?$CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@VCScriptThing@@@@UAEXXZ` (home 0x00E1CAC0)
- 0x00E39540: `?SuspendableProcess@?$CSpawnedFunc0@VCV_AssassinAttacksScript@NScript@@@@UAEXXZ` (home 0x00E377C0)

## 4. Not checked, and left out

- The copies named above are not cured here; a later kit takes them.
- 40 more rows have the wrong `~CSpawnedFuncBase` and a second wrong copy; they follow later.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 9 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 3 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 6.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 3: 0x00D9A190 0x00DC27C0 0x00E13F10 | none |
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 1: 0x00DA0EF0 | none |
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 2: 0x00DF6010 0x00E2B090 | none |
| `?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ` | 0x004AA900 | 1: 0x00DF6010 | 0x00DF6010 |
| `?SuspendableProcess@?$CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00E1CAC0 | 1: 0x00E1C580 | 0x00E1C580 |
| `?SuspendableProcess@?$CSpawnedFunc0@VCV_AssassinAttacksScript@NScript@@@@UAEXXZ` | 0x00E377C0 | 1: 0x00E39540 | 0x00E39540 |

## Landing
- Queue subject: `land: 101 more script rows make retail's own ~CSpawnedFuncBase (C_SPAWNEDHDR_2)`
- Body: `Retail's ~CSpawnedFuncBase calls the destructor of its predicate pointer; the copies in these rows had it written out. The rows set the switch that C_SPAWNEDHDR_1 brought; no own function changes.`
