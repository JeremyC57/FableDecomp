# C_SCRIPTCTOR_1: the class tables of the script classes and script entities are whole in 61 rows of their constructors and destructors

Account C kit, made on C's second machine, from the list of wrong class tables (group SCRIPT, 2026-12-27). 61 rows with a new text and one row, 0x00D005C0, that includes the changed file of 0x00CFAD30 (its text stays, its object changes with the file): 62 rows. 9 shared headers (each one switch, off by default), one home changes from strong to pick-any, no own function with a new name, no compiler flag change. Built with `respell_batch.py prep / build` at 90bb69a936, gated at c72fa86061. Seven calls or data references in five rows get the real name of what they mean (table in section 2). No own function changes a byte.

**On top: what needs reading**

- **One home changes from strong to pick-any: 0x00CD4490 `??0CCounter@@QAE@XZ`** (HOME_CHANGE.tsv; its line stands in `home_change.py`). Proof in section 2.
- **32 rows are thin.** They include the file of the constructor row that belongs to the same source file of the game, and have no code of their own. Both files then define the same strong constructor. The pairs stand in section 1.
- **Three constructor rows lose a wrong copy that is in use** (0x00DE0320, 0x00E5D140, 0x00E62830): their copy of the script's destructor called `~CTimer`, or used a stand-in vector or map, where Fable.exe has the code expanded.

## 1. What changes, and why

**Problem.** VC7.1 marks a class table as pick-any: a link may take the table of any object that has it. These rows modelled the class with one virtual function, or with an invented base class. If the link takes such a table, every later virtual call lands behind its end.

**Cure.** The rows use the shared class headers now, which declare all virtual functions in the order of Fable.exe's table.

**Headers.** Each gets one switch, off by default, with the row and the PDBs in its comment: `CGameflowScript`, `CQ_OakValeBanditRaidScript`, `CQ_UndeadRisingScript`, `CQ_AwakeningTheOracleScript` (constructor, with `Alloc` or `OnPersist` where the table or the source file needs it), `CQ_HeroSoulsGuildmasterScript`, `CV_ArcheryCompetitionScript` (missing virtual functions), `CV_TalentlessBardScript` (two members with their type), `CV_MurderTwistFinalScript`, `CV_TravellingHeroesScript` (constructor of one entity each).

**Class tables of the list** (slots written before, of the slots in Fable.exe)

| Table | Class name before | Slots | Rows of this kit | List line |
|---|---|---|---|---|
| 0x012C3224 | `CVtable_012c3224` | 1 of 7 | 0x00DEF6A0 0x00EB2000 | closed |
| 0x012F3494 | `CTB_Bard@CV_TalentlessBardScript` | 1 of 7 | 0x00ED7D50 0x00ED7DB0 | closed |
| 0x01238C8C | `CScriptThingConstructorView` | 1 of 79 | 0x00ED76E0 | closed |
| 0x012C3224 | `CEntityScriptBase` | 1 of 7 | 0x00CDFEB0 0x00D2D7B0 0x00DC3DF0 0x00E01670 0x00E5DDE0 0x00E83920 0x00ED7D50 0x00EE02C0 | closed |
| 0x012C3FA4 | `CGameflowScript` | 1,2 of 5 | 0x00CE6CB0 0x00CEF950 | closed |
| 0x012D9E18 | `CQ_OakValeBanditRaidScript` | 1 of 5 | 0x00DBF190 0x00DC24E0 | closed |
| 0x012F3428 | `CV_TalentlessBardScript` | 1 of 5 | 0x00ED76E0 0x00EDACF0 | closed |
| 0x012F46B8 | `CV_TourGuideScript` | 1 of 5 | 0x00EE41F0 0x00EE6C30 | closed |
| 0x012C3434 | `CEndGameBarrier@CPersonalScript_GlobalThingsScript` | 1 of 7 | 0x00CDFEB0 | closed |
| 0x012C6C10 | `CLadyGreyWifeManagerScript` | 1 of 5 | 0x00CF91F0 | closed |
| 0x012C7798 | `CQ_ArenaScript` | 1 of 5 | 0x00CFAC20 | closed |
| 0x012C78B0 | `CQ_AwakeningTheOracleScript` | 1 of 5 | 0x00CFAD30 | closed |
| 0x012CC48C | `CPermanentBarrier@CQ_EndGameFocalSitesScript` | 1 of 7 | 0x00D2D7B0 | closed |
| 0x012CCB90 | `CQ_FireHeartScript` | 1 of 5 | 0x00D3AFF0 | closed |
| 0x012D260C | `CQ_HangingTreeGoodScript` | 1 of 5 | 0x00D782C0 | closed |
| 0x012D29B8 | `CHTG_Executioner@CQ_HangingTreeGoodScript` | 7 of 7 | 0x00D73220 | closed |
| 0x012D4804 | `CQ_HeroSoulsGuildmasterScript` | 1 of 5 | 0x00D84B50 | closed |
| 0x012D6C60 | `CQ_MinionCampScript` | 1 of 5 | 0x00DA2F70 | closed |
| 0x012D7A28 | `CQ_NewOakValeIntroScript` | 1 of 5 | 0x00DBEFA0 | closed |
| 0x012DA494 | `CSecretPassageSkeleton@CQ_OpeningGraveyardSecretPassageScript` | 1 of 7 | 0x00DC3DF0 | closed |
| 0x012DCE70 | `CQ_RansomVictimScript` | 1 of 5 | 0x00DEBC90 | closed |
| 0x012DDF3C | `CSP_UndeadTrigger@CQ_SecretPassageScript` | 1 of 7 | 0x00DEF6A0 | closed |
| 0x012DF424 | `CDarkwoodTrader@CQ_TraderEscortScript` | 1 of 7 | 0x00E01670 | closed |
| 0x012DFD3C | `CQ_UndeadRisingScript` | 2 of 5 | 0x00E0AFE0 | closed |
| 0x012E0F54 | `CQ_WizardBattleScript` | 1 of 5 | 0x00E1DA20 | closed |
| 0x012E22C8 | `CQS_ScytheInfoScript` | 1 of 5 | 0x00E299F0 | closed |
| 0x012E2EE4 | `CV_ArcheryCompetitionScript` | 5 of 5 | 0x00E32350 | closed |
| 0x012E38B0 | `CV_BordelloScript` | 1 of 5 | 0x00E46A30 | closed |
| 0x012E4A9C | `CV_BanditCampPathScript` | 1 of 5 | 0x00E477D0 | closed |
| 0x012E5EFC | `CV_BookCollectingScript` | 5 of 5 | 0x00E57AA0 | closed |
| 0x012E6E4C | `CV_BodyGuardScript` | 1 of 5 | 0x00E62760 | closed |
| 0x012E701C | `CBodyGuard@CV_BodyGuardScript` | 1 of 7 | 0x00E5DDE0 | closed |
| 0x012E70C8 | `CHenchmanComment@CV_BodyGuardScript` | 7 of 7 | 0x00E5F240 | closed |
| 0x012E70E4 | `CHenchmanRegionEntranceComment@CV_BodyGuardScript` | 7 of 7 | 0x00E5F640 | closed |
| 0x012E7100 | `CHenchmanRegionExitComment@CV_BodyGuardScript` | 7 of 7 | 0x00E5F880 | closed |
| 0x012E7318 | `CV_ChickenKickingScript` | 1 of 5 | 0x00E68E90 | closed |
| 0x012E96CC | `CV_ExposeMayorScript` | 1 of 5 | 0x00E7B2C0 | closed |
| 0x012EAF14 | `CV_FisticuffsClubScript` | 1 of 5 | 0x00E8B730 | closed |
| 0x012EB0F8 | `CFisticuffsMember@CV_FisticuffsClubScript` | 1 of 7 | 0x00E83920 | closed |
| 0x012EF978 | `CV_MurderTwistFinalScript` | 1 of 5 | 0x00EB6A90 | closed |
| 0x012EFEE8 | `CMurderTwistSheriffGuard@CV_MurderTwistFinalScript` | 1 of 7 | 0x00EB2000 | closed |
| 0x012F301C | `CV_SwordInTheStoneScript` | 1 of 5 | 0x00ED7620 | closed |
| 0x012F407C | `CV_TravellingHeroesScript` | 1 of 5 | 0x00EE40D0 | closed |
| 0x012F42B0 | `CTH_SnowTroll@CV_TravellingHeroesScript` | 1 of 7 | 0x00EE02C0 | closed |
| 0x012F53C0 | `CCS_OakValeRevisitedScript` | 1 of 5 | 0x00EE8C10 | closed |

**Thin rows** (row : host)

0x00D005E0 : 0x00CFAD30, 0x00DC3EA0 : 0x00DC3DF0, 0x00E016F0 : 0x00E01670, 0x00E01710 : 0x00E01670, 0x00E0E760 : 0x00E0AFE0, 0x00E2AB30 : 0x00E299F0, 0x00E839F0 : 0x00E83920, 0x00EE6C50 : 0x00EE41F0, 0x00CEF950 : 0x00CE6CB0, 0x00CF91F0 : 0x00CF88C0, 0x00CFAC20 : 0x00CFA660, 0x00D3AFF0 : 0x00D34470, 0x00D782C0 : 0x00D6EF20, 0x00DA2F70 : 0x00D9E210, 0x00DBEFA0 : 0x00DAAC00, 0x00DC24E0 : 0x00DBF190, 0x00DEBC90 : 0x00DE0320, 0x00E1DA20 : 0x00E1A800, 0x00E46A30 : 0x00E398F0, 0x00E477D0 : 0x00E46BD0, 0x00E57AA0 : 0x00E54310, 0x00E62760 : 0x00E5D140, 0x00E68E90 : 0x00E68EB0, 0x00E7B2C0 : 0x00E755F0, 0x00E8B730 : 0x00E81F60, 0x00EB6A90 : 0x00EAE910, 0x00ED7620 : 0x00ED4AA0, 0x00ED7DB0 : 0x00ED7D50, 0x00EDACF0 : 0x00ED76E0, 0x00EE40D0 : 0x00EDEBA0, 0x00EE6C30 : 0x00EE41F0, 0x00EE8C10 : 0x00EE8100.

**Sixteen pairs of a thin row and a strong host outside the kit.** Both files compile the same strong constructor:

| Thin row | Host | Constructor |
|---|---|---|
| 0x00CF91F0 | 0x00CF88C0 | `??0CLadyGreyWifeManagerScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00CFAC20 | 0x00CFA660 | `??0CQ_ArenaScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00D3AFF0 | 0x00D34470 | `??0CQ_FireHeartScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00D782C0 | 0x00D6EF20 | `??0CQ_HangingTreeGoodScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00DA2F70 | 0x00D9E210 | `??0CQ_MinionCampScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00DBEFA0 | 0x00DAAC00 | `??0CQ_NewOakValeIntroScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00E1DA20 | 0x00E1A800 | `??0CQ_WizardBattleScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00E46A30 | 0x00E398F0 | `??0CV_BordelloScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00E477D0 | 0x00E46BD0 | `??0CV_BanditCampPathScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00E57AA0 | 0x00E54310 | `??0CV_BookCollectingScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00E7B2C0 | 0x00E755F0 | `??0CV_ExposeMayorScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00E8B730 | 0x00E81F60 | `??0CV_FisticuffsClubScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00EB6A90 | 0x00EAE910 | `??0CV_MurderTwistFinalScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00ED7620 | 0x00ED4AA0 | `??0CV_SwordInTheStoneScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00EE40D0 | 0x00EDEBA0 | `??0CV_TravellingHeroesScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |
| 0x00EE8C10 | 0x00EE8100 | `??0CCS_OakValeRevisitedScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` |

Each is harmless for the same reason: the only code line of the thin row is the include of its host's file, so both are one unit and the link takes one object for them, the host's (`strongdef_check.py` and `order_link.py` read it so; each pair has its line in OPTION_S.tsv). Fifteen of these rows define the constructor strongly at HEAD already. New is 0x00D3AFF0 with 0x00D34470. The seventeenth host outside the kit, 0x00E68EB0 of 0x00E68E90, brings no second constructor.

**Eight of the thin rows are outside the list** (0x00D005E0 0x00DC3EA0 0x00E016F0 0x00E01710 0x00E0E760 0x00E2AB30 0x00E839F0 0x00EE6C50): they defined a constructor of this kit a second time under the same name.

**0x00D907B0 and 0x00D90B30** read the game interface under its real name `pDSTGame` where they had a stand-in global. This makes their copy of `CCounter::CCounter` equal to the home.

## 2. Evidence

- Slots and lengths were read from Fable.exe by a reader of the builder's and by the table check of the gate on the trial objects.
- Names: `RegisterMain`, `OnPersist`, all `Alloc` functions and the constructor of `CQ_AwakeningTheOracleScript` stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The constructors of `CGameflowScript`, `CQ_OakValeBanditRaidScript`, `CQ_UndeadRisingScript`, `CMurderTwistSheriffGuard` and `CTH_SnowTroll` stand in FableWin.pdb and Ego_d.pdb only.
- **0x00CD4490 is written inside the class.** The type records of all three PDBs list it as written, not as made by the compiler. In FableWin.pdb the function stands once, in `register_scripts.obj`, as number 2190, directly behind its first user, among the functions of `CQ_HobbeCaveScript`. `CCounter::GetCounter` stands at 6520 behind its own first user, and `operator<=`, `operator>=` and `operator<`, which the type records list as written, stand in no object because nothing uses them. Only functions written inside the class behave like that. Fable.exe never calls 0x00CD4490 and stores its address nowhere. It has the same code (load `pDSTGame`, call slot +0xA34, store the result) expanded at 0x00E5D15E in 0x00E5D140, 0x00D90316 in 0x00D90290, 0x00D90874 in 0x00D907B0, 0x00D90C61 in 0x00D90B30 and 0x00EFCD3A in 0x00EFCC50 and 0x00E5F408 in 0x00E5F2B0: six places. At HEAD five landed objects outside the home hold a pick-any copy against the strong home, which stops a link; the change cures that.
- Used copies that differ from Fable.exe, new against HEAD: none. Retired names, local class models that are new, definitions without a home that clash: 0 each. Strong-definition check on the 61 objects: 0 clashes, 0 different copies outside the kit.
- The nine headers with their switches off: every row that reads them preprocesses to the same text as at HEAD (0 rows differ for each header).
- Local stand-in tables that disappear stand in VT_GONE.tsv, each with the row that writes the real table whole.
- Calls and data targets of all functions in the 62 objects, compared with the names of their homes: 456 functions, one difference of names, bytes equal. The deleting destructor of `CSecretPassageSkeleton` in 0x00DC3DF0 and 0x00DC3EA0 (there as at HEAD) calls 0x00401400 by its real name `??_I@YGXPAXIHP6EX0@Z@Z` (the array destructor helper of the compiler); the home is landed as `?VectorDestructorIterator@@YGXPAXIHP6IX0@Z@Z`. The home is on the list for a later name kit.
- The destructors in the eight thin rows outside the list were pick-any before and still are.

| Row | Stand-in name before | Real name | Address |
|---|---|---|---|
| 0x00D907B0 | `?g_pGameScriptInterface@@3PAUGameCalls@@A` | `?pDSTGame@@3PAVCGameScriptInterfaceBase@@A` | 0x0143E8F8 |
| 0x00D90B30 | `?g_pGameScriptInterface@@3PAUGameCalls@@A` | `?pDSTGame@@3PAVCGameScriptInterfaceBase@@A` | 0x0143E8F8 |
| 0x00DEF6A0 | `??_7CVtable_012c3224@@6B@` | `??_7CEntityScriptBase@@6B@` | 0x012C3224 |
| 0x00EB2000 | `??_7CVtable_012c3224@@6B@` | `??_7CEntityScriptBase@@6B@` | 0x012C3224 |
| 0x00ED76E0 | `??0CScriptBaseNative@@QAE@XZ` | `??0CScriptBase@@QAE@XZ` | 0x00CB8110 |
| 0x00ED76E0 | `??_7CScriptThingConstructorView@@6B@` | `??_7CScriptThing@@6B@` | 0x01238C8C |
| 0x00ED76E0 | `?g_pGameScriptInterface@@3PAVCGameScriptInterface@@A` | `?pDSTGame@@3PAVCGameScriptInterfaceBase@@A` | 0x0143E8F8 |

- On the built objects of all 62 rows: tables right in 60 rows, better than HEAD in two (0x00D907B0, 0x00D90B30). `READ ALL` of the copy reader: 61 rows, all that have a text in this kit; 0x00D005C0 has none. The clash list holds exactly the sixteen pairs of section 1. The link of HEAD's objects of these rows prints 20 lines of errors about symbols defined twice; the link of the new objects prints none.

## 3. Counts by list entry

- 45 lines of the list closed, 0 lines lose rows and stay open for the others.

## 4. Not checked, and left out

- (Correction, 2026-12-27, after the landing: OPTION_S.tsv has 33 thin rows, not 32; 17 of them have a host without a new test, 16 one with a new test, not 15. The count of "31 models" in the next line was not made again. The kit's files are right: 29 new tests, 62 rows.)
- Tests: 29 are new and run the row's own function from the row's object; the other 32 are the landed tests of the 32 thin rows. Of these 32, one (0x00DC3EA0) runs the row's own object and 31 are models.
- **17 thin rows have a host outside the kit and no test on their own object**: 0x00CF91F0 0x00CFAC20 0x00D3AFF0 0x00D782C0 0x00DA2F70 0x00DBEFA0 0x00E1DA20 0x00E46A30 0x00E477D0 0x00E57AA0 0x00E68E90 0x00E7B2C0 0x00E8B730 0x00EB6A90 0x00ED7620 0x00EE40D0 0x00EE8C10. Only the byte comparison covers them. The other 15 have a host with a new test.
- A new constructor test compares the calls in their order, every word of the object (written, or left alone), each function of the class table, the destructor behind slot 0 with and without freeing the memory, and `Alloc` where the row has it. The expected values were taken from a run of the row and then read against the class layout. The tests of 0x00D907B0 and 0x00D90B30 run `Main` on a frame clock.
- 0x00D907B0 and 0x00D90B30 still write a wrong table for `CScriptThing` 0x01238C8C (stand-in class `CScriptThingInline`, 1 of 79 slots), as at HEAD. Open work.
- The rows 0x00D907B0 and 0x00D90B30 still spell their function `?Main@CJamesCommentMarker@@QAEXXZ` and `?Main@CJamesCommentMarkerAdv@@QAEXXZ`, as at HEAD, while all three PDBs have `?Main@CJamesCommentMarker@CQ_HobbeCaveScript@NScript@@EAEXXZ` and `?Main@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ` (nested class, private virtual). Open work for a later name kit, together with their `CScriptThing` table.
- Left out: 0x00D9FEB0 and 0x00E7F1F0. Their constructor rows 0x00D9E930 and 0x00E7EF70 carry a wrong copy, in use, of the deleting destructor of the script handle class (0x007E7520, 26 of 81 bytes differ); a thin row would bring it into a second object.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 2 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 0 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 2.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 2: 0x00D907B0 0x00D90B30 | none |

## Landing
- Queue subject: `land: whole class tables in 62 script constructor and destructor rows (C_SCRIPTCTOR_1)`
- Body: `The class tables of these scripts and script entities had one virtual function or an invented base class. The rows use the shared class headers now; 32 rows take the file of their constructor.`
