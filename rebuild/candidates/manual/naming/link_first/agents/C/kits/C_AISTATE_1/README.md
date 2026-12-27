# C_AISTATE_1: constructors and deleting destructors of AI state groups come from their Alloc files, 105 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

105 rows. 21 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_AISTATE_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008FDC43 | `@FableDestVal_008fdc43@4` | `CAIStateGroup_LightHomeCandle::~CAIStateGroup_LightHomeCandle(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FDDAA | `@FableDestVal_008fddaa@4` | `CAIStateGroup_TrollBase::~CAIStateGroup_TrollBase(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF2D0 | `void * CAIStateGroup_MinionSitAtInn_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_MinionSitAtInn::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF744 | `void * CAIStateGroup_EnemyCreatureBase_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_EnemyCreatureBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFD1E | `void * CAIStateGroup_MoveGoodsBase_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_MoveGoodsBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFED8 | `void * CAIStateGroup_Clean_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_Clean::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x0090002F | `void * CAIStateGroup_LightHomeCandle_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_LightHomeCandle::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900060 | `void * CAIStateGroup_LightWorkCandle_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_LightWorkCandle::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900384 | `void * CAIStateGroup_TrollBase_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_TrollBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009003B6 | `void * CAIStateGroup_EarthTroll_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_EarthTroll::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900744 | `void * CAIStateGroup_MazeBase_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_MazeBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900C19 | `void * CAIStateGroup_HoverWander_scalar_deleting_destructor(CAIStateGroup_HoverWander *...` | `void * CAIStateGroup_HoverWander::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900C54 | `void * CAIStateGroup_HoverAttack_scalar_deleting_destructor(CAIStateGroup_HoverAttack *...` | `void * CAIStateGroup_HoverAttack::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900C8F | `void * CAIStateGroup_HoverAttackUnlessTargetIsFleeing_scalar_deleting_destructor(CAISta...` | `void * CAIStateGroup_HoverAttackUnlessTargetIsFleeing::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900D06 | `void * CAIStateGroup_HoverKeepInArea_scalar_deleting_destructor(CAIStateGroup_HoverKeep...` | `void * CAIStateGroup_HoverKeepInArea::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900D41 | `void * CAIStateGroup_HoverAttackArea_scalar_deleting_destructor(CAIStateGroup_HoverAtta...` | `void * CAIStateGroup_HoverAttackArea::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900D7C | `void * CAIStateGroup_HoverHornetQueenTakeDamage_scalar_deleting_destructor(CAIStateGrou...` | `void * CAIStateGroup_HoverHornetQueenTakeDamage::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00902140 | `void * CAIStateGroup_MinionSitOnSeat_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_MinionSitOnSeat::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009021DD | `void * CAIStateGroup_MinionSitOutside_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_MinionSitOutside::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00902604 | `void * CAIStateGroup_RockTroll_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_RockTroll::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00902F9D | `void * CAIStateGroup_CreatureUseCoverBase_ScalarDeletingDestructor(void *, int, unsigne...` | `void * CAIStateGroup_CreatureUseCoverBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004406D0 | `std::vector<CIntelligentPointer<CThing>>::~vector<CIntelligentPointer<CThing>>(void)` | 0x00902F71 |
| 0x00902F71 | `CAIStateGroup_CreatureUseCoverBase::~CAIStateGroup_CreatureUseCoverBase(void)` | 0x00902F9D |
| 0x0128A1DC | `const CAIStateGroup_HoverMovementBase::`vftable'` | 0x00900C19, 0x00900C54, 0x00900C8F, 0x00900D06, 0x00900D41, 0x00900D7C |

**Not a plain rename.** 54 constructors wrote their class as a small local model with one or two virtual functions, so the class table in the object had one or two slots where Fable.exe has more. 49 of them are thin rows now: they include the file of an `Alloc` function and have no code of their own; the other five (0x008FF720, 0x0090035D, 0x00900720, 0x008FDA5D, 0x008FDB27) stand on the shared headers. 19 more rows are the deleting destructors in slot 0 of these tables: hand-written functions with a made-up name (`..._ScalarDeletingDestructor`). Two base destructors stood under `FableDestVal_...`, and one destructor, 0x00902F71, had a local model. 15 rows are `Alloc` functions; their own code stays as it was, byte for byte, and the copies of compiler-written functions in their objects get right. The last 14 were thin rows already and are not edited; they are in the kit because the files they include change. A call through a missing slot would read the bytes behind the table. The kit has 105 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 53 rows |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 33 rows |
| 0x01288CC8 | `CAIStateGroup_MinionWorkInInn` | 14 | 1 | 1 | 14 | 0 | 0x008FD30B |
| 0x01288E34 | `CAIStateGroup_MinionGossip` | 17 | 1 | 1 | 17 | 0 | 0x008FD3C7 0x008FD3F8 |
| 0x01288E94 | `CAIStateGroup_BanditGossip` | 17 | 1 | 1 | 17 | 0 | 0x008FD3F8 |
| 0x01289228 | `CAIStateGroup_MinionGuardHeardYellForHelp` | 14 | 1 | 1 | 14 | 0 | 0x008FD62C |
| 0x012892B8 | `CAIStateGroup_MinionGuardReactToBodyFoundMessage` | 14 | 1 | 1 | 14 | 0 | 0x008FD664 |
| 0x012896C0 | `CAIStateGroup_BirdStartled` | 14 | 1 | 1 | 14 | 0 | 0x008FD8B2 |
| 0x01289890 | `CAIStateGroup_WorkBase<CAIStateGroupBase>` | 14 | - | - | 14 | 0 | 0x008FDA5D 0x008FDD72 0x008FFD1E |
| 0x012898DC | `CAIStateGroup_MoveGoodsBase` | 14 | 1 | 1 | 14 | 0 | 0x008FDA5D 0x008FFD1E |
| 0x012899C4 | `CAIStateGroup_ThrowLogsOnFire` | 14 | 1 | 1 | 14 | 0 | 0x008FDAED |
| 0x01289A10 | `CAIStateGroup_IdleAtHome` | 14 | 1 | 1 | 14 | 0 | 0x008FDB12 |
| 0x01289A4C | `CAIStateGroup_Clean` | 15 | 1 | 1 | 15 | 0 | 0x008FDB27 0x008FFED8 |
| 0x01289A9C | `CAIStateGroup_CleanHouse` | 15 | 1 | 1 | 15 | 0 | 0x008FDB55 |
| 0x01289CA0 | `CAIStateGroup_HandyMan` | 14 | 1 | 1 | 14 | 0 | 0x008FDD72 |
| 0x01289E78 | `CAIStateGroup_NymphAttack` | 14 | 1 | 1 | 14 | 0 | 0x008FDE9E |
| 0x0128A104 | `CAIStateGroup_MinionReactToNoise` | 14 | 1 | 1 | 14 | 0 | 0x008FE06F |
| 0x0128A1DC | `CAIStateGroup_HoverMovementBase` | 23 | 1 | 1 | 23 | 0 | 15 rows |
| 0x0128A380 | `CAIStateGroup_MinionLeaveRegion` | 14 | 1 | 1 | 14 | 0 | 0x008FE202 |
| 0x0128A6EC | `CAIStateGroup_BeetleToggleHover` | 14 | 1 | 1 | 14 | 0 | 0x008FE3CD |
| 0x0128AD04 | `CAIStateGroup_SetupWares` | 14 | 1 | 1 | 14 | 0 | 0x008FE79E |
| 0x0128AD54 | `CAIStateGroup_BanditPlayDice` | 18 | 1 | 1 | 18 | 0 | 0x008FE7C3 0x008FE7F0 |
| 0x0128ADB4 | `CAIStateGroup_BanditPlot` | 18 | 1 | 1 | 18 | 0 | 0x008FE7F0 |
| 0x0128AF6C | `CAIStateGroup_OnHeroPush` | 14 | 1 | 1 | 14 | 0 | 0x008FE8CB |
| 0x0128AFC0 | `CAIStateGroup_AvoidRegionExit` | 14 | 1 | 1 | 14 | 0 | 0x008FE8F0 |
| 0x0128B0C8 | `CAIStateGroup_MinionWander` | 14 | 1 | 1 | 14 | 0 | 0x008FEB3D |
| 0x0128B104 | `CAIStateGroup_GoToBed` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FD2CA 0x008FEB6B 0x008FEB97 0x008FEBB3 0x008FEBC5 0x00901F0D |
| 0x0128B140 | `CAIStateGroup_MinionSleep` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FD2CA 0x008FEB6B 0x008FEB97 0x008FEBB3 0x008FEBC5 0x00901F0D |
| 0x0128B35C | `CAIStateGroup_MinionKidGroupTag` | 14 | 1 | 1 | 14 | 0 | 0x008FEF1D |
| 0x0128B584 | `CAIStateGroup_MinionSitOnSeatBase` | 19 | 19 | 0 | 19 | 0 | 12 rows |
| 0x0128B624 | `CAIStateGroup_MinionSitAtInn` | 19 | 1, 19 | 0, 1 | 19 | 0 | 0x008FF2BB 0x008FF2D0 0x00902180 |
| 0x0128B6C4 | `CAIStateGroup_MinionSitAtHome` | 19 | 1, 19 | 0, 1 | 19 | 0 | 0x008FF35A 0x008FF36F 0x009021F9 |
| 0x0128B8BC | `CAIStateGroup_EnemyCreatureBase` | 22 | 1 | 1 | 22 | 0 | 26 rows |
| 0x0128BC08 | `CAIStateGroup_WorkAtSchool` | 14 | 1 | 1 | 14 | 0 | 0x008FFCC2 |
| 0x0128BDBC | `CAIStateGroup_LightHomeCandle` | 17 | 1, 17 | 0, 1 | 17 | 0 | 0x008FDC43 0x00900008 0x0090002F 0x0090004B 0x00900060 0x0090251C 0x00902532 |
| 0x0128BE04 | `CAIStateGroup_LightWorkCandle` | 17 | 1, 17 | 0, 1 | 17 | 0 | 0x008FDC43 0x00900008 0x0090002F 0x0090004B 0x00900060 0x0090251C 0x00902532 |
| 0x0128BFC4 | `CAIStateGroup_GameMaster` | 16 | 1 | 1 | 16 | 0 | 0x0090032F |
| 0x0128C008 | `CAIStateGroup_TrollBase` | 14 | 1 | 1 | 14 | 0 | 0x008FDDAA 0x0090035D 0x00900384 0x009003A0 0x009003B6 0x009025EE 0x00902604 |
| 0x0128C044 | `CAIStateGroup_EarthTroll` | 14 | 1 | 1 | 14 | 0 | 0x008FDDAA 0x00900384 0x009003A0 0x009003B6 |
| 0x0128C1AC | `CAIStateGroup_MazeBase` | 14 | 1, 14 | 0, 1 | 14 | 0 | 18 rows |
| 0x0128C1E8 | `CAIStateGroup_MazeRangedCombat` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FDF0F 0x00900744 0x00900760 0x00900776 0x009026E7 |
| 0x0128C224 | `CAIStateGroup_MazeDefensiveMeleeCombat` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x00900792 0x009007AB 0x0090270B |
| 0x0128C29C | `CAIStateGroup_MazeTutorialBattle` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x009007F9 0x0090080F 0x00902753 |
| 0x0128C314 | `CAIStateGroup_MazeTutorialBattleRespondToLightning` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x0090085D 0x00900873 0x0090279B |
| 0x0128C5D4 | `CAIStateGroup_HoverWander` | 23 | 1 | 1 | 23 | 0 | 0x008FD769 0x008FF744 0x00900BEF 0x00900C01 0x00900C19 |
| 0x0128C634 | `CAIStateGroup_HoverAttack` | 23 | 1 | 1 | 23 | 0 | 0x00900C3B 0x00900C54 0x00900C76 0x00900C8F 0x00900D28 0x00900D41 |
| 0x0128C694 | `CAIStateGroup_HoverAttackUnlessTargetIsFleeing` | 23 | 1 | 1 | 23 | 0 | 0x00900C76 0x00900C8F |
| 0x0128C6F4 | `CAIStateGroup_HoverKeepInArea` | 23 | 1 | 1 | 23 | 0 | 0x00900CF1 0x00900D06 |
| 0x0128C754 | `CAIStateGroup_HoverAttackArea` | 23 | 1 | 1 | 23 | 0 | 0x00900D28 0x00900D41 |
| 0x0128C7B4 | `CAIStateGroup_HoverHornetQueenTakeDamage` | 23 | 1 | 1 | 23 | 0 | 0x00900D63 0x00900D7C |
| 0x0128CFBC | `CAIStateGroup_MinionSitOnSeat` | 19 | 1, 19 | 0, 1 | 19 | 0 | 0x00902122 0x00902140 0x009021C8 0x009021DD 0x00902D71 0x00902D95 |
| 0x0128D00C | `CAIStateGroup_MinionSitOutside` | 19 | 1, 19 | 0, 1 | 19 | 0 | 0x009021C8 0x009021DD 0x00902D95 |
| 0x0128D0A0 | `CAIStateGroup_RockTroll` | 14 | 1 | 1 | 14 | 0 | 0x009025EE 0x00902604 |
| 0x0128D0DC | `CAIStateGroup_MazeTeleport` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x009026B5 0x009026CB 0x00902E01 |
| 0x0128D31C | `CAIStateGroup_CreatureUseCoverBase` | 24 | 1, 2 | 1, 2 | 24 | 0 | 12 rows |
| 0x0128D4E4 | `CAIStateGroup_CreatureAdvanceInCover` | 24 | 1, 24 | 0, 1 | 24 | 0 | 0x00902FB9 0x0090313F 0x009033A4 0x009033C8 |
| 0x0128D54C | `CAIStateGroup_CreatureTakeCover` | 24 | 1, 24 | 0, 1 | 24 | 0 | 0x0090315B 0x009033E4 0x00903408 |
| 0x0128D64C | `CAIStateGroup_CreatureFindCover` | 24 | 1, 24 | 0, 1 | 24 | 0 | 0x009031DE 0x009031FA 0x009034B5 |

**Renamed homes.** 21 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x008FF2D0 | `?CAIStateGroup_MinionSitAtInn_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionSitAtInn@@UAEPAXI@Z` |
| 0x008FF744 | `?CAIStateGroup_EnemyCreatureBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_EnemyCreatureBase@@UAEPAXI@Z` |
| 0x0090002F | `?CAIStateGroup_LightHomeCandle_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_LightHomeCandle@@UAEPAXI@Z` |
| 0x00900060 | `?CAIStateGroup_LightWorkCandle_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_LightWorkCandle@@UAEPAXI@Z` |
| 0x00900384 | `?CAIStateGroup_TrollBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_TrollBase@@UAEPAXI@Z` |
| 0x009003B6 | `?CAIStateGroup_EarthTroll_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_EarthTroll@@UAEPAXI@Z` |
| 0x00900744 | `?CAIStateGroup_MazeBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MazeBase@@UAEPAXI@Z` |
| 0x00900C19 | `?CAIStateGroup_HoverWander_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_HoverWander@@HI@Z` | `??_GCAIStateGroup_HoverWander@@UAEPAXI@Z` |
| 0x00900C54 | `?CAIStateGroup_HoverAttack_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_HoverAttack@@HI@Z` | `??_GCAIStateGroup_HoverAttack@@UAEPAXI@Z` |
| 0x00900C8F | `?CAIStateGroup_HoverAttackUnlessTargetIsFleeing_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_HoverAttackUnlessTargetIsFleeing@@HI@Z` | `??_GCAIStateGroup_HoverAttackUnlessTargetIsFleeing@@UAEPAXI@Z` |
| 0x00900D06 | `?CAIStateGroup_HoverKeepInArea_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_HoverKeepInArea@@HI@Z` | `??_GCAIStateGroup_HoverKeepInArea@@UAEPAXI@Z` |
| 0x00900D41 | `?CAIStateGroup_HoverAttackArea_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_HoverAttackArea@@HI@Z` | `??_GCAIStateGroup_HoverAttackArea@@UAEPAXI@Z` |
| 0x00900D7C | `?CAIStateGroup_HoverHornetQueenTakeDamage_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_HoverHornetQueenTakeDamage@@HI@Z` | `??_GCAIStateGroup_HoverHornetQueenTakeDamage@@UAEPAXI@Z` |
| 0x00902140 | `?CAIStateGroup_MinionSitOnSeat_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionSitOnSeat@@UAEPAXI@Z` |
| 0x009021DD | `?CAIStateGroup_MinionSitOutside_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionSitOutside@@UAEPAXI@Z` |
| 0x00902604 | `?CAIStateGroup_RockTroll_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_RockTroll@@UAEPAXI@Z` |
| 0x008FDC43 | `@FableDestVal_008fdc43@4` | `??1CAIStateGroup_LightHomeCandle@@UAE@XZ` |
| 0x008FDDAA | `@FableDestVal_008fddaa@4` | `??1CAIStateGroup_TrollBase@@UAE@XZ` |
| 0x008FFD1E | `?CAIStateGroup_MoveGoodsBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MoveGoodsBase@@UAEPAXI@Z` |
| 0x008FFED8 | `?CAIStateGroup_Clean_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_Clean@@UAEPAXI@Z` |
| 0x00902F9D | `?CAIStateGroup_CreatureUseCoverBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_CreatureUseCoverBase@@MAEPAXI@Z` |

**Deleting destructors.** 16 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x008FF2D0 0x008FF744 0x0090002F 0x00900060 0x00900384 0x009003B6 0x00900744 0x00900C19 0x00900C54 0x00900C8F 0x00900D06 0x00900D41 0x00900D7C 0x00902140 0x009021DD 0x00902604. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x008FD30B | CAIStateGroupBase CAIStateGroup_MinionWorkInInn | none |
| 0x008FD3C7 | CAIStateGroupBase CAIStateGroup_MinionGossip | none |
| 0x008FD3F8 | CAIStateGroupBase CAIStateGroup_BanditGossip | none |
| 0x008FD62C | CAIStateGroupBase CAIStateGroup_MinionGuardHeardYellForHelp | none |
| 0x008FD664 | CAIStateGroupBase CAIStateGroup_MinionGuardReactToBodyFoundMessage | none |
| 0x008FD8B2 | CAIStateGroup_BirdStartled CAIStateGroup_FlyingThingBase | none |
| 0x008FDA5D | CAIStateGroupBase CAIStateGroup_MoveGoodsBase | none |
| 0x008FDAED | CAIStateGroup_MoveGoodsBase CAIStateGroup_ThrowLogsOnFire | none |
| 0x008FDB12 | CAIStateGroupBase CAIStateGroup_IdleAtHome | none |
| 0x008FDB27 | CAIStateGroupBase CAIStateGroup_Clean | none |
| 0x008FDB55 | CAIStateGroup_Clean CAIStateGroup_CleanHouse | none |
| 0x008FDC43 | CAIStateGroupBase FableDestHost_008fdc43 | none |
| 0x008FDD72 | CAIStateGroupBase CAIStateGroup_HandyMan | none |
| 0x008FDDAA | CAIStateGroupBase FableDestHost_008fddaa | none |
| 0x008FDE9E | CAIStateGroupBase CAIStateGroup_NymphAttack | none |
| 0x008FE06F | CAIStateGroupBase CAIStateGroup_MinionReactToNoise | none |
| 0x008FE202 | CAIStateGroupBase CAIStateGroup_MinionLeaveRegion | none |
| 0x008FE3CD | CAIStateGroupBase CAIStateGroup_BeetleToggleHover | none |
| 0x008FE79E | CAIStateGroupBase CAIStateGroup_SetupWares | none |
| 0x008FE7C3 | CAIStateGroupBase CAIStateGroup_BanditPlayDice | none |
| 0x008FE7F0 | CAIStateGroupBase CAIStateGroup_BanditPlot | none |
| 0x008FE8CB | CAIStateGroupBase CAIStateGroup_OnHeroPush | none |
| 0x008FE8F0 | CAIStateGroupBase CAIStateGroup_AvoidRegionExit | none |
| 0x008FEB3D | CAIStateGroupBase CAIStateGroup_MinionWander | none |
| 0x008FEB6B | CAIStateGroupBase CAIStateGroup_GoToBed CCharString | none |
| 0x008FEBB3 | CAIStateGroup_GoToBed CAIStateGroup_MinionSleep | none |
| 0x008FEF1D | CAIStateGroupBase CAIStateGroup_MinionKidGroupTag | none |
| 0x008FF2BB | CAIStateGroup_MinionSitAtInn CAIStateGroup_MinionSitOnSeatBase CAIStateGroup_UsesSeat | none |
| 0x008FF35A | CAIStateGroup_MinionSitAtHome CAIStateGroup_MinionSitOnSeatBase CAIStateGroup_UsesSeat | none |
| 0x008FF720 | CAIStateGroup_EnemyCreatureBase | none |
| 0x008FFCC2 | CAIStateGroupBase CAIStateGroup_WorkAtSchool | none |
| 0x008FFD1E | CAIStateGroupBase | none |
| 0x008FFED8 | CAIStateGroupBase | none |
| 0x00900008 | CAIStateGroup_LightHomeCandle | none |
| 0x0090004B | CAIStateGroup_LightHomeCandle CAIStateGroup_LightWorkCandle | none |
| 0x0090032F | CAIStateGroup_GameMaster CAIStateGroup_GoToPub | none |
| 0x0090035D | CAIStateGroup_TrollBase | none |
| 0x009003A0 | CAIStateGroup_EarthTroll CAIStateGroup_TrollBase | none |
| 0x00900720 | CAIStateGroup_MazeBase | none |
| 0x00900760 | CAIStateGroup_MazeBase CAIStateGroup_MazeRangedCombat | none |
| 0x00900792 | CAIStateGroup_MazeBase CAIStateGroup_MazeDefensiveMeleeCombat | none |
| 0x009007F9 | CAIStateGroup_MazeBase CAIStateGroup_MazeTutorialBattle | none |
| 0x0090085D | CAIStateGroup_MazeBase CAIStateGroup_MazeTutorialBattleRespondToLightning | none |
| 0x00900BEF | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverMovementBase | none |
| 0x00900C01 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverMovementBase CAIStateGroup_HoverWander | none |
| 0x00900C19 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverWander | none |
| 0x00900C3B | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverAttack CAIStateGroup_HoverMovementBase | none |
| 0x00900C54 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverAttack | none |
| 0x00900C76 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverAttack CAIStateGroup_HoverAttackUnlessTargetIsFleeing CAIStateGroup_HoverMovementBase | none |
| 0x00900C8F | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverAttackUnlessTargetIsFleeing | none |
| 0x00900CF1 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverKeepInArea CAIStateGroup_HoverMovementBase | none |
| 0x00900D06 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverKeepInArea | none |
| 0x00900D28 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverAttack CAIStateGroup_HoverAttackArea CAIStateGroup_HoverMovementBase | none |
| 0x00900D41 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverAttackArea | none |
| 0x00900D63 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverHornetQueenTakeDamage CAIStateGroup_HoverMovementBase | none |
| 0x00900D7C | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverHornetQueenTakeDamage | none |
| 0x00902122 | CAIStateGroup_MinionSitOnSeat CAIStateGroup_MinionSitOnSeatBase CAIStateGroup_UsesSeat | none |
| 0x009021C8 | CAIStateGroup_MinionSitOnSeat CAIStateGroup_MinionSitOnSeatBase CAIStateGroup_MinionSitOutside CAIStateGroup_UsesSeat | none |
| 0x009025EE | CAIStateGroup_RockTroll CAIStateGroup_TrollBase | none |
| 0x009026B5 | CAIStateGroup_MazeBase CAIStateGroup_MazeTeleport | none |
| 0x00902F71 | CAIStateGroup_CreatureUseCoverBase CAIStateGroup_EnemyCreatureBase CBaseIntelligentPointer CIntelligentPointer CThingPointerVector | none |
| 0x00902FB9 | CAIStateGroupBase CAIStateGroup_CreatureUseCoverBase CAIStateGroup_EnemyCreatureBase CCharString CEnginePrimitiveThemeChannelDesc _STLP_alloc_proxy allocator vector | none |
| 0x0090313F | CAIStateGroup_CreatureAdvanceInCover CAIStateGroup_CreatureUseCoverBase | none |
| 0x0090315B | CAIStateGroup_CreatureTakeCover CAIStateGroup_CreatureUseCoverBase | none |
| 0x009031DE | CAIStateGroup_CreatureFindCover CAIStateGroup_CreatureUseCoverBase | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAIStateGroup_CreatureUseCoverBase.h | FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_TYPED_MEMBERS | the members PCoverThing (+0x1F) and CoverList (+0x28) with their types of Ego_r.pdb in place of byte arrays of the same size | 0x00902F71 0x009033A4 0x009033E4 0x009034B5 |
| engine/CAIStateGroup_LightHomeCandle.h | FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x0090251C |

**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06).** For a class with an `Alloc` factory whose default constructor both PDBs mark as compiler-generated, the class declares none, the `Alloc` row relies on the implicit one, and the constructor's own row is a thin row of it. 47 constructors of this kit fulfil it. For CAIStateGroup_GoToBed (0x008FEB6B) the two flags alone are the proof: its `Alloc` 0x00901EF7 only jumps to the constructor and does not expand it. Its row includes the file of the derived class MinionSleep, whose object writes the constructor. The flags were read from the class records (type streams) of both PDBs, the places in Fable.exe from the code section.

| Constructor | Class | Ego_r.pdb | FableWin.pdb | `Alloc` row | Expanded there: class table stored at | Other functions of Fable.exe that store the class table |
|---|---|---|---|---|---|---|
| 0x008FD30B | `CAIStateGroup_MinionWorkInInn` | compiler-generated | compiler-generated | 0x008FEBE1 | 0x008FEBF9 | none |
| 0x008FD3C7 | `CAIStateGroup_MinionGossip` | compiler-generated | compiler-generated | 0x008FEE09 | 0x008FEE21 | none |
| 0x008FD3F8 | `CAIStateGroup_BanditGossip` | compiler-generated | compiler-generated | 0x008FEE49 | 0x008FEE61 | none |
| 0x008FD62C | `CAIStateGroup_MinionGuardHeardYellForHelp` | compiler-generated | compiler-generated | 0x008FF3D8 | 0x008FF3F0 | none |
| 0x008FD664 | `CAIStateGroup_MinionGuardReactToBodyFoundMessage` | compiler-generated | compiler-generated | 0x008FF462 | 0x008FF47A | none |
| 0x008FD8B2 | `CAIStateGroup_BirdStartled` | compiler-generated | compiler-generated | 0x008FF90E | 0x008FF926 | none |
| 0x008FDAED | `CAIStateGroup_ThrowLogsOnFire` | compiler-generated | compiler-generated | 0x008FFE58 | 0x008FFE70 | none |
| 0x008FDB12 | `CAIStateGroup_IdleAtHome` | compiler-generated | compiler-generated | 0x008FFE98 | 0x008FFEB0 | none |
| 0x008FDB55 | `CAIStateGroup_CleanHouse` | compiler-generated | compiler-generated | 0x008FFEF4 | 0x008FFF0C | none |
| 0x008FDD72 | `CAIStateGroup_HandyMan` | compiler-generated | compiler-generated | 0x009002EF | 0x00900307 | none |
| 0x008FDE9E | `CAIStateGroup_NymphAttack` | compiler-generated | compiler-generated | 0x00900607 | 0x0090061F | none |
| 0x008FE06F | `CAIStateGroup_MinionReactToNoise` | compiler-generated | compiler-generated | 0x00900B01 | 0x00900B19 | none |
| 0x008FE202 | `CAIStateGroup_MinionLeaveRegion` | compiler-generated | compiler-generated | 0x00900D9E | 0x00900DB6 | none |
| 0x008FE3CD | `CAIStateGroup_BeetleToggleHover` | compiler-generated | compiler-generated | 0x009011E6 | 0x009011FE | none |
| 0x008FE79E | `CAIStateGroup_SetupWares` | compiler-generated | compiler-generated | 0x00901C53 | 0x00901C6B | none |
| 0x008FE7C3 | `CAIStateGroup_BanditPlayDice` | compiler-generated | compiler-generated | 0x00901C93 | 0x00901CAB | none |
| 0x008FE7F0 | `CAIStateGroup_BanditPlot` | compiler-generated | compiler-generated | 0x00901CD3 | 0x00901CEB | none |
| 0x008FE8CB | `CAIStateGroup_OnHeroPush` | compiler-generated | compiler-generated | 0x00901E05 | 0x00901E1D | none |
| 0x008FE8F0 | `CAIStateGroup_AvoidRegionExit` | compiler-generated | compiler-generated | 0x00901E45 | 0x00901E5D | none |
| 0x008FEB3D | `CAIStateGroup_MinionWander` | compiler-generated | compiler-generated | 0x00901ED3 | 0x00901EEB | none |
| 0x008FEB6B | `CAIStateGroup_GoToBed` | compiler-generated | compiler-generated | 0x00901EF7 | - | none |
| 0x008FEBB3 | `CAIStateGroup_MinionSleep` | compiler-generated | compiler-generated | 0x00901F0D | 0x00901F25 | none |
| 0x008FEF1D | `CAIStateGroup_MinionKidGroupTag` | compiler-generated | compiler-generated | 0x00901FFD | 0x00902015 | none |
| 0x008FF2BB | `CAIStateGroup_MinionSitAtInn` | compiler-generated | compiler-generated | 0x00902180 | 0x00902198 | none |
| 0x008FF35A | `CAIStateGroup_MinionSitAtHome` | compiler-generated | compiler-generated | 0x009021F9 | 0x00902211 | none |
| 0x008FFCC2 | `CAIStateGroup_WorkAtSchool` | compiler-generated | compiler-generated | 0x00902466 | 0x0090247E | none |
| 0x0090004B | `CAIStateGroup_LightWorkCandle` | compiler-generated | compiler-generated | 0x00902532 | 0x0090254A | none |
| 0x0090032F | `CAIStateGroup_GameMaster` | compiler-generated | compiler-generated | 0x009025C7 | 0x009025E2 | none |
| 0x009003A0 | `CAIStateGroup_EarthTroll` | compiler-generated | compiler-generated | 0x00902620 | 0x00902638 | none |
| 0x00900760 | `CAIStateGroup_MazeRangedCombat` | compiler-generated | compiler-generated | 0x009026E7 | 0x009026FF | none |
| 0x00900792 | `CAIStateGroup_MazeDefensiveMeleeCombat` | compiler-generated | compiler-generated | 0x0090270B | 0x00902723 | none |
| 0x009007F9 | `CAIStateGroup_MazeTutorialBattle` | compiler-generated | compiler-generated | 0x00902753 | 0x0090276B | none |
| 0x0090085D | `CAIStateGroup_MazeTutorialBattleRespondToLightning` | compiler-generated | compiler-generated | 0x0090279B | 0x009027B3 | none |
| 0x00900C01 | `CAIStateGroup_HoverWander` | compiler-generated | compiler-generated | 0x0090295A | 0x00902972 | none |
| 0x00900C3B | `CAIStateGroup_HoverAttack` | compiler-generated | compiler-generated | 0x0090297E | 0x00902996 | none |
| 0x00900C76 | `CAIStateGroup_HoverAttackUnlessTargetIsFleeing` | compiler-generated | compiler-generated | 0x009029A2 | 0x009029BA | none |
| 0x00900CF1 | `CAIStateGroup_HoverKeepInArea` | compiler-generated | compiler-generated | 0x009029C6 | 0x009029DE | none |
| 0x00900D28 | `CAIStateGroup_HoverAttackArea` | compiler-generated | compiler-generated | 0x009029EA | 0x00902A02 | none |
| 0x00900D63 | `CAIStateGroup_HoverHornetQueenTakeDamage` | compiler-generated | compiler-generated | 0x00902A0E | 0x00902A26 | none |
| 0x00902122 | `CAIStateGroup_MinionSitOnSeat` | compiler-generated | compiler-generated | 0x00902D71 | 0x00902D89 | none |
| 0x009021C8 | `CAIStateGroup_MinionSitOutside` | compiler-generated | compiler-generated | 0x00902D95 | 0x00902DAD | none |
| 0x009025EE | `CAIStateGroup_RockTroll` | compiler-generated | compiler-generated | 0x00902DDD | 0x00902DF5 | none |
| 0x009026B5 | `CAIStateGroup_MazeTeleport` | compiler-generated | compiler-generated | 0x00902E01 | 0x00902E19 | none |
| 0x0090313F | `CAIStateGroup_CreatureAdvanceInCover` | compiler-generated | compiler-generated | 0x009033A4 | 0x009033BC | none |
| 0x0090315B | `CAIStateGroup_CreatureTakeCover` | compiler-generated | compiler-generated | 0x009033E4 | 0x009033FC | none |
| 0x009031DE | `CAIStateGroup_CreatureFindCover` | compiler-generated | compiler-generated | 0x009034B5 | 0x009034CD | none |
| 0x00900008 | `CAIStateGroup_LightHomeCandle` | compiler-generated | compiler-generated | 0x0090251C | not expanded: jump to the constructor at 0x0090252A | - |

**16 deleting destructors and 2 destructors get their names.** Slot 0 of the tables was bound to the right name by its class, but the home of the function had another one. The rows 0x008FF2D0 0x008FF744 0x0090002F 0x00900060 0x00900384 0x009003B6 0x00900744 0x00900C19 0x00900C54 0x00900C8F 0x00900D06 0x00900D41 0x00900D7C 0x00902140 0x009021DD 0x00902604 are now thin rows of an `Alloc` file whose object writes them. 0x008FDC43, ~CAIStateGroup_LightHomeCandle, and 0x008FDDAA, ~CAIStateGroup_TrollBase, are called by five of them (and by nothing else in Fable.exe); both PDBs mark them compiler-generated, so they come from the same files.

**Two class headers get a switch, off by default.** For the 46 constructors of the table above LightHomeCandle no header changes: none of them declares the constructor, and at HEAD the objects of the `Alloc` files hold it as an extra function under exactly this name. The header of LightHomeCandle declares it, for the `Alloc` row alone; a switch takes the declaration away there (R1). No other landed row needs the declaration; it stays for every row that does not set the switch.

**Three base classes without an `Alloc` factory.** EnemyCreatureBase (0x008FF720), TrollBase (0x0090035D) and MazeBase (0x00900720): Ego_r.pdb and FableWin.pdb both mark the constructor compiler-generated, so the class declares none (the rule for all classes of 2026-12-26). The three landed rows had local models with a written empty body; the kit takes it out. The three were pick-any at HEAD and stay so. They belong to this kit because their old local models held other bodies of the deleting destructors that get their names here. Each file holds a small local class over the abstract base, only so that the compiler writes the constructor out of line; it has no class table.

**12 `Alloc` rows and 0x00900720 get a used copy right.** Fable.exe has the deleting destructor of `CIntelligentPointer<CThing>` (0x004A9710) as speed-mode code. These files are size-mode code, and the objects of 11 of them held a size-mode copy, used by the class table of the pointer; the object of 0x0090251C would hold one with the implicit constructor. A thin row of such a file would have brought the wrong copy a second time. The landed shared header engine/CIntelligentPointer_SpeedDeletingDtor.h gives this one function the right mode; a file names the item type before the include. The `Alloc` functions themselves are unchanged, byte for byte.

**Section alignment.** 55 rows had 16-byte alignment and have 1 now, because the files are size-mode code like the functions around them in Fable.exe: 49 of the 55 addresses are not a multiple of 16. 0x008FE7F0, 0x008FE8F0, 0x008FF720, 0x009003A0, 0x00900720 and 0x00900760 are, by chance; for them the kit uses the owner's rule of 2026-12-26 ("accept spacing rule as long as it doesnt cause the code to be different from retail"; leafeq.py R1d, rebuild/oracles/size_stretch.tsv). Size, bytes, relocations, every other section flag and the step-4 grade of these rows are the same as at HEAD; only the alignment goes from 16 to 1. The three conditions hold: no filler byte stands before the function, at least ten starts off 16 without a filler byte lie on each side of it (this stretch, 0x008FD21F to 0x009034EF, has 1,048 functions and no filler at all), and the function has alignment 1 in FableWin.pdb and 16 in neither PDB. At HEAD 0x008FF720, 0x009003A0 and 0x00900720 had an unused helper `ReferenceConstructor` of 24 bytes, which created an object so that the compiler writes the constructor out of line; it is gone. The files of 0x008FF720 and 0x00900720 have a small unused class over the state group instead, marked as scaffolding: with the whole list of virtual functions both state groups are abstract, so a file cannot create an object of them, and without a use the compiler would not write the constructor. 0x009003A0 comes from the file of its `Alloc` function.

**Copies in other landed objects.** Every landed object that defines one of the constructors was compiled at HEAD and compared with Fable.exe: all are equal.

**The `Alloc` file of LightHomeCandle also creates LightWorkCandle.** CAIStateGroup_LightWorkCandle derives from it. In Fable.exe both deleting destructors use ~CAIStateGroup_LightHomeCandle (0x008FDC43), which therefore is a function of its own and is called by 0x0090002F. In the object of 0x0090251C alone the compiler expanded it, and the deleting destructor had 38 bytes in place of 28. An unused function in an anonymous namespace (marked "Fidelity: scaffolding, not retail") creates the derived class there; then the copy equals 0x0090002F.

**Three more bases: MoveGoodsBase, Clean, CreatureUseCoverBase.** The kit has the constructors of their derived classes, so their own class tables (0x012898DC, 0x01289A4C, 0x0128D31C) belong here. Both PDBs mark the constructors 0x008FDA5D and 0x008FDB27 and the destructor 0x00902F71 as written; they stand on the shared headers now, and their objects write the whole table and the deleting destructor in slot 0 (0x008FFD1E, 0x008FFED8, 0x00902F9D, thin rows). Both PDBs mark the default constructor of CreatureUseCoverBase (0x00902FB9) as compiler-generated. It is implicit now and comes from the file of CAIStateGroup_CreatureAdvanceInCover::Alloc 0x009033A4; its home changes from strong to pick-any (HOME_CHANGE.tsv; A has 0x00902FB9 on the MAY list by rule R1). Fable.exe calls it from six places: 0x00903142, 0x0090315E and 0x009031E1 in the constructors of the derived classes, 0x009033B5, 0x009033F5 and 0x009034C6 in their `Alloc` functions.

**One switch leaves engine/CAIStateGroup_CreatureUseCoverBase.h.** `FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_CTOR_DECL` declared that constructor for the three cover `Alloc` rows (0x009033A4, 0x009033E4, 0x009034B5). Its comment said that the bytes need the declaration, because the class has its members as raw bytes and the constructor would be expanded. With the members in their real types (`..._TYPED_MEMBERS`, off by default) the compiler keeps the constructor as a function of its own, as Fable.exe does, so the reason is gone. No file but these three rows set the switch in src, include and tests (three trial files under rebuild/candidates/manual/naming/link_first/name_risk/research/RS2 mention it). The preprocessed text of every other file that includes the header is unchanged.

**Where the size option ends.** 0x00902F71 and the three cover `Alloc` rows are size-mode code, and the option ends behind the function. Their objects also write the destructor of the vector (0x004406D0, 50 bytes) and the deleting destructor of `CIntelligentPointer<CThing>` (0x004A9710), which Fable.exe holds as speed-mode code; with the option on to the end of the file these copies differed. The deleting destructor of `CIntelligentPointer<CThingCreatureBase>` (0x004D6915) is size-mode code in Fable.exe; the landed header engine/CIntelligentPointer_SizeDeletingDtor.h gives it that mode. All copies in the objects of these ten rows equal Fable.exe.

**The base HoverMovementBase (0x00900BEF).** Both PDBs mark its default constructor as compiler-generated and the class declares none, so the function is a thin row of CAIStateGroup_HoverWander::Alloc 0x0090295A, whose object writes it. It turns from strong to pick-any (HOME_CHANGE.tsv; on the MAY list by rule R1). The kit needs that: the objects of EnemyCreatureBase and of its derived classes in this kit hold pick-any copies of it. No call in Fable.exe reaches it. The compiler expanded it in 0x0090295A and in the constructor of CAIStateGroup_HoverHornetQueen 0x0090310E, whose call at 0x00903111 goes to the constructor of EnemyCreatureBase.

**The three cover rows without an edit.** 0x009031FA, 0x009033C8 and 0x00903408, the deleting destructors of the three cover groups, include the files of 0x009034B5, 0x009033A4 and 0x009033E4, which the kit changes. Their own files are not in the stage; the functions equal Fable.exe (28 bytes each).

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** 27 rows had no `// Leaf:` line with the full name; they have it now. Notes on the local model of a row (its layout and why it declared the destructor) went together with the model. In 0x008FDB55 the first line named `CInterestingToVillagersDef` as the base; the constructor calls 0x008FDB27, `CAIStateGroup_Clean`.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008FD30B, 0x008FD3C7, 0x008FD3F8, 0x008FD62C, 0x008FD664, 0x008FD8B2, 0x008FDA5D, 0x008FDAED, 0x008FDB12, 0x008FDB27, 0x008FDB55, 0x008FDD72, 0x008FDE9E, 0x008FE06F, 0x008FE202, 0x008FE3CD, 0x008FE79E, 0x008FE7C3, 0x008FE7F0, 0x008FE8CB, 0x008FE8F0, 0x008FEB3D, 0x008FEB6B, 0x008FEBB3, 0x008FEF1D, 0x008FF2BB, 0x008FF35A, 0x008FF720, 0x008FFCC2, 0x00900008, 0x0090004B, 0x0090032F, 0x0090035D, 0x009003A0, 0x00900720, 0x00900760, 0x00900792, 0x009007F9, 0x0090085D, 0x00900BEF, 0x00900C01, 0x00900C3B, 0x00900C76, 0x00900CF1, 0x00900D28, 0x00900D63, 0x00902122, 0x009021C8, 0x009025EE, 0x009026B5, 0x00902F71, 0x00902FB9, 0x0090313F, 0x0090315B, 0x009031DE.
- Slot names against the homes: all 4033 slots of the 58 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x004406D0: 0x004E4045, 0x0090348F.
Nothing of this kit. The other state groups with a compiler-generated default constructor follow in kits of their own: most of their headers declare the constructor. ServeFoodAtTavern 0x008FE65C, ServeFoodAtHome 0x00901A18, MinionBehaviourPodiumEmoteNeutral 0x00902873 and JackOfBladesStage3 0x009030B9 fulfil the rule too, but the objects of their `Alloc` files also write the constructor of the base class, whose rows are still ordinary functions; they follow together with the base classes. VersusRockTroll (0x00902B74) fulfils it as well and follows with VersusScorpionKing: both call ~CAIStateGroup_VersusEnemyBase (0x008FE477), and the header of VersusScorpionKing still declares its constructor.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 105.
- Behaviour tests (`logs/kit_tests.log`): 105 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 105 rows pass, 0 stop.
- Call targets (step 4c): C_AISTATE_1: 246 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_AISTATE_1: 105 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 105 row objects, 0 clashes; 80 new self names, 186 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 22.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_AISTATE_1 renamed homes 48 call sites 52 groups to look at 0
- Local classes (`local_models.py`): 91 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 513 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 61 homes, 0x008FD30B, 0x008FD3C7, 0x008FD62C, 0x008FD664, 0x008FD8B2, 0x008FDAED, 0x008FDB12, 0x008FDB55, 0x008FDC43, 0x008FDD72, 0x008FDDAA, 0x008FDE9E, 0x008FE06F, 0x008FE202, 0x008FE3CD, 0x008FE79E, 0x008FE7C3, 0x008FE7F0, 0x008FE8CB, 0x008FE8F0, 0x008FEB3D, 0x008FEB6B, 0x008FEBB3, 0x008FEF1D, 0x008FF2D0, 0x008FF744, 0x008FFCC2, 0x008FFD1E, 0x008FFED8, 0x0090002F, 0x00900060, 0x0090032F, 0x00900384, 0x009003B6, 0x00900744, 0x00900760, 0x00900792, 0x009007F9, 0x0090085D, 0x00900BEF, 0x00900C01, 0x00900C19, 0x00900C3B, 0x00900C54, 0x00900C76, 0x00900C8F, 0x00900CF1, 0x00900D06, 0x00900D28, 0x00900D41, 0x00900D63, 0x00900D7C, 0x00902140, 0x009021DD, 0x00902604, 0x009026B5, 0x00902F9D, 0x00902FB9, 0x0090313F, 0x0090315B, 0x009031DE, go from strong to pick-any: 19 deleting destructors, 42 with the reason in HOME_CHANGE.tsv (0x008FD30B, 0x008FD3C7, 0x008FD62C, 0x008FD664, 0x008FD8B2, 0x008FDAED, 0x008FDB12, 0x008FDB55, 0x008FDC43, 0x008FDD72, 0x008FDDAA, 0x008FDE9E, 0x008FE06F, 0x008FE202, 0x008FE3CD, 0x008FE79E, 0x008FE7C3, 0x008FE7F0, 0x008FE8CB, 0x008FE8F0, 0x008FEB3D, 0x008FEB6B, 0x008FEBB3, 0x008FEF1D, 0x008FFCC2, 0x0090032F, 0x00900760, 0x00900792, 0x009007F9, 0x0090085D, 0x00900BEF, 0x00900C01, 0x00900C3B, 0x00900C76, 0x00900CF1, 0x00900D28, 0x00900D63, 0x009026B5, 0x00902FB9, 0x0090313F, 0x0090315B, 0x009031DE).
- Full gate, all steps, on this stage: GATES_PASS on 4d7a6a91be (`logs/land_check.log`).

## Landing

- Queue subject: land: constructors and deleting destructors of AI state groups come from their Alloc files, 105 rows
- Body: The default constructors of 49 AI state groups are compiler-generated in both PDBs. Each row now includes the file of the class's Alloc function, whose object writes the constructor and the class table with all slots of Fable.exe (rule R1). The deleting destructors in slot 0 and two base destructors come from the same files and get their real names. The bases MoveGoodsBase, Clean and CreatureUseCoverBase stand on the shared headers.
