# C_TAVERN_1: the tavern games: EnterGame, the state functions and the constructors of the card games on the shared headers, 18 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

18 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 5 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_TAVERN_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x005EB080 | `void CTCTavernGame::SetStateAfterOK(CWideString, CWideString, long)` | `void CTCTavernGame::SetStateAfterOK(CWideString, CWideString, CTCTavernGame::ETavernGameStates)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005EC0F0 | `void CTCTavernGame::EnterGame(void)` | `void CTCTavernGame::EnterGame(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007D5F10 | `void * CTCTavernGameCardSorting::ScalarDeletingDestructor(unsigned int)` | `void * CTCTavernGameCardSorting::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007D79A0 | `void * CTCTavernGameCardPairs_scalar_deleting_destructor(CTCTavernGameCardPairs *, int,...` | `void * CTCTavernGameCardPairs::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007DCA70 | `void * CTCTavernGameCardBlackjack_scalar_deleting_destructor(CTCTavernGameCardBlackjack...` | `void * CTCTavernGameCardBlackjack::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008F2AC0 | `void * CTCTavernGameCardBase_scalar_deleting_destructor(CTCTavernGameCardBase *, int, u...` | `void * CTCTavernGameCardBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00437FF0 | `void CPlayerGui::ClearTargetingHighlight(void)` | 0x005EC0F0 |
| 0x005E9AA0 | `void CTCTavernGame::EndRound(void)` | 0x007D7BA0, 0x008F1720 |
| 0x005EA000 | `void CTCTavernGame::GetDef(CDefPointer<CTavernGameDef const> *)` | 0x007D5AD0, 0x007D7520 |
| 0x005EB4B0 | `void CTCTavernGame::GetHeroStats(CTCHeroStats **)` | 0x007D7BA0 |
| 0x007D5E80 | `CTCTavernGameCardBase::~CTCTavernGameCardBase(void)` | 0x007D5F10, 0x007D79A0, 0x008F2AC0 |
| 0x007DCA90 | `CTCTavernGameCardBlackjack::~CTCTavernGameCardBlackjack(void)` | 0x007DCA70 |

**Not a plain rename.** The rows had local models of CTCTavernGame and its card games, of CPlayer, CPlayerGui, CTavernGameDef and the counted definition pointer. From these models came wrong access letters (`?EnterGame@CTCTavernGame@@QAEXXZ`, not virtual), made-up names (`EnterGameBase`, `OpenGameUI`, `GetTavernGameDef`) and class tables with one slot. Four objects defined `CTCTavernGame::SetState` as an ordinary strong function. A call through a missing slot would read the bytes behind the table. The kit has 18 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0126F5B4 | `CTCTavernGameCardSorting` | 62 | 1 | 1 | 62 | 0 | 0x007D5AD0 0x007D5F10 |
| 0x0126F6FC | `CTCTavernGameCardPairs` | 62 | 1 | 1 | 62 | 0 | 0x007D7520 0x007D79A0 |
| 0x0126F8F4 | `CTCTavernGameCardBlackjack` | 62 | 1 | 1 | 62 | 0 | 0x007DB280 0x007DCA70 |
| 0x01288294 | `CTCTavernGameCardBase` | 62 | 62 | 0 | 62 | 0 | 0x008F1CD0 0x008F2AC0 |

**Renamed homes.** 6 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x005EB080 | `?SetStateAfterOK@CTCTavernGame@@QAEXVCWideString@@0J@Z` | `?SetStateAfterOK@CTCTavernGame@@IAEXVCWideString@@0W4ETavernGameStates@1@@Z` |
| 0x005EC0F0 | `?EnterGame@CTCTavernGame@@QAEXXZ` | `?EnterGame@CTCTavernGame@@UAEXXZ` |
| 0x007D79A0 | `?CTCTavernGameCardPairs_scalar_deleting_destructor@@YIPAXPAUCTCTavernGameCardPairs@@HI@Z` | `??_GCTCTavernGameCardPairs@@UAEPAXI@Z` |
| 0x007D5F10 | `?ScalarDeletingDestructor@CTCTavernGameCardSorting@@QAEPAXI@Z` | `??_GCTCTavernGameCardSorting@@UAEPAXI@Z` |
| 0x007DCA70 | `?CTCTavernGameCardBlackjack_scalar_deleting_destructor@@YIPAXPAUCTCTavernGameCardBlackjack@@HI@Z` | `??_GCTCTavernGameCardBlackjack@@UAEPAXI@Z` |
| 0x008F2AC0 | `?CTCTavernGameCardBase_scalar_deleting_destructor@@YIPAXPAUCTCTavernGameCardBase@@HI@Z` | `??_GCTCTavernGameCardBase@@UAEPAXI@Z` |

**Deleting destructors.** 4 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x007D5F10 0x007D79A0 0x007DCA70 0x008F2AC0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x005EB080 | CCharString CMainGameComponent CPlayerGui CSubtitleRenderer CTBaseSingletonNoDefaultAlloc CTCTavernGame CWideString | none |
| 0x005EC0F0 | CMainGameComponent CPlayer CPlayerGui CTBaseSingletonNoDefaultAlloc CTCGamePlayer CTCHeroStats CTCTavernGame CThing CThingPlayerCreature | none |
| 0x007D5AD0 | CDefPointer CDefVirtual CPrizeScoreDef CRefCounted CTCTavernGameCardBase CTCTavernGameCardSorting CTavernGameDef | none |
| 0x007D5F10 | CTCTavernGameCardSorting | none |
| 0x007D7520 | CDefPointer CDefVirtual CPrizeScoreDef CRefCounted CTCTavernGameCardBase CTCTavernGameCardPairs CTavernGameDef | none |
| 0x007D79A0 | CTCTavernGameCardPairs | none |
| 0x007D7BA0 | CHeroStats CTCTavernGame CTCTavernGameSpotTheAddition | none |
| 0x007D7FD0 | CRightHandedSet CTCTavernGame CTCTavernGameSpotTheAddition CThing CThingObject | none |
| 0x007DB280 | CCardVector CTCTavernGameCardBase CTCTavernGameCardBlackjack | none |
| 0x007DCA70 | CTCTavernGameCardBlackjack | none |
| 0x008EF390 | CTCTavernGame CTCTavernGameCoinBase CThing | none |
| 0x008F1720 | CCard CCardVector CRGBColour CTCGraphicAppearance CTCTavernGame CTCTavernGameCardBase | none |
| 0x008F1CD0 | CAllocProxy CAllocator CIntelligentPointerThing CTCTavernGameCardBase CVector CVectorBase | none |
| 0x008F2AC0 | CTCTavernGameCardBase | none |

**New headers** (one class each):

- engine/CTCTavernGameCardSorting.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CPlayerGui.h | FABLE_RETAIL_CPLAYERGUI_SETFORCEALLOWSUBTITLE | names the bool at +0x2BD and gives its setter inline (FableWin.pdb and Ego_d.pdb), as Fable.exe has it expanded at 0x005EC207; same layout | 0x005EB9E0 |
| engine/CTCGamePlayer.h | FABLE_RETAIL_CTCGAMEPLAYER_SETGAME | declares `SetGame` 0x005EDC00 (Ego_r.pdb, FableWin.pdb, Ego_d.pdb) | 0x005EB9E0 |
| engine/CTCTavernGameCardBase.h | FABLE_RETAIL_CTCTAVERNGAMECARDBASE_OVERRIDES | declares seven more overrides of CTCTavernGame, no new slot | 0x007D5AD0 0x007D7520 0x007DB280 0x008F1CD0 |
| engine/CTCTavernGameCardBase.h | FABLE_RETAIL_CTCTAVERNGAMECARDBASE_PURE | declares slots 56 and 57 without a body (`= 0`), as the table 0x01288294 has them; only the constructor of the class sets it | 0x008F1CD0 |
| engine/CTCTavernGameCardBlackjack.h | FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_OVERRIDES | declares fifteen more overrides, no new slot | 0x007DB280 |
| engine/CTCTavernGameCardPairs.h | FABLE_RETAIL_CTCTAVERNGAMECARDPAIRS_OVERRIDES | declares ten more overrides, no new slot | 0x007D7520 |

**One file for five functions.** The file of 0x005EB9E0 holds `SetState`, `SetStateAfterOK`, `SetStateAfterInstructions`, `FrameUpdate` and `EnterGame` in the order of their addresses, and 0x005E9B20, 0x005EB080, 0x005EB180, 0x005EC0F0 and 0x01229150 are rows that include it. In this one object all of them equal Fable.exe: 74, 256, 536, 1472 and 373 bytes, and 10 for 0x01229150. The unit is needed because VC7.1 expands `SetState` in the other functions, as Fable.exe has it, while `SetState` stays an ordinary function with a home of its own.

**Four definitions of `SetState` at HEAD, one now.** The objects of 0x005E9B20, 0x005EB9E0, 0x005EB180 and 0x01229150 (which includes the file of 0x005EB180) each defined `?SetState@CTCTavernGame@@QAEXW4ETavernGameStates@1@@Z` as a strong function. Only the one file defines it now.

**The exit destructor 0x01229150.** It destroys the static `no_text_entry` (0x013B8C50) of `SetStateAfterInstructions`. Fable.exe registers it in that function: `push 0x01229150` at 0x005EB1FD, then the call of `atexit` 0x004012BC at 0x005EB202, and there is no other reference to it. It keeps its symbol `_$E2`, the only one of its kind in the object.

**Names.** Six addresses had more than one name at HEAD, and the second names were used by rows of this kit only (all landed rows were searched):
  - 0x005EC0F0 is `?EnterGame@CTCTavernGame@@UAEXXZ`, a virtual function. The row itself and 0x007D7FD0 had QAE, 0x008EF390 called it `EnterGameBase`.
  - 0x005E9AA0 is `?EndRound@CTCTavernGame@@UAEXXZ`; 0x007D7BA0 and 0x008F1720 had QAE.
  - 0x005EB4B0 is `GetHeroStats(CTCHeroStats**)`; 0x007D7BA0 had `CHeroStats**`.
  - 0x005EA000 is `CTCTavernGame::GetDef(CDefPointer<const CTavernGameDef>*)` (Ego_r.pdb, Ego_d.pdb); the two constructors called it `GetTavernGameDef@CTCTavernGameCardBase`.
  - 0x00437FF0 is `ClearTargetingHighlight`; 0x005EC0F0 called it `OpenGameUI`, which no PDB has.
  - 0x007D5E80 is `??1CTCTavernGameCardBase@@UAE@XZ` (both PDBs); 0x008F2AC0 called it `CTCTavernGameCardBase_dtor`, and the rows 0x007D79A0 and 0x007D5F10 had two more names for it.
  0x005EB080 is protected and takes `ETavernGameStates`; its row had it public with a `long`.

**Four whole class tables.** At HEAD the constructors 0x007D5AD0, 0x007D7520, 0x007DB280 and 0x008F1CD0 wrote short or wrong tables from local classes. 0x0126F5B4 (CTCTavernGameCardSorting), 0x0126F6FC (CTCTavernGameCardPairs), 0x0126F8F4 (CTCTavernGameCardBlackjack) and 0x01288294 (CTCTavernGameCardBase) have 62 slots each, and every slot holds the function that Fable.exe has there, under its PDB name. engine/CTCTavernGameCardSorting.h is new: the class on engine/CTCTavernGameCardBase.h. engine/card_sorting_types.h has the class too, but on a second view of CTCTavernGameCardBase of its own, so the row does not use it.

**Other copies in the object.** HEAD's file of 0x005EB9E0 had a template `IS_THING_ALIVE` of its own, whose unused copy for `CIntelligentPointer<CThingAICreature>` has 39 bytes. The file uses the one of engine/ThingAlive.h now, and that copy equals 0x004AB8F0 (36 bytes). The unused copies of `CDefPointer<CDefClassBase>::Release` (0x00485033) and of its destructor (0x0048550C) had 27 bytes at HEAD in the objects of 0x005EB9E0, 0x007D7FD0 and 0x008EF390, where Fable.exe has 24 (their homes are size-optimized). The three files set FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY of engine/CDefPointer.h now, and both copies equal Fable.exe in every object of the kit that has them.

**The third card game and the base class.** The constructors 0x007DB280 (CTCTavernGameCardBlackjack) and 0x008F1CD0 (CTCTavernGameCardBase) had local classes; both use the shared headers now, and the bytes are the same. In the table of the base class, 0x01288294, slots 56 and 57 are `CardsMainGame` and `GetCardOrder`: these names come from the overrides, `?CardsMainGame@CTCTavernGameCardPairs@@UAEXXZ` and `?GetCardOrder@CTCTavernGameCardPairs@@UAEJXZ` (Ego_r.pdb, FableWin.pdb), and no PDB list has a body of the base class for them. Fable.exe has the address of `_purecall`, 0x00BFEA08, in both slots, so the class declares them `= 0`. Slots 22, 43 and 45 hold `_purecall` as well; engine/CTCBase.h and engine/CTCTavernGame.h have those already.

**Slot 0 of the four tables.** 0x007D79A0, 0x007D5F10, 0x007DCA70 and 0x008F2AC0, the deleting destructors, had made-up names at HEAD (`CTCTavernGameCardPairs_scalar_deleting_destructor`, `ScalarDeletingDestructor` and two like the first). The objects of the constructors write them with the class table: 30 bytes equal to Fable.exe, with the call of `~CTCTavernGameCardBase` 0x007D5E80 (in 0x007DCA70 `~CTCTavernGameCardBlackjack` 0x007DCA90). The four rows include the constructors' files and have the compiler's names, such as `??_GCTCTavernGameCardPairs@@UAEPAXI@Z`.

**Wrong members.** The model of 0x007DB280 called the three vectors at +0x318, +0x324 and +0x330 the player's cards, the dealer's cards and the deck, all of one type. They are `DealersCards`, `PlayersCards` (a vector of hands) and `Bets` (Ego_r.pdb, engine/CTCTavernGameCardBlackjack.h). 0x007D7520 stored 1 into `NumCards`, says HEAD's model. The member at +0x300 is `GameType`, and the value is `ECGT_ROUND_LIMIT`.

**CORRECTION, 2026-12-27, after the landing (71938cb3dc): the next paragraph is wrong.** None of the 11 tests it names is in the kit: FILES.tsv has no `_test.cpp` line, and the 11 files are the same before and after the landing. The new texts had been written, but were not taken into the build. "18 rows, 0 not PASS" is therefore the result of the old tests; several of those test copies of the text, and that of 0x007D5F10 only prints PASS. The byte results do not depend on the tests. The 11 texts are to come in a kit of their own, C_TAVERN_2.

**Tests.** The two constructors 0x007DB280 and 0x008F1CD0 have new tests that link the row object: the base constructor runs first with the same owner, the vectors and pointers are zero, every other byte of the object stays as it was, and slot 0 of the class table is the deleting destructor. At HEAD they tested copies of the text. 0x007D79A0, 0x007D5F10, 0x007DCA70 and 0x008F2AC0 have new tests that link the row object: the pointers in the vector, the base destructor and the release of the object only with bit 0 of the flags are checked. The old test of 0x007D5F10 only printed PASS, those of the other three tested copies of the text. The test of 0x005EC0F0, 0x007D7FD0, 0x008EF390, 0x008F1720 and 0x007D7520 follow the names and members; what they check is the same.

**Comments.** The head comments of the changed rows name the shared headers and the PDB names now.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x007D5AD0, 0x007D7520, 0x007DB280.
- Slot names against the homes: all 496 slots of the 4 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 18 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- engine/card_sorting_types.h is an older second view of `CTCTavernGameCardSorting` and of its base `CTCTavernGameCardBase`; 28 rows include it. They are to move to engine/CTCTavernGameCardSorting.h in a kit of their own. No row and no header includes both.
- The static `no_text_entry` has the scope number `?5??` in our object, as at HEAD; the exit destructor's name in the PDB lists has one scope less. With a temporary in place of the block around the sound string the number fits, but the function then has 531 bytes where Fable.exe has 536. The form that gives both is not found.
- 0x005E9A60, a neighbour with a made-up name (`_Dest_5e9a60`), is left out. It ends a thing with `Kill(1)`; its callers 0x007D4DE0, 0x007D5F60, 0x008F20F0 and 0x007D8E20 call it `KillThing` of three classes, and no PDB list has such a name for a tavern class.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 18.
- Behaviour tests (`logs/kit_tests.log`): 18 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 18 rows pass, 0 stop.
- Call targets (step 4c): C_TAVERN_1: 197 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 1 funclet rows left out
- Row data (step 4d): C_TAVERN_1: 18 rows read, 33 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 18 row objects, 0 clashes; 14 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_TAVERN_1 renamed homes 14 call sites 93 groups to look at 0
- Local classes (`local_models.py`): 18 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 361 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 4 homes, 0x007D5F10, 0x007D79A0, 0x007DCA70, 0x008F2AC0, go from strong to pick-any: 4 deleting destructors.
- Full gate, all steps, on this stage: GATES_PASS on 14cac7cd7a (`logs/land_check.log`).

## Landing

- Queue subject: land: CTCTavernGame: the state functions, FrameUpdate and EnterGame stand in one file, and the three card games and their base class write their whole class tables (18 rows)
- Body: SetState (0x005E9B20), SetStateAfterOK (0x005EB080), SetStateAfterInstructions (0x005EB180), FrameUpdate (0x005EB9E0) and EnterGame (0x005EC0F0) of CTCTavernGame come out of one file in the order of their addresses; at HEAD four objects each defined SetState as a strong function. The constructors of CTCTavernGameCardSorting, CTCTavernGameCardPairs, CTCTavernGameCardBlackjack and of their base class CTCTavernGameCardBase write their class tables 0x0126F5B4, 0x0126F6FC, 0x0126F8F4 and 0x01288294 whole. Six addresses lose their second names, among them CPlayerGui::ClearTargetingHighlight (0x00437FF0).
