# B_IPTR_1: ten constructors and six destructors leave shared stand-in names; the spot-the-addition tavern game gets its class table

Account B link-first kit (B7), from sheets IPTR_CTORS (engine half), MEMBERHOMES_1 and SPOTADDITION_DTOR. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_IPTR_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__, on one throwaway commit that held only the new header (the builder takes no new header; the commit was never pushed and is dropped; pre-checks and gate run on plain FullDecomp, `FILES.tsv` adds the header). Gated at __GATED__. B_VECCLEAR_3 must be landed first: the edit of engine/COpinionDeedReactionDef.h stands on its text.

**Problem.** Nine converting constructors all carried the name of the copy constructor of `CIntelligentPointer<const CThing>` (its home is 0x00654D58), and the rows of six destructors, one `Copy` and one tavern game method carried names of other classes. A link took one body for all of them, or left the callers' right names open.

**Rows (23)**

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
| 0x0092FAB0 | (caller) | binds 0x00930D20 under the new name; own name unchanged | |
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
| 0x007D09C0, 0x007D49E0, 0x008F1CD0 | (callers) | bind 0x005EC8A0 under the PDB name; own names unchanged | |

**Class tables.** The object of 0x007D8DA0 held a table 0x0126F814 of one slot under a wrong name; now all 51 slots are retail's. The nine constructors held the one-slot table 0x01237F1C with a wrong name in slot 0; now it is the deleting destructor of the class, with retail's bytes. The tables of 0x005EC8A0, 0x007D09C0, 0x007D49E0 and 0x008F1CD0 stay as at HEAD.

**Generated destructors (rule of 2026-12-19, four conditions).** 0x00419352, 0x00419764, 0x00455E59, 0x0047955B and 0x007D9EF0 go from a written stand-in to the compiler-generated destructor.
1. The type records of Ego_r.pdb and of FableWin.pdb both carry the compiler-generated flag for ~CNetworkClient (and for the member class ~CNetworkServer), ~CFrameRateSmoother, ~CSimVoice, ~COpinionDeedReactionDef and ~CTCTavernGameSpotTheAddition.
2. Retail stores no vftable of the class in any of the five bodies.
3. All five match, with the class from its shared header.
4. The names are FableWin.pdb's.

**Headers.** One new, four add-only opt-ins, all off by default.
- engine/CNetworkServer.h: NEW. Ego_r.pdb record: 8 bytes, base CInitBaseClass, no member of its own.
- engine/CNetworkClient.h `FABLE_RETAIL_CNETWORKCLIENT_SERVER_MEMBER`: the member Server with its class.
- engine/CFrameRateSmoother.h `FABLE_RETAIL_CFRAMERATESMOOTHER_IMPLICIT_DTOR`: Times as CArray<float>, no destructor declaration.
- engine/COpinionDeedReactionDef.h `FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_DTOR`: no destructor declaration.
- engine/CArenaCreatureDef.h `FABLE_RETAIL_CARENACREATUREDEF_ASSIGN_DECL`: declares operator= (0x00F25F10).

**Home changes, strong -> pick-any.** The four generated destructors of the first group and the two thin rows. Homes: 0x00419352, 0x00419764, 0x00455E59, 0x0047955B, 0x007D9ED0, 0x007D9EF0 (6).

**Names.** All from PDBs, no descriptive line. FableWin.pdb lists eleven converting constructors of `CIntelligentPointer<const CThing>` from a non-const source; retail keeps ten bodies, one of them landed (0x0091F990). For 0x0090DEA0 the name is the one that is left; the landed 0x0090E5D0 expands the same instance.

**Copies.** `logs/ALLCOPIES.txt`. The 51 landed objects that emit one of the new constructor names hold the same 37 bytes with the same callees (compared one by one). Copies of 0x007D09C0, 0x007D49E0 (~CDefPointer<const CTavernGameDef>, 21 bytes, home 0x005ED330, not called) and 0x0092FAB0 (CWorld::IsPerformingRegionLoad, 24 bytes, home 0x0048DB13) differ from their home; all three stand in the same bytes at HEAD. No PK_DEBT line. __OUTSIDE__

**Left.** The callers 0x00419365, 0x0041977D, 0x00455E90 and 0x0045C523 bind the destructors under private names, as at HEAD. 0x007D09C0's own name still takes CThing* (the PDBs have CThing&). The libpk half of sheet IPTR_CTORS (0x00C1F540, 0x00C1F640, 0x00C1F720, 0x00C20230, 0x00C350F0, 0x00C35120, 0x00C35160, 0x00C35170): account A holds five of its rows.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** 0x007D7B80 has a new test: it links the row's object with recorders for the two callees and checks their order, their object and the state 0x27. The test at HEAD tested a copy of the class, not the row. The other rows keep their landed tests. None includes its row.

## Landing

- Queue subject: land: B_IPTR_1, nine smart-pointer constructors, six destructors and the spot-the-addition tavern game take their PDB names
- Body: 23 rows, one new header, add-only opt-ins in four headers. After B_VECCLEAR_3.
