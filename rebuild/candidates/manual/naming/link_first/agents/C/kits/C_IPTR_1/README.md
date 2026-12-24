# C_IPTR_1: ten constructors and six destructors leave shared stand-in names; the spot-the-addition tavern game gets its class table

Account C kit (builder CB3), built from B's hand-over: draft B_IPTR_1 of account B (`agents/B/state/HANDOVER_2026-12-23/B_IPTR_1`, sheets IPTR_CTORS (engine half), MEMBERHOMES_1 and SPOTADDITION_DTOR). Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`).
Built at 0adf0e430e, on one throwaway commit that held only the new header and the three lines of `NOHOME_BOOK.tsv`, because the builder takes no new header; the commit was never pushed and is dropped. `FILES.tsv` adds the header. Gated at 4e5db82f95.

**Changed against B's patch.**
- `engine/CAIStateGroup_MinionGuardReactToPlayerWithWeapon.h`: the static assert keeps the line number of HEAD (`FABLE_STATIC_ASSERT_AT(23, ...)`). The assert's type name holds its line number, so B's added lines had changed the text of 0x00939ED0, a row outside the kit.
- 0x0092FAB0 sets `FABLE_RETAIL_MINION_INTERACTION_UPDATE_PASS29` (`engine/CWorld.h`, `engine/CTCWife.h`). Its copy of `CWorld::IsPerformingRegionLoad` is used and had 24 bytes; it equals the home 0x0048DB13 (22 bytes) now.
- The record files (`CATALOG_EDITS.tsv`, `ORACLE_EDITS.tsv`, `DESCRIPTIVE.tsv`) are new. B_VECCLEAR_3, which B's text waits for, has landed.

**Problem.** Nine converting constructors all carried the name of the copy constructor of `CIntelligentPointer<const CThing>` (its home is 0x00654D58), and the rows of six destructors, one `Copy` and one tavern game method carried names of other classes. A link took one body for all of them, or left the callers' right names open.

**Rows (26)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x007C2930 | copy constructor of `CIntelligentPointer<const CThing>` | constructor from `CIntelligentPointer<CThing>&` | FableWin.pdb; 36 landed objects emit it |
| 0x0090DEA0 | the same | from `CIntelligentPointer<CThingAICreature>&` | FableWin.pdb; by exclusion among the ten bodies (see Names) |
| 0x00910BB0 | the same | from `CIntelligentPointer<const CThingCreatureBase>&` | FableWin.pdb and its neighbour 0x00910BE0 |
| 0x00911600 | the same | from `CIntelligentPointer<const CThingGameObject>&` | FableWin.pdb and its neighbour 0x00911630 |
| 0x00926660 | the same | from `CIntelligentPointer<const CThing>&`, the template beside the copy constructor | FableWin.pdb and Ego_r.pdb; stands with the sort helpers |
| 0x00930D20 | the same | from `CIntelligentPointer<CThingPlayerCreature>&` | FableWin.pdb; 0x00932B50 and 0x009334F0 bind it |
| 0x00935500 | the same | from `CIntelligentPointer<const CThingPlayerCreature>&` | FableWin.pdb and its neighbour 0x00935530 |
| 0x00935A40 | the same | from `CIntelligentPointer<CThingObject>&` | FableWin.pdb and its neighbour 0x00935A80 |
| 0x00936860 | the same | from `CIntelligentPointer<CThingDeadCreature>&` | FableWin.pdb and its neighbours 0x00936750, 0x00936910 |
| 0x0092FAB0 | (caller) | binds 0x00930D20 under the new name; one more switch (above); own name unchanged | |
| 0x0093A080 | (caller, on local models) | binds 0x00930D20 and `AIAction_MoveToThingProximity` 0x0097E380 by their PDB names, on the shared headers; own name unchanged | Ego_r.pdb and FableWin.pdb |
| 0x00419352 | `Pair::Destroy` | `CNetworkClient::~CNetworkClient` | FableWin.pdb; 0x00418B7A binds it |
| 0x00419764 | `CTCInventoryItem_OnDie` | `CFrameRateSmoother::~CFrameRateSmoother` | FableWin.pdb; 0x00418B7A binds it |
| 0x00455E59 | `CTCInventoryItem_OnDie` | `CSimVoice::~CSimVoice` | FableWin.pdb; 0x00464B9A binds it |
| 0x0047955B | `OnDie` | `COpinionDeedReactionDef::~COpinionDeedReactionDef` | FableWin.pdb; 0x00479630 binds it |
| 0x00F25F00 | `Forward` | `CArenaCreatureDef::Copy` | Ego_r.pdb and FableWin.pdb; slot 19 of the vftable 0x012FB358 |
| 0x007D8DA0 | `CTCTavernGameSpotTheAddition` constructor | unchanged; ported to the shared header | |
| 0x007D9ED0 | a free function `.._scalar_deleting_destructor` | the class's deleting destructor, thin row of 0x007D8DA0 | FableWin.pdb; slot 0 of the vftable 0x0126F814 |
| 0x007D9EF0 | `CTCInventoryItem_OnDie` | `~CTCTavernGameSpotTheAddition`, thin row of 0x007D8DA0 | FableWin.pdb; its only caller is 0x007D9ED0 |
| 0x007D7B80 | `CTCTavernGame::EndCutFade` (no PDB has it) | `CTCTavernGameSpotTheAddition::NewRound` | Ego_r.pdb and FableWin.pdb; slot 32 of 0x0126F814 |
| 0x005EC8A0 | `CTCTavernGame(CThing*)` | `CTCTavernGame(CThing&)` | Ego_r.pdb and FableWin.pdb; engine/CTCTavernGame.h |
| 0x007D09C0 | `CTCTavernGameShoveHaPenny(CThing*)` | `CTCTavernGameShoveHaPenny(CThing&)`; binds 0x005EC8A0 under the PDB name | Ego_r.pdb and FableWin.pdb; engine/CTCTavernGameShoveHaPenny.h |
| 0x004D5995 | a free function `CTCTavernGameShoveHaPenny_Alloc` | the static member `CTCTavernGameShoveHaPenny::Alloc`; it is the only caller of 0x007D09C0. The class derives from `CTCBase` of the shared engine/CTCBase.h, as in the other landed `Alloc` rows, so the pointer is returned without a cast | Ego_r.pdb and FableWin.pdb; 0x004EE23F binds it |
| 0x005EDA20 | `CTCTavernGame::QuitMidGame`, not virtual, on a class of its own | the same, virtual, on engine/CTCTavernGame.h (no header change) | FableWin.pdb; slot 34 of the vftable 0x012560BC. Nothing calls it, in Fable.exe or in a landed row |
| 0x007D49E0, 0x008F1CD0 | (callers) | bind 0x005EC8A0 under the PDB name; own names unchanged | |

**Class tables.** The object of 0x007D8DA0 held a table 0x0126F814 of one slot under a wrong name; now all 51 slots are retail's. The nine constructors held the one-slot table 0x01237F1C with a wrong name in slot 0; now it is the deleting destructor of the class, with retail's bytes. 0x005EC8A0, 0x007D09C0, 0x007D49E0 and 0x008F1CD0 declare the virtual functions as FableWin.pdb has them, on the shared engine/CTCBase.h: their tables 0x012560BC, 0x0126F2F4, 0x0126F49C (51 slots each) and 0x01288294 (62 slots) had one slot at HEAD; now each slot has the function that retail stores there. The rows of 0x005EC8A0, 0x007D09C0 and 0x007D49E0 emit slot 0, the deleting destructor (30 bytes, equal), booked in `NOHOME_BOOK.tsv`. Those of 0x007D09C0 and 0x007D49E0 call the generated `~CTCTavernGameCoinBase` 0x007D1AA0, as retail; the rows declare it.

**Generated destructors (rule of 2026-12-19, four conditions).** 0x00419352, 0x00419764, 0x00455E59, 0x0047955B and 0x007D9EF0 go from a written stand-in to the compiler-generated destructor.
1. The type records of Ego_r.pdb and of FableWin.pdb both carry the compiler-generated flag for ~CNetworkClient (and for the member class ~CNetworkServer), ~CFrameRateSmoother, ~CSimVoice, ~COpinionDeedReactionDef and ~CTCTavernGameSpotTheAddition.
2. Retail stores no vftable of the class in any of the five bodies.
3. All five match, with the class from its shared header.
4. The names are FableWin.pdb's.

Which class each address belongs to:
- 0x00419352 is `~CNetworkClient`; the landed file name (`CMusicManager_CRegisteredMusicEntry`) comes from an old propagated label. The deleting destructor 0x00419365 calls it, and that one is slot 0 of the vftable 0x0122EDAC, whose RTTI says `.?AVCNetworkClient@@`. The second caller is the landed `~CMainGameComponent` 0x00418B7A, which destroys its member `Client` by this name.
- 0x00419764 is `~CFrameRateSmoother`: called by 0x0041977D and by the same `~CMainGameComponent`, which has the name already. 0x00455E59 is `~CSimVoice`: called by 0x00455E90, by 0x0045C523 for the member of CSimVoicesDef and by the landed 0x00464B9A under this name. 0x0047955B is `~COpinionDeedReactionDef`, bound so by the landed 0x00479630. 0x007D9EF0 is `~CTCTavernGameSpotTheAddition`; its deleting destructor 0x007D9ED0 is in the kit.
- Rows outside the kit that still bind another name: 0x00419365 (`CNetworkClient::Dtor`), 0x0041977D (`CFrameRateSmoother::Dtor`), 0x00455E90 (`CSimVoice_dtor`) and 0x0045C523 (`DestructMember_00455e59`). Account A's editors hold them (RS6 G017 and G018), so these three names stay split until those rows land.

**Headers.** One new, five add-only opt-ins, all off by default.
- engine/CNetworkServer.h: NEW. Ego_r.pdb record: 8 bytes, base CInitBaseClass, no member of its own.
- engine/CNetworkClient.h `FABLE_RETAIL_CNETWORKCLIENT_SERVER_MEMBER`: the member Server with its class.
- engine/CFrameRateSmoother.h `FABLE_RETAIL_CFRAMERATESMOOTHER_IMPLICIT_DTOR`: Times as CArray<float>, no destructor declaration.
- engine/COpinionDeedReactionDef.h `FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_DTOR`: no destructor declaration.
- engine/CAIStateGroup_MinionGuardReactToPlayerWithWeapon.h `FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOPLAYERWITHWEAPON_UPDATE`: declares the three private members that 0x0093A080 calls (0x00939D00, 0x00939D70, 0x00939DD0; both PDBs).
- engine/CArenaCreatureDef.h `FABLE_RETAIL_CARENACREATUREDEF_ASSIGN_DECL`: declares operator= (0x00F25F10).

**Home changes, strong -> pick-any.** The four generated destructors of the first group and the two thin rows. Homes: 0x00419352, 0x00419764, 0x00455E59, 0x0047955B, 0x007D9ED0, 0x007D9EF0 (6).

**Names.** All from PDBs, no descriptive line. FableWin.pdb lists eleven converting constructors of `CIntelligentPointer<const CThing>` from a non-const source; retail keeps ten bodies, one of them landed (0x0091F990). For 0x0090DEA0 the name is the one that is left; the landed 0x0090E5D0 expands the same instance.

**Comments.** 23 rows get a `// Leaf:` line with the full name of today. 0x004D5995, 0x005EDA20, 0x007D7B80, 0x007D8DA0, 0x007D9ED0 and 0x00F25F00 had none, 0x00419352 had the full old name, the other 16 a short name such as `OnDie`. In 0x007D49E0 and 0x007D8DA0 the own name does not change, so only a comment changes there.

**Copies.** B compared the 51 landed objects that emit one of the new constructor names: they hold the same 37 bytes with the same callees.
Three copies differ from their home as at HEAD. Two are of `~CDefPointer<const CTavernGameDef>` (21 bytes, home 0x005ED330 27 bytes), in 0x007D09C0 and 0x007D49E0; nothing in their object refers to them. The third, the deleting destructor of `CIntelligentPointer<CThingAICreature>` in 0x005EC8A0, is used by a class table and is open work (table below).

**Left.** The callers 0x00419365, 0x0041977D, 0x00455E90 and 0x0045C523 bind the destructors under private names, as at HEAD. The libpk half of sheet IPTR_CTORS (0x00C1F540, 0x00C1F640, 0x00C1F720, 0x00C20230, 0x00C350F0, 0x00C35120, 0x00C35160, 0x00C35170): account A holds five of its rows.

**Checks before the gate.** Kit applied at aa7f11bf6b: pre-check PASS; step 4: 26 of 26 rows; step 4c: 263 references, 0 BAD, 1 stand-in names as at HEAD; step 4d: 26 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 26 OK. Behaviour tests, `logs/kit_tests.log`: 26 rows, 0 not PASS. `pdb_sig_check.py` on `HAND.tsv`: 0 names with another PDB signature. All 2,620 rows that see one of the changed headers, directly or through another header, were preprocessed before and after: 5 differ, and all 5 are rows of this kit (0x00419352, 0x00419764, 0x0047955B, 0x0093A080, 0x00F25F00).
Tracker: 12 rows change their state (`EXPECTED_MOVES.tsv`).

**Tests.** 0x007D7B80 has a new test: it links the row's object with recorders for the two callees and checks their order, their object and the state 0x27. The test at HEAD tested a copy of the class, not the row. The other rows keep their landed tests. None includes its row.

**A helper that is not new.** `IsThingAlive` in 0x0093A080 is the `FABLE_FORCEINLINE` helper that the row had at HEAD; it works on the shared pointer class now.

**Local classes.** `local_models.py`: 0 new models.

**Old names in other rows.** `Pair::Destroy` (0x00419352) and `_Forward` (0x00F25F00) are stand-in names of several functions, so the gate finds their text in 9 and 37 landed rows outside the kit. All 46 were compiled as they stand: 10 define the name as their own function at another address, 36 do not have it, and none refers to it. `RESIDUAL_OK.tsv` says so, the list is `logs/RESIDUAL_PROOF.txt`.

**Not checked.** The order of functions in a linked image. 

## Copies that differ from their landed function at HEAD already

The kit changes none of these 3 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 1 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 2.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z` | 0x004D6931 | 1: 0x005EC8A0 | 0x005EC8A0 |
| `??1?$CDefPointer@$$CBVCTavernGameDef@@@@QAE@XZ` | 0x005ED330 | 2: 0x007D09C0 0x007D49E0 | none |

## Landing

- Queue subject: `land: nine smart-pointer constructors, six destructors and the spot-the-addition tavern game take their PDB names (C_IPTR_1)`
- Body: `Nine converting constructors shared the name of one copy constructor, and six destructors had names of other classes. They take the names of FableWin.pdb and Ego_r.pdb, CTCTavernGame and CTCTavernGameShoveHaPenny take a CThing& as in retail, and the class tables of the tavern games name retail's functions. 26 rows, one new header, add-only switches in five headers. From account B's hand-over.`
