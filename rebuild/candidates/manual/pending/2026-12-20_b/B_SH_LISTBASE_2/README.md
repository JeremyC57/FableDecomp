# B_SH_LISTBASE_2: 23 rows, ten more list base destructors on the shared STLport list, and the rows that call them

Account B link-first kit (B6), sheet SH_LISTBASE, second part after B_SH_LISTBASE_1. Built at 5023888ada. Gated at bb7e5db7a0. No header edit.

**Problem.** Bodies of STLport's `~_List_base` still stand under wrong or shared names: `SortTreeRecursively_00436900` (0x006153C0), `OnReadFinished` (0x005BB5AE and 0x005F8908 define the same symbol) and `~list` (three homes). Their callers bind private list types.

**Fix.**
- **Homes of 62 bytes** (the clear loop inline): 0x006153C0, 0x00936910 and 0x00A16CB0 are explicit instantiations of `std::_List_base<T>::~_List_base` from stlport/fable_containers.h, as in B_SH_LISTBASE_1.
- **Homes of 23 or 25 bytes** (clear is called): 0x0053C9BC, 0x005BB5AE, 0x005F8908, 0x0065F1FA, 0x0065F300, 0x00660611 and 0x00A17570. The same, with clear declared only.
- **0x005F8197** is the clear of the list of 0x005F8908 and becomes `_List_base<EHeroAbility>::clear`.
- **Callers.** Twelve rows use the shared list in place of a local one, and call the base destructor by name: 0x00558B30, 0x005FBD90, 0x0065B598, 0x006866F0, 0x006FE780, 0x007E7030, 0x008FAA80, 0x00936C70, 0x00A175A0, 0x0121A6AC, 0x01228E44 and 0x01229260.
- **0x0121A6AC** is the initializer of the static CList::GPreviousSelected and the partner of 0x01228E44. It referred to 0x0053C9BC as `~list`.
- **One stale line** goes from reloc_bindings.tsv: `??1?$list@PAVCThing@@@@QAE@XZ 006153c0 005fd1d0`. The object of the landed 0x005FD1D0 has no such reference, retail 0x005FD1D0 has no call to 0x006153C0, and no other line has this spelling. 0x005FD1D0 is not edited.

**Names.**
- The body is `~_List_base`, not `~list`: `~list() { }` is empty in STLport 4.6 and every caller goes straight to the body. Retail also has the empty wrappers, as 5-byte jumps to these bodies (table under Copies); FableWin.pdb's `~list<NUISystem::CList*>` is such a wrapper.
- Element types:

| Home | Element | Evidence |
|---|---|---|
| 0x0053C9BC | NUISystem::CList* | static CList::GPreviousSelected (FableWin.pdb accessor); the atexit thunk 0x01228E44 is the only reference |
| 0x005BB5AE | CDefPointer<const CAppearanceModifierDef> | the landed caller 0x005B4EBA binds this name |
| 0x005F8908, 0x005F8197 | EHeroAbility | the landed callers 0x005EEFF2 and 0x005F1B10 bind 0x005F8908 by this name |
| 0x006153C0 | CThingMarker* | the list 0x005FBD90 fills through GetAllLeafThings<CThingMarker> |
| 0x0065F1FA, 0x0065F300, 0x00660611 | CIntelligentPointer<CThingObject>, CIntelligentPointer<CThingMarker>, CCountedPointer<CVillageTaskHorn> | members VillageCrops, VillageMarkers and HornTasks of CTCVillage in Ego_r.pdb, destroyed by 0x0065B598 |
| 0x00936910 | CThingDeadCreature* | the local list 0x00936C70 fills through GetAllThingsInRoughArea<CThingDeadCreature> |
| 0x00A16CB0, 0x00A17570 | pair<long, const CNavigatorBase*>, CNavQuadTreeMap | CNavigatorQueueManager::Navigators and CNavigatorManager::QuadTrees in Ego_r.pdb |

The three names of 0x005BB5AE, 0x005F8908 and 0x005F8197 rest on their callers' text alone, so each has a line in descriptive_names.tsv (one-source:caller-binding). The bytes do not show the element type.

**Home changes.** Strong to pick-any, bytes unchanged. Homes: 0x005BB5AE, 0x005F8197, 0x005F8908, 0x006153C0, 0x0065F1FA, 0x0065F300, 0x00660611 and 0x00A17570, instances of a shared template. The other three were pick-any before.
Every landed row that defines one of these names was compiled and compared with its home (`logs/DEFINERS.tsv`, 15 pairs). All are identical.

**Tests.** The eleven homes get a test of the shared function: some had one that only printed its pass line, and the others tested a copy of the code or called the old name. Each checks which blocks are freed and in what order, and that clear runs once.
The callers' tests are unchanged.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None.

**Copies.** Differing pick-any copies in the kit rows (one.py NEQ lines with the kit's tables), exactly as at HEAD and not judged in this kit:
- 0x0065B598: `~set<long>` (5 bytes, home 0x004AC8A0) and `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` (home 0x0040F020).
- 0x01229260: `~list<CTCBase*>` (5 bytes, home 0x004CC220). The name keeps its address because other landed rows still bind it.

New copies: each is a 5-byte `jmp ~_List_base<T>` under the name `~list<T>`, and nothing refers to it but its own .debug$F. The kit takes the address of the base destructor away from each of these names.
Retail has the same 5-byte functions, unreferenced and without a landed row. NOHOME_BOOK.tsv books four of them, and the copies equal them:

| Name | Retail | Jumps to | Copies in the kit rows |
|---|---|---|---|
| `~list<CThingMarker*>` | 0x00616840 | 0x006153C0 | 0x005FBD90 |
| `~list<CThingDeadCreature*>` | 0x00936A20 | 0x00936910 | 0x00936C70 |
| `~list<EOracleMinigameInput>` | 0x007E6FC0 | 0x007E6DC0 | 0x007E7030 |
| `~list<NUISystem::CList*>` | 0x0053CA58 | 0x0053C9BC | 0x01228E44, 0x0121A6AC |

- `~list<EGameAction>` in 0x00558B30 equals its landed row 0x00558B00.
- 0x00A175A0 has `~list<CNavQuadTreeMap>` and `~list<pair<long, const CNavigatorBase*>>`. The names have no address now: retail has no jump to 0x00A17570, and two to 0x00A16CB0 (0x00A16FF0 and 0x00A17100), so the second is not settled.

For 0x005FBD90 and 0x00936C70 the builder's copy check needs its retired-name rule (patch of 2026-12-23 to respell_batch.py, test_retired_copy.py). The gate reads all of them with the kit's tables.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x004CC220 0x007E6DC0 0x00827E40 0x0121A420 0x0121E000 0x0121F2D0 0x01223CC0 0x01223CE0 0x01223EE0 0x01224010 0x012241B0 0x012246E0 0x01224730 0x01224780 0x01224B80 0x01224BA0 0x01224BC0 0x01228C60 0x01228E50 0x01229A10 0x0122A4B0 0x0122A890 0x0122A940 0x0122AD00 0x0122AD20 0x0122AD40.

**Left.**
- 0x00729A00 is the deleting destructor of CTCCreatureExpression (FableWin.pdb). The class is abstract in its header, and a row that emits the destructor would also emit the class table with wrong slots. The header needs the table's slots first.
- 0x004792CF (CPersistContext::Transfer of list<COpinionTransientOffset>) has a local list with one template argument. It goes together with the two list traits functions it calls, 0x00479369 and 0x0047931E.
- 0x00456DC0 (~COpinionDeedEffectsDef) needs an implicit destructor in engine/COpinionDeedEffectsDef.h, which also changes its deleting destructor 0x00456DA4. The two follow as a pair.
- 0x004DB5BB, the weapon trail list, comes with its callers in a later kit.
- 0x009C6730, 0x009C67D0 and their caller 0x009C6DE0 (the lists of CFileInstaller::CActiveFile) wait: the landed 0x009C53A0 is compiled with a higher inline limit, and its copies of `~list<CPendingWrite>` and `~list<CActiveRead*>` hold the whole 62-byte body instead of the 5-byte jump of 0x009C6B50 and 0x009C6BB0.
- 0x0090B7D0 (list<LHNetworkLib::DatagrammPacket*>) and its caller 0x0090AA40 go together with 0x0090B160 (LSocketServer::Think), which binds 0x008F9F50 as `~list<LSocket*>`.
- 0x00616870, 0x00850240 and 0x00A37850 call homes of the first part under stand-in names. Account A holds them.
- 0x0065B598 keeps its own model for VillagePeople, whose destructor is 0x00512890.
- Jumps of the same kind without a landed row: 0x004CC850 (`~list<CTCBase*>`, whose name still stands at 0x004CC220), 0x008FA060 and 0x0090AC01 (to 0x008F9F50), 0x0090B970 (to 0x0090B7D0).
- Destructors of other containers still stand under `OnReadFinished`: the trees 0x004DD32B, 0x004DD42F, 0x004DD470 and 0x004E6DF5, and the vectors 0x0045BBB7, 0x0046324A, 0x004F962F, 0x00471DF4 and 0x004940E3.

**Moves.** EXPECTED_MOVES.tsv (24).

## Landing
- Queue subject: `land: 23 rows, ten list destructors become std::_List_base<T>::~_List_base and twelve callers use the shared list, 24 tracker moves`
- Body: `Link-first (account B, B6, kit B_SH_LISTBASE_2): ten list base destructors and one clear that stood under stand-in or shared names become instances of the shared STLport list, and their callers bind them by name in place of private list types. Leaves unchanged; no header edit. Built at 5023888ada.`
