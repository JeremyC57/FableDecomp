# C_CTCTAB_1: class tables of 106 component rows

Account C kit (builder CB3), from account A's list `name_risk/research/editors/ROWS_TABLES_B.tsv` (ED3) and A's drafts in `name_risk/research/RS2`. 106 rows. No shared header, no compiler flag and no function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`) at BASESHA, gated at GATEDSHA.

## 1. What changes, and why

**Problem.** Each row holds a short local class for a component class. That class left out virtual functions that the class in Fable.exe has, or gave them placeholder names such as `v00`. The compiler then filled the class table (`??_7`) of the row's object with functions of the base class or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong functions.

**Change.** The class declares its virtual functions as FableWin.pdb's class record has them (one PDB; order, access and names), or it takes its base class from the shared header. Declarations only: no row gets a function body.

- **Base class.** 60 rows take `engine/CTCBase.h` in place of a local `CTCBase` (switch `FABLE_RETAIL_CTCBASE`, which gives the class with its 28 virtual functions).
- `engine/CTCTrapBase.h` is included in 0x00787DBC.
- `engine/ETCInterfaceType.h` is included in 0x00787DBC.
- Switch `FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS` in 0x00562EC0 0x006259E0: declares `AddToGlobalTCs` 0x00686ED0 (both PDBs), which these two rows call.
- Switch `FABLE_RETAIL_CTCTRAPBASE` in 0x00787DBC: the base class of the row, with its virtual functions.
- Switch `FABLE_RETAIL_CTCWIFE_MARRY` in 0x00562EC0 0x006259E0: an older switch of the same header, already there, that gates the block with the same declaration.
- Switch `FABLE_RETAIL_DEF_CLASS_BASE` in 0x00787DBC: needed by `engine/CTCTrapBase.h`.
- **`#pragma optimize("", on)` at the end of 8 rows** (0x004D7D7E 0x004D7DE2 0x004D7FF6 0x004D8FDD 0x004DEFA7 0x004E0CDF 0x004E769F 0x0078918D). These rows are compiled for size by a pragma at their top, and so was their copy of the deleting destructor of `CIntelligentPointer<T>`, a template. Fable.exe has it at the project's setting. The compiler makes template functions at the end of the file, so this line gives the copy the right setting and leaves the row's own function alone. The used copies equal 0x004A9710 or 0x0048A4F0 now.

**Effect, measured on the objects before and after** (every section except debug data)

- Class tables: 2010 slots in 106 rows name another function than before.
- The rows' own functions: no difference in any row.
- A name inside a copy changed: `??0CTCLightningNode@@QAE@PAVCThing@@@Z` in 0x004E769F.
- A name inside a copy changed: `??0CTCMapwho@@QAE@PAVCThing@@@Z` in 0x0071A810.
- Bytes of a copy changed: `??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z` in 0x004D7DE2 0x004D7FF6 0x004E0CDF 0x004E769F.
- Bytes of a copy changed: `??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z` in 0x004D7D7E 0x004D8FDD 0x004DEFA7 0x004E769F 0x0078918D.
- Bytes of a copy changed: `??_GCTCAISummon@@UAEPAXI@Z` in 0x004DF2D4.
- Bytes of a copy changed: `??_GCTCCarrying@@UAEPAXI@Z` in 0x004E748A.
- Bytes of a copy changed: `??_GCTCCreatureItemLevitationBase@@UAEPAXI@Z` in 0x004DE6B6.
- Bytes of a copy changed: `??_GCTCCreatureNavigation@@UAEPAXI@Z` in 0x006CC170.
- Bytes of a copy changed: `??_GCTCFireheartMinigame@@UAEPAXI@Z` in 0x007E7640.
- Bytes of a copy changed: `??_GCTCHeroCentreDoorMarker@@UAEPAXI@Z` in 0x0077F570.
- Bytes of a copy changed: `??_GCTCInfoDisplay@@UAEPAXI@Z` in 0x007E1AC0.
- Bytes of a copy changed: `??_GCTCKraken@@UAEPAXI@Z` in 0x004DEFA7.
- Bytes of a copy changed: `??_GCTCMultiArrow@@UAEPAXI@Z` in 0x007CC7D0.
- Bytes of a copy changed: `??_GCTCPreCalculatedNavigationRoute@@UAEPAXI@Z` in 0x004E0CDF.
- Bytes of a copy changed: `??_GCTCRotate@@UAEPAXI@Z` in 0x004D2B2A.
- Bytes of a copy changed: `??_GCTCTrapBase@@UAEPAXI@Z` in 0x0078918D.
- Bytes of a copy changed: `??_GCTCWaterWader@@UAEPAXI@Z` in 0x007B5B40.
- Bytes of a copy changed: `?deallocate@?$allocator@V?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@@std@@QAEXPAV?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@I@Z` in 0x004E769F.
- Left the objects: `??0CTCFineDialogue@@QAE@XZ` (0x007E2D70); `??1CTCCreatureGenerator@@UAE@XZ` (0x0074AA00); `??1CTCKraken@@UAE@XZ` (0x004DEFA7); `?MakeOne_007e2d70@@YAPAXXZ` (0x007E2D70).
- Came into the objects: `??0CTCFineDialogue@@QAE@AAVCThing@@@Z` (0x007E2D70); `??_GCTCAmbientBird@@UAEPAXI@Z` (0x004D5EFB); `??_GCTCBoastingPosition@@UAEPAXI@Z` (0x00781DA0); `??_GCTCBob@@UAEPAXI@Z` (0x00787750); `??_GCTCForcePushed@@UAEPAXI@Z` (0x00798570); `??_GCTCOpinionSource@@UAEPAXI@Z` (0x00771360); `??_GCTCQuickAccessMenu@@UAEPAXI@Z` (0x006259E0); `??_GCTCTeleporter@@UAEPAXI@Z` (0x007DFEE0); `??_GCTCTurncoat@@UAEPAXI@Z` (0x007C78C0); `?MakeOne_007e2d70@@YAPAXAAVCThing@@@Z` (0x007E2D70).

**Tables before and after.** "wrong" = the slot names a function that stands at another address. "unnamed" = the name in the slot belongs to no landed row. After the kit no slot is wrong and no table is short or long. The table 0x0126A3A4 `CTCObjectAugmentations` has 28 slots; the words behind it in Fable.exe are text, not functions. The one unnamed slot that is left in most tables is slot 0: our object names the deleting destructor there with its real name (`??_G`), and the landed row at the address of Fable.exe still has a made-up name. Those rows are renamed in later kits; the table is then right without another edit.

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x0123986C `NGraphicAppearance::CTCGraphicAppearance` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004C00E0 |
| 0x0123A024 `CTCRotate` | 28 | 28 slots, 4 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D2B2A |
| 0x0123AB9C `CTCCupboard` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D369B |
| 0x0123B6C4 `CTCBlacksmiths` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D40BF |
| 0x0123B83C `CTCGift` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D416D |
| 0x0123BBAC `CTCActivationTrigger` | 31 | 1 slot, 1 unnamed | 31 slots, 1 unnamed | 0x004D43B9 |
| 0x0123BDCC `CTCCreatureHive` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D45C7 |
| 0x0123C1C4 `CTCMoneyReceiver` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D49DD |
| 0x0123C5AC `CTCCombatLeader` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D4EEF |
| 0x0123CA14 `CTCTavernJug` | 28 | 28 slots, 3 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D51C8 |
| 0x0123D224 `CTCGeneratesExperienceOnKilling` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D5769 |
| 0x0123D664 `CTCTavernGameMaster` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D5B2C |
| 0x0123DC0C `CTCAmbientBird` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D5EFB |
| 0x0123DD94 `CTCSleep` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D60E5 |
| 0x0123E16C `CTCDestroyThingOnActionFinish` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D6379 |
| 0x0123E20C `CTCDestroyThingOnSpecialAbilityFinish` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D63BA |
| 0x0123E28C `CTCObstacle` | 28 | 2 slots, 2 unnamed | 28 slots, 1 unnamed | 0x004D95EB |
| 0x0123E464 `CTCFireRangedWeaponOnLeavingStateGroup` | 29 | 1 slot, 1 unnamed | 29 slots, 1 unnamed | 0x004D656F |
| 0x0123E764 `CTCAbsorbHits` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D6760 |
| 0x0123EA5C `CTCExclusiveUse` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D7D7E |
| 0x0123EAD4 `CTCCreatedEntity` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D7DE2 |
| 0x0123EBC4 `CTCGeneratedCreature` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D7FF6 |
| 0x0123ED54 `CTCSinglePersonOccupiable` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D8896 |
| 0x0123EDCC `CTCTavernTankard` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x004D8B3C |
| 0x0123EE44 `CTCGossip` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D8C27 |
| 0x0123EEBC `CTCGamePlayer` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004D8FDD |
| 0x0124156C `CTCCreatureItemLevitationBase` | 32 | 28 slots, 3 wrong, 1 unnamed | 32 slots, 1 unnamed | 0x004DE6B6 |
| 0x01241B94 `CTCKraken` | 28 | 29 slots, 7 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004DEFA7 |
| 0x01241C8C `CTCAISummon` | 28 | 28 slots, 5 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004DF2D4 |
| 0x01242444 `CTCPreCalculatedNavigationRoute` | 28 | 28 slots, 5 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004E0CDF |
| 0x0124337C `CTCLightningNode` | 28 | 2 slots, 2 unnamed | 28 slots, 1 unnamed | 0x004E769F |
| 0x012433F4 `CTCCarrying` | 28 | 28 slots, 7 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x004E748A |
| 0x0124DB34 `CTCHeroOnlineScoreboard` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x00562EC0 0x00562FF0 |
| 0x0124DCFC `CTCBoastUI` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x0056AC80 |
| 0x01258B74 `CTCQuickAccessMenu` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x006259E0 0x00625A20 |
| 0x0125A9AC `CTCVillage` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x0065B598 |
| 0x0125EC24 `CTCCreatureNavigation` | 28 | 29 slots, 8 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x006CC170 0x006CC1E0 |
| 0x0125ED5C `CTCWife` | 28 | 3 slots, 3 unnamed | 28 slots, 1 unnamed | 0x006CF1D0 |
| 0x01265A3C `CTCMapwho` | 28 | 1 slot | right | 0x0071A810 |
| 0x0126679C `CTCActionUseBuyOrSteal` | 32 | 2 slots, 1 wrong, 1 unnamed | right | 0x0072A730 |
| 0x0126683C `CTCSpecialAbilities` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x0072C6E0 |
| 0x01266A7C `CTCActionUseBuyHouse` | 32 | 1 slot | right | 0x0072F040 |
| 0x01266E84 `CTCJackPillar` | 28 | 28 slots, 3 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007315F0 |
| 0x0126724C `CTCCombat` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x00735340 |
| 0x01268854 `CTCCreatureModeManager` | 28 | 28 slots, 6 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x0073AEA0 |
| 0x012689EC `CTCStealth` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x00747820 |
| 0x01268A74 `CTCNoise` | 28 | 28 slots, 3 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x00749A70 |
| 0x01268C24 `CTCCreatureGenerator` | 28 | 28 slots, 8 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x0074AA00 |
| 0x012695F4 `CTCDiscovery` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007509A0 |
| 0x0126A3A4 `CTCObjectAugmentations` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007676A0 |
| 0x0126A534 `CTCBandit` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x0076D930 |
| 0x0126A724 `CTCThingUIDDummyForSerialisation` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x00771140 |
| 0x0126A79C `CTCDriverBase` | 30 | 28 slots, 2 wrong, 1 unnamed | 30 slots, 1 unnamed | 0x00771200 |
| 0x0126A81C `CTCOpinionSource` | 28 | 1 slot, 1 unnamed | right | 0x00771360 0x00771A90 |
| 0x0126A89C `CTCHeroPodium` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x00771F30 |
| 0x0126B044 `CTCHeroCentreDoorMarker` | 28 | 28 slots, 7 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x0077F570 |
| 0x0126B24C `CTCBoastingPosition` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x00781DA0 |
| 0x0126B6F4 `CTCSkeletalMorph` | 28 | 2 slots, 1 wrong, 1 unnamed | right | 0x007874C0 |
| 0x0126B76C `CTCBob` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x00787750 |
| 0x0126B7FC `CTCTrapBase` | 32 | 28 slots, 6 wrong, 1 unnamed | 32 slots, 1 unnamed | 0x0078918D |
| 0x0126B884 `CTCMeleeTrap` | 32 | 1 slot, 1 unnamed | 32 slots, 1 unnamed | 0x00787DBC |
| 0x0126BB94 `CTCBerserk` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x0078C080 |
| 0x0126BFDC `CTCUnholyPower` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x00794AC0 |
| 0x0126C09C `CTCForcePushed` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x00798570 0x00798620 |
| 0x0126C2B4 `CTCSummonSpell` | 28 | 2 slots, 1 wrong, 1 unnamed | right | 0x0079BDF0 |
| 0x0126C724 `CTCWillLightning` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007A07F0 |
| 0x0126C824 `CTCWillEnflame` | 28 | 2 slots, 1 wrong, 1 unnamed | right | 0x007A50F0 |
| 0x0126CBFC `CTCBattleCharge` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007A73F0 |
| 0x0126CF2C `CTCAssassinRush` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007A9D60 |
| 0x0126D07C `CTCAIScratchpad` | 28 | 28 slots, 1 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007ADAA0 |
| 0x0126D494 `CTCBoss` | 28 | 28 slots, 3 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007AEFD0 0x007AFF70 |
| 0x0126D95C `CTCWaterWader` | 28 | 28 slots, 4 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007B5B40 |
| 0x0126DD24 `CTCTavern` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007BABC0 |
| 0x0126DD9C `CTCTrespassable` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007BAD20 |
| 0x0126E36C `CTCHealLife` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007C3F10 |
| 0x0126E494 `CTCGhostSword` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007C5660 |
| 0x0126E5C4 `CTCTurncoatSpell` | 28 | 1 slot | right | 0x007C66F0 |
| 0x0126E6F4 `CTCTurncoat` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007C78C0 0x007C7960 |
| 0x0126E7A4 `CTCHitOnCollision` | 28 | 1 slot | right | 0x007C8560 |
| 0x0126E964 `CTCFireballSpell` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007C8760 |
| 0x0126EBFC `CTCHeroReceiveItems` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007CA8E0 |
| 0x0126ED04 `CTCGold` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007CBDA0 |
| 0x0126ED7C `CTCMultiArrow` | 28 | 28 slots, 6 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007CBF60 0x007CC7D0 |
| 0x0126EE0C `CTCMultiStrike` | 28 | 1 slot | right | 0x007CCA90 |
| 0x0126EFBC `CTCBurntEffect` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007CDC20 |
| 0x0126F13C `CTCCreatureTintEffect` | 28 | 28 slots, 1 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007CF0B0 |
| 0x0126FDA4 `CTCTeleporter` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007DFE20 0x007DFEE0 |
| 0x0126FEB4 `CTCEffectOnDie` | 28 | 2 slots, 1 wrong, 1 unnamed | right | 0x007E0B90 |
| 0x01270044 `CTCInfoDisplay` | 28 | 28 slots, 6 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007E1AC0 |
| 0x01270104 `CTCFishingRod` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007E2450 0x007E24D0 |
| 0x012701FC `CTCElectrocuteOnTouch` | 28 | 28 slots, 2 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007E25E0 |
| 0x01270274 `CTCFineDialogue` | 28 | 1 slot | right | 0x007E2760 0x007E2D70 |
| 0x01270394 `CTCCameraCollision` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007E3370 |
| 0x012707B4 `CTCOracleMinigame` | 28 | 1 slot, 1 unnamed | 28 slots, 1 unnamed | 0x007E5F00 |
| 0x012709CC `CTCFireheartMinigame` | 28 | 28 slots, 5 wrong, 1 unnamed | 28 slots, 1 unnamed | 0x007E7640 |

8 more tables have every slot right, as at HEAD.

## 2. Evidence

- Every slot of every class table was read from Fable.exe by gate step 6, on the finished objects: STEP6.
- Names: FableWin.pdb's class records (one PDB); A's proof per row stands in RS2 `PROVEN.tsv`.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE.
- Two tests change, 0x007E2760 and 0x007874C0. The class table in the row's object refers to every virtual function of the class now, so the test has to supply them to link. What the two tests check is the same.

## 3. Counts by list entry

- `ROWS_TABLES_B.tsv`: 106 of its 1,132 rows.
- RS2 `SLOTS.tsv` (4,981 wrong slots): 170 belong to these objects, 170 are closed.
- Tracker: no predicted move (`EXPECTED_MOVES.tsv`).

## 4. Not checked, and left out

- 0x007710A0 was in the plan and is left out: it goes to C_SIG_1 (builder CB4), which gives it a text without the local class.
- 0x006DDB80 was in the plan and is left out: its table 0x0125FC54 is judged with the other rows that hold it (0x006DDAE0, 0x006DFB40).
- Three deleting destructors (`??_G`) in the kit's objects call a destructor under its real name, and the landed row at that address has another name: `CTCCarrying` in 0x004E748A (0x004E74F8), `CTCCreatureGenerator` in 0x0074AA00 (0x0074AB00), `CTCKraken` in 0x004DEFA7 (0x004E1437). All three are better than at HEAD: there the copy in 0x004E748A called the destructor of the base class, and the objects of 0x0074AA00 and 0x004DEFA7 held a destructor of their own that Fable.exe does not have. The three destructors get their real names in a later kit with the deleting destructors of these classes; the first two have to be written on their real classes for that.
- The rows keep a local class. Where `engine/` has a header for it, the header kits of ED3's list come later.
- The order of functions in a linked image.

## Landing
- Queue subject: `land: class tables of 106 component rows (C_CTCTAB_1)`
- Body: `The local classes of these rows left out virtual functions, so 2010 slots of their class tables named a base class function or a placeholder. They are declared as FableWin.pdb has them, and the base class comes from the shared header where the row had one of its own. No own function changes its bytes; every table was read against Fable.exe.`
