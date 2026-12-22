# NE3_VIRT_1: 37 script methods take the virtual spelling their class tables use

37 rows, 38 tracker moves: 1 split_unknown -> agree_std, 37 agree_unverified -> agree_pdb (0 descriptive lines, 0 placement lines).

**Problem.** The rows spelt these methods public and non-virtual. Retail stores each of them in a class table, and both PDBs spell them virtual, public (`UAE`) or private (`EAE`). A class table that uses the PDB spelling did not resolve at the link.

**Names.** From the reviewed research list NR6 (link_first/agents/NR/NR6), checked again for each row.
- Two sources per row: the PDB symbol, and the class table that the class's own constructor (or its Alloc) stores, read from the retail bytes. Each row's Identity line names the table, the slot and the storing function.
- The script classes are built without type records, so the table is tied to its class by the constructor, not by RTTI.
- Slots: Init is slot 3 in 14 rows and slot 2 in 2, Main slot 1 in 15 and slot 2 in 1, OnPredicateFail slot 5 (4 rows), OnInterrupted slot 6 (1 row).

- Rows outside the kit that settle, because the kit respells their last wrong caller; their own names were right already: 0x00CD3152.

**Edit.** Only the class model of each row changes: 0x00DCF920 also takes std::vector<CScriptThing> for its list, so 0x00CD3152 erase loses its last wrong caller. The padding at +0 becomes the class table pointer and the method is declared `virtual` with the PDB's access. The function bytes do not change. No header changes.

**Tests.** All 37 landed tests are unchanged and pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00CDBA10 | proven | `?Init@CQ_SunnyvaleMasterData@NScript@@UAEXXZ` | slot 2 of the class table 0x012C2748, which the class's own constructor 0x00CDB9E0 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00CDF620 | proven | `?Main@CHERO_GUILD_TELEPORT_MARKER@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ` | Ego_r.pdb ?Main@CHERO_GUILD_TELEPORT_MARKER@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ. |
| 0x00D006D0 | proven | `?Init@CQ_BanditCampScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012C8300, which the class's own constructor 0x00D006A0 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00D03610 | proven | `?Init@CQ_BanditCampBossBattleScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012C88E0, which the class's own constructor 0x00D035E0 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00D12D00 | proven | `?Init@CQ_BountyHuntScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012C9E68, which the class's own constructor 0x00D12CB0 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00D1CC40 | proven | `?Init@CQ_BreakSiegeScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012CAB18, which the class's own constructor 0x00D1CC10 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00D50C60 | proven | `?Main@CTheRealGuildmaster@CQ_GuildTrainingDepartureScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012CF6C4, which the class's own Alloc 0x00D509D0 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00D7DD80 | proven | `?Main@CSummonerToKill@CQ_HeroSoulsArenaScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012D3C6C, which the class's own Alloc 0x00D7DC90 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00D80CC0 | proven | `?Init@CQ_HeroSoulsBriarScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012D41BC, which the class's own constructor 0x00D80C30 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00D83470 | proven | `?Init@CQ_HeroSoulsMotherScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012D45F0, which the class's own constructor 0x00D83400 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00D83DC0 | proven | `?Main@CSummonerToKill@CQ_HeroSoulsMotherScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012D4760, which the class's own Alloc 0x00D83CF0 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00D87B20 | proven | `?Init@CQ_HeroSoulsNostroScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012D4D2C, which the class's own constructor 0x00D87AE0 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00D88540 | proven | `?Main@CSummonerToKill@CQ_HeroSoulsNostroScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012D4E8C, which the class's own Alloc 0x00D88420 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00D89160 | proven | `?OnPredicateFail@CSUMMONED_CREATURE@CQ_HeroSoulsNostroScript@NScript@@EAEXXZ` | slot 5 of the class table 0x012D4F34, which the class's own Alloc 0x00D890A0 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00DA4C90 | proven | `?OnInterrupted@CBalverineFightingGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ` | slot 6 of the class table 0x012D7490, which the class's own Alloc 0x00DA4B80 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00DCF920 | proven | `?OnPredicateFail@CArtefact@CQ_OrchardFarmRaidScript@NScript@@EAEXXZ` | slot 5 of the class table 0x012DB348, which the class's own Alloc 0x00DCDB80 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00DF1230 | proven | `?Init@CQ_SummoningTheShipScript@NScript@@UAEXXZ` | the manifest label "CV_LostTraderScript::Init" is propagated and wrong: this body is slot 3 of vtable 0x012DE10C, |
| 0x00DF1760 | proven | `?Init@CSTS_BriarRose@CQ_SummoningTheShipScript@NScript@@EAEXXZ` | slot 2 of the class table 0x012DE1AC, which the class's own Alloc 0x00DF16B0 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00DF80B0 | proven | `?Main@CTC_BanditFollower@CQ_TraderConflictEvilScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012DE92C, which the class's own Alloc 0x00DF7F90 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00DF8970 | proven | `?Main@CTC_BanditFighter@CQ_TraderConflictEvilScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012DE9C8, which the class's own Alloc 0x00DF8890 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00DF9180 | proven | `?Main@CTC_Villager@CQ_TraderConflictEvilScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012DEA2C, which the class's own Alloc 0x00DF90B0 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00DFB320 | proven | `?Main@CTC_BanditGuard@CQ_TraderConflictGoodScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012DECD8, which the class's own Alloc 0x00DFB250 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00E01760 | proven | `?OnPredicateFail@CDarkwoodTrader@CQ_TraderEscortScript@NScript@@EAEXXZ` | slot 5 of the class table 0x012DF424, which the class's own constructor 0x00E01670 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00E05360 | proven | `?Main@CTraderComment@CQ_TraderEscortScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012DF578, which the class's own Alloc 0x00E02C90 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00E0B020 | proven | `?Init@CQ_UndeadRisingScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012DFD3C, which the class's own constructor 0x00E0AFE0 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00E1A870 | proven | `?Init@CQ_WizardBattleScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012E0F54, which the class's own constructor 0x00E1A800 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00E399D0 | proven | `?Init@CV_BordelloScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012E38B0, which the class's own constructor 0x00E398F0 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00E5D1F0 | proven | `?Init@CV_BodyGuardScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012E6E4C, which the class's own constructor 0x00E5D140 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00E7F030 | proven | `?OnPredicateFail@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@EAEXXZ` | Ego_r.pdb ?OnPredicateFail@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@EAEXXZ. |
| 0x00E9A5C0 | proven | `?Main@CThunder@CV_HeroDuelScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012ED1AC, which the class's own Alloc 0x00E996B0 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00EA2D20 | proven | `?Init@CV_LostTraderScript@NScript@@UAEXXZ` | slot 3 of vtable 0x012EDCE8 (stored by the ctor at 0x00EA2CF0); "V_LostTrader" and the stores match Ego_r.pdb |
| 0x00EB6BD0 | proven | `?Init@CV_MayorsInvitationScript@NScript@@UAEXXZ` | slot 3 of the class table 0x012F0528, which the class's own constructor 0x00EB6B90 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |
| 0x00EDF3A0 | proven | `?Main@CTH_ThunderBoy@CV_TravellingHeroesScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012F41A8, which the class's own Alloc 0x00EDF2B0 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00EDFA00 | proven | `?Main@CTH_ThunderGirl@CV_TravellingHeroesScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012F4208, which the class's own Alloc 0x00EDF910 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00EE1500 | proven | `?Main@CTH_MagicBarrier@CV_TravellingHeroesScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012F440C, which the class's own Alloc 0x00EE1400 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00EE1E40 | proven | `?Main@CTH_Maze@CV_TravellingHeroesScript@NScript@@EAEXXZ` | slot 1 of the class table 0x012F4278, which the class's own Alloc 0x00EE0060 stores; virtual and private in Ego_r.pdb and FableWin.pdb. |
| 0x00EFC500 | proven | `?Main@CPersonalScript_AardvarkScript@NScript@@UAEXXZ` | slot 2 of the class table 0x012F6CA8, which the class's own constructor 0x00EFC4C0 stores; virtual and public in Ego_r.pdb and FableWin.pdb. |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 37 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

**Names still open at the link.** No row: every name a caller takes in this kit is defined by its row.

**Definers.** The 37 new selves were compared with every landed object that defines one of them (selfdef.py, gate step 6b's reading): no other object defines one.

## Landing
- Queue subject: `land: 37 script methods take the virtual spelling their class tables use, 38 tracker moves (kit NE3_VIRT_1)`
- Body: `Init, Main, OnPredicateFail and OnInterrupted overrides of the NScript classes.`
