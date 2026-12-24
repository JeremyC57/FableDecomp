# C_ACTTAB_2: 23 deleting destructors of creature actions become thin rows of the rows that emit their class tables

Account C kit (builder CB3), the second step after C_ACTTAB_1, which gave the rows that emit these class tables (constructors, `Clone()` functions, one destructor) the whole tables. 28 rows: the 23 deleting destructors, 3 constructor rows that change their text again (0x007ED700, 0x0084C9A0, 0x008C9860), and 2 more constructor rows (0x00693C70, 0x006A0D50). No shared header and no compiler flag changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`) at 3d70b657ed, gated at 741a1eb7e9.

**Exceptions first: three constructor rows, landed with C_ACTTAB_1, are edited again: 0x007ED700, 0x0084C9A0, 0x008C9860.** Each of them holds an intelligent pointer to a thing and had its own copy of the classes `CBaseIntelligentPointer` and `CIntelligentPointer`, whose `GetPItem()` was compiled into the object with other bytes than the landed function 0x00A01B50. That stood in the constructor's object only. A thin row takes over the whole object of its constructor, so 0x007ED4E0, 0x0084B540 and 0x008C9690 would each have become a new object with that differing copy, and the build tool refused them. The cure is in the constructor: it now includes `engine/CIntelligentPointer.h` with the existing switches `FABLE_RETAIL_CINTELLIGENTPOINTER` and `FABLE_RETAIL_CINTELLIGENTPOINTER_COPY` in place of its two own classes. The differing copy is gone from both objects. The three constructors keep their names, bytes and calls.

**Exceptions, second: two constructor rows whose object held a used copy that differs, 0x00693C70 and 0x006A0D50.** Both write a class table whose deleting destructor this kit names, and the copy beside the table had another form than Fable.exe:

- 0x00693C70, the first constructor of `CCreatureActionBase`: the copy of `??_GCCreatureActionBase@@UAEPAXI@Z` had the base destructor expanded (48 bytes). Fable.exe calls it (0x0062ED20, 30 bytes). Cure: the class in this file declares `virtual ~CCreatureActionBase();` (0x00693EF0). The class table in the same object had 1 slot and a made-up `v00` in it; 0x0062ED20 would take that table over. The class now lists its 69 virtual functions in table order, with the names and access of Ego_r.pdb and FableWin.pdb, and all slots agree with Fable.exe. The tables of the file's two own pointer classes (`CThingPointer`, `CCreaturePointer`) stay as they are at HEAD, line for line: named open work.
- 0x006A0D50, the copy constructor of `CCreatureAction_UseObject`: the copy of `??_GCCreatureAction_UseObject@@UAEPAXI@Z` called the destructor (30 bytes). Fable.exe has it expanded (0x006A0880, 43 bytes). Cure: the switch `FABLE_RETAIL_CCREATUREACTION_USEOBJECT_IMPLICIT_DTOR`, which `engine/CCreatureAction_UseObject.h` has already: the class then has no destructor written in the source, and the compiler makes it.

Both copies equal Fable.exe now. The two constructors keep their bytes and calls; no other function came, left or changed in the two objects.

**The other 23 rows have one plain pattern, without exception.** The row had a hand-written function; now its source is one `#include` of the row that emits the class table, and its function is the copy that the compiler writes there together with the table. That row is:

- the class's constructor for 18 of the 23;
- the class's `Clone()` for 0x008C96F0, 0x008CC450, 0x00916610 and 0x009538B0 (0x008C9930, 0x008CC5A0, 0x00916710, 0x00953A80), which makes a new object and so stores the table;
- the destructor for 0x0062ED20: 0x00693EF0 is `??1CCreatureActionBase@@UAE@XZ`, a full function of its own in Fable.exe, and the deleting destructor calls it there too.

**The names stand in one PDB name set each as `??_G`** (table, column "PDB"). In every case a second PDB has the same function of the same class in its `??_E` form, the vector deleting destructor (column "`??_E` in"). Fable.exe has one function for both.

## 1. What changes, and why

**Problem.** Fable.exe has these 23 functions in slot 0 of the class tables. They were landed as free functions with made-up names, and each called a destructor that was declared by hand. The tables that the constructors emit since C_ACTTAB_1 name them `??_G...@@UAEPAXI@Z`, so a link would have found no landed function for slot 0.

**Change.** The compiler makes a deleting destructor wherever it emits the class table. The objects of the 23 included rows hold it, with the bytes and the calls of Fable.exe, so nothing has to be written by hand any more.

| Row | Name at HEAD | Name now | PDB | `??_E` in | Class table, slot 0 | Row it includes | Bytes |
|---|---|---|---|---|---|---|---|
| 0x0062ED20 | `?CCreatureActionBase_scalar_deleting_destructor@@YIPAXPAVCCreatureActionBase@@HI@Z` | `??_GCCreatureActionBase@@UAEPAXI@Z` | FableWin | Ego_d | 0x01259D24 | 0x00693EF0 | 30 |
| 0x006A0880 | `?CCreatureAction_UseObject_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_UseObject@@UAEPAXI@Z` | FableWin | Ego_d | 0x0125CEFC | 0x0069F230 | 43 |
| 0x007ED4E0 | `?CCreatureAction_GiveMoneyToThing_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_GiveMoneyToThing@@UAEPAXI@Z` | FableWin | Ego_d | 0x0127139C | 0x007ED700 | 43 |
| 0x0084AAE0 | `??_GCPhysicsMeshInfo_Derived_0084aae0@@QAEPAXI@Z` | `??_GCCreatureAction_PlayIntoLoopOutOfAnimation@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x01273B2C | 0x0084C3E0 | 54 |
| 0x0084AC40 | `?CCreatureAction_ShopkeeperGetOut_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ShopkeeperGetOut@@HI@Z` | `??_GCCreatureAction_ShopkeeperGetOut@@UAEPAXI@Z` | FableWin | Ego_d | 0x01273FCC | 0x0084C170 | 30 |
| 0x0084B540 | `?CCreatureAction_PickUpThingAtTable_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PickUpThingAtTable@@UAEPAXI@Z` | Ego_d | FableWin | 0x012753E4 | 0x0084C9A0 | 43 |
| 0x008550C0 | `?CCreatureAction_SpiritHitResponse_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SpiritHitResponse@@HI@Z` | `??_GCCreatureAction_SpiritHitResponse@@UAEPAXI@Z` | FableWin | Ego_d | 0x01275B34 | 0x008551C0 | 30 |
| 0x00855D20 | `?CCreatureAction_BlockBase_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BlockBase@@HI@Z` | `??_GCCreatureAction_BlockBase@@UAEPAXI@Z` | Ego_d | FableWin | 0x01275F3C | 0x00855EE0 | 30 |
| 0x0085BC40 | `?CCreatureActionHero180RunningTurn_scalar_deleting_destructor@@YIPAXPAVCCreatureActionHero180RunningTurn@@HI@Z` | `??_GCCreatureActionHero180RunningTurn@@UAEPAXI@Z` | FableWin | Ego_d | 0x0127655C | 0x0085BCE0 | 30 |
| 0x008C00E0 | `?CCreatureAction_Ambush_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_Ambush@@HI@Z` | `??_GCCreatureAction_Ambush@@UAEPAXI@Z` | Ego_d | FableWin | 0x0127FF14 | 0x008C0300 | 30 |
| 0x008C9690 | `??_GCBase_0062e900_Derived_008c9690@@QAEPAXI@Z` | `??_GCCreatureAction_BanditKingStuck@@UAEPAXI@Z` | FableWin | Ego_r | 0x01281C54 | 0x008C9860 | 54 |
| 0x008C96F0 | `?CCreatureAction_BanditKingStuckGetHit_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_BanditKingStuckGetHit@@UAEPAXI@Z` | Ego_d | FableWin | 0x01281EE4 | 0x008C9930 | 43 |
| 0x008CC450 | `?CCreatureAction_SummonerLightningOrbInto_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_SummonerLightningOrbInto@@UAEPAXI@Z` | Ego_d | FableWin | 0x012830EC | 0x008CC5A0 | 43 |
| 0x008CED20 | `?CCreatureAction_CastAssassinRush_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_CastAssassinRush@@UAEPAXI@Z` | Ego_r | FableWin | 0x01284254 | 0x008CEF50 | 43 |
| 0x008CED50 | `?CCreatureAction_CastBattleCharge_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastBattleCharge@@HI@Z` | `??_GCCreatureAction_CastBattleCharge@@UAEPAXI@Z` | FableWin | Ego_d | 0x0128439C | 0x008CF020 | 30 |
| 0x008CED90 | `??_GCBase_0062e900_Derived_008ced90@@QAEPAXI@Z` | `??_GCCreatureAction_BattleChargeImpact@@UAEPAXI@Z` | FableWin | Ego_d | 0x01284664 | 0x008CF0F0 | 54 |
| 0x008CEDD0 | `??_GCBase_0062e900_Derived_008cedd0@@QAEPAXI@Z` | `??_GCCreatureAction_BattleChargeMiss@@UAEPAXI@Z` | FableWin | Ego_r | 0x012847C4 | 0x008CF190 | 54 |
| 0x008D60F0 | `?CCreatureAction_FireMissileTest_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_FireMissileTest@@UAEPAXI@Z` | FableWin | Ego_d | 0x01285544 | 0x008D63F0 | 43 |
| 0x008E4C80 | `?CCreatureAction_ScorpionTailWithdraw_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionTailWithdraw@@HI@Z` | `??_GCCreatureAction_ScorpionTailWithdraw@@UAEPAXI@Z` | Ego_d | FableWin | 0x01286334 | 0x008E4F20 | 30 |
| 0x008E4CA0 | `?CCreatureAction_ScorpionTailPlunge_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionTailPlunge@@HI@Z` | `??_GCCreatureAction_ScorpionTailPlunge@@UAEPAXI@Z` | FableWin | Ego_d | 0x01286494 | 0x008E4F90 | 30 |
| 0x008F56E0 | `?CCreatureAction_DragonSwoop_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonSwoop@@HI@Z` | `??_GCCreatureAction_DragonSwoop@@UAEPAXI@Z` | Ego_d | FableWin | 0x012887D4 | 0x008F57F0 | 30 |
| 0x00916610 | `?CCreatureAction_PickUpGoods_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PickUpGoods@@UAEPAXI@Z` | FableWin | Ego_d | 0x0128FBF4 | 0x00916710 | 43 |
| 0x009538B0 | `?CCreatureAction_DragonRearUpFull_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_DragonRearUpFull@@UAEPAXI@Z` | FableWin | Ego_d | 0x01293404 | 0x00953A80 | 43 |

**The included rows (thin rows after this kit).** Each of the 23 rows is included by its one row above. No other landed row includes one of them, and no row includes one of the 23.

**Effect, measured on the objects before and after** (every section except debug data): each of the 23 objects now also holds what the included row's object holds. The row's own function keeps its bytes. Each object loses the hand-written function under its made-up name; 0x0084AAE0, 0x008C9690, 0x008CED90 and 0x008CEDD0 also lose the destructor of a hand-written class and a helper function. The three constructors' objects each lose two copies, `GetPItem` and `SetPItem` of `CIntelligentPointer<CThing>` (5 bytes each), and nothing else. In the objects of 0x00693C70 and 0x006A0D50 only the deleting destructor changes, and in the first the class table. The new copies are the constructor's; the check of used copies below finds none that differs from its landed function and was not in the constructor's object before.

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv`: the new names. In Fable.exe nothing calls the 23 directly: each stands in its class table only, so no caller changes, and no line of `reloc_bindings.tsv` names them.

**Comments.** Every row has a `// Leaf:` comment with its new name and a `// Name:` line with the PDB.

## 2. Evidence

- **Class and slot**: each address is slot 0 of the class table in the table above (`rebuild/manifest/rtti-vtables-full.tsv`, with the class's RTTI name).
- **Bytes and calls**: the copy in the included row's object equals Fable.exe at the row's address, call targets included.
- Checks before the gate, with the kit applied at 5541af3fae: pre-check PASS; step 4: 29 of 29 rows; step 4c: 105 references, 0 BAD, 1 stand-in names as at HEAD; step 4d: 28 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Class tables, gate step 6: 27 OK, 1 BETTER. Behaviour tests, `logs/kit_tests.log`: 28 rows, 0 not PASS.

## 3. Counts by list entry

- The 23 are the slot-0 functions that the table rows of C_ACTTAB_1 name. C_ACTTAB_1 listed them as open. 15 of them stand in `name_risk/research/editors/ROWS_TABLES_B.tsv`; 8 more were added because the tables of C_ACTTAB_1 name them: 0x00855D20, 0x008C00E0, 0x008C9690, 0x008CC450, 0x008E4C80, 0x008E4CA0, 0x00916610, 0x009538B0. The 5 constructor rows close no entry.

## 4. Not checked, and left out

- The other deleting destructors of creature actions need a name for their destructor first, or a constructor row without its whole class table yet; they come in later kits.
- The order of functions in a linked image was not looked at.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: 23 deleting destructors of creature actions come from the compiler (C_ACTTAB_2)`
- Body: `The class tables of these actions name a deleting destructor in slot 0, but the functions were landed by hand under made-up names. The objects of 23 other rows (constructors, four Clone functions, one destructor) already hold the compiler's own, equal to Fable.exe, so the 23 rows include those now and take the PDB names. Three constructors use the shared pointer class in place of their own copy of it, and two more get the deleting destructor in the form of Fable.exe. No function changes a byte.`
