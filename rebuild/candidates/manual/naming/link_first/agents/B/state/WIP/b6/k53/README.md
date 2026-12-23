# B_SH_LISTBASE_2: 27 rows, thirteen more list base destructors on the shared STLport list, and the rows that call them

Account B link-first kit (B6), sheet SH_LISTBASE, second part after B_SH_LISTBASE_1. Built at __BASE__. Gated at __GATED__. No header edit.

**Problem.** Bodies of STLport's `~_List_base` still stand under wrong or shared names: `SortTreeRecursively_00436900` (0x006153C0), `OnReadFinished` (0x005BB5AE and 0x005F8908 define the same symbol) and `~list` (six homes). Their callers bind private list types.

**Fix.**
- **Homes of 62 bytes** (the clear loop inline): 0x006153C0, 0x0090B7D0, 0x00936910, 0x009C6730, 0x009C67D0 and 0x00A16CB0 are explicit instantiations of `std::_List_base<T>::~_List_base` from stlport/fable_containers.h, as in B_SH_LISTBASE_1.
- **Homes of 23 or 25 bytes** (clear is called): 0x0053C9BC, 0x005BB5AE, 0x005F8908, 0x0065F1FA, 0x0065F300, 0x00660611 and 0x00A17570. The same, with clear declared only.
- **0x005F8197** is the clear of the list of 0x005F8908 and becomes `_List_base<EHeroAbility>::clear`.
- **Callers.** Thirteen rows use the shared list in place of a local one, and call the base destructor by name: 0x00558B30, 0x005FBD90, 0x0065B598, 0x006866F0, 0x006FE780, 0x007E7030, 0x008FAA80, 0x0090AA40, 0x00936C70, 0x009C6DE0, 0x00A175A0, 0x01228E44 and 0x01229260.
  0x0090AA40 keeps its own small list model and only gets the base class in it.

**Names.**
- The body is `~_List_base`, not `~list`: `~list() { }` is empty in STLport 4.6 and every caller goes straight to the body. The FableWin.pdb name `~list<NUISystem::CList*>` belongs to the wrapper of a build that does not inline it.
- Element types:

| Home | Element | Evidence |
|---|---|---|
| 0x0053C9BC | NUISystem::CList* | static CList::GPreviousSelected (FableWin.pdb accessor); the atexit thunk 0x01228E44 is the only reference |
| 0x005BB5AE | CDefPointer<const CAppearanceModifierDef> | the landed caller 0x005B4EBA binds this name |
| 0x005F8908, 0x005F8197 | EHeroAbility | the landed callers 0x005EEFF2 and 0x005F1B10 bind 0x005F8908 by this name |
| 0x006153C0 | CThingMarker* | the list 0x005FBD90 fills through GetAllLeafThings<CThingMarker> |
| 0x0065F1FA, 0x0065F300, 0x00660611 | CIntelligentPointer<CThingObject>, CIntelligentPointer<CThingMarker>, CCountedPointer<CVillageTaskHorn> | members VillageCrops, VillageMarkers and HornTasks of CTCVillage in Ego_r.pdb, destroyed by 0x0065B598 |
| 0x0090B7D0 | LHNetworkLib::DatagrammPacket* | LSocketServer::ListOfUDPDatagramms |
| 0x00936910 | CThingDeadCreature* | the local list 0x00936C70 fills through GetAllThingsInRoughArea<CThingDeadCreature> |
| 0x009C6730, 0x009C67D0 | CFileInstaller::CPendingWrite, CFileInstaller::CActiveRead* | CActiveFile::PendingWrites and PendingDecompression in Ego_r.pdb |
| 0x00A16CB0, 0x00A17570 | pair<long, const CNavigatorBase*>, CNavQuadTreeMap | CNavigatorQueueManager::Navigators and CNavigatorManager::QuadTrees in Ego_r.pdb |

The three names of 0x005BB5AE, 0x005F8908 and 0x005F8197 rest on their callers' text alone, so each has a line in descriptive_names.tsv (one-source:caller-binding). The bytes do not show the element type.

**Home changes.** Strong to pick-any, bytes unchanged. Homes: 0x005BB5AE, 0x005F8197, 0x005F8908, 0x006153C0, 0x0065F1FA, 0x0065F300, 0x00660611 and 0x00A17570, instances of a shared template. The other six were pick-any before.
Every landed row that defines one of these names was compiled and compared with its home (`logs/DEFINERS.tsv`, 27 pairs). All are identical.

**Tests.** The fourteen homes get a test of the shared function: 0x006153C0 and six more had one that only printed its pass line, and the others tested a copy of the code or called the old name. Each checks which blocks are freed and in what order, and that clear runs once.
The callers' tests are unchanged.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: @C@.

**Left.**
- 0x00729A00 is the deleting destructor of CTCCreatureExpression (FableWin.pdb). The class is abstract in its header, and a row that emits the destructor would also emit the class table with wrong slots. The header needs the table's slots first.
- 0x004792CF (CPersistContext::Transfer of list<COpinionTransientOffset>) has a local list with one template argument. It goes together with the two list traits functions it calls, 0x00479369 and 0x0047931E.
- 0x00456DC0 (~COpinionDeedEffectsDef) needs an implicit destructor in engine/COpinionDeedEffectsDef.h, which also changes its deleting destructor 0x00456DA4. The two follow as a pair.
- 0x004DB5BB, the weapon trail list, comes with its callers in a later kit.
- 0x005FD1D0 has a line in reloc_bindings.tsv for `~list<CThing*>` at 0x006153C0, but calls no such function.
- 0x00616870, 0x00850240 and 0x00A37850 call homes of the first part under stand-in names. Account A holds them.
- 0x0065B598 keeps its own model for VillagePeople, whose destructor is 0x00512890.
- Destructors of other containers still stand under `OnReadFinished`: the trees 0x004DD32B, 0x004DD42F, 0x004DD470 and 0x004E6DF5, and the vectors 0x0045BBB7, 0x0046324A, 0x004F962F, 0x00471DF4 and 0x004940E3.

**Moves.** EXPECTED_MOVES.tsv (@M@).

## Landing
- Queue subject: `land: 27 rows, thirteen list destructors become std::_List_base<T>::~_List_base and thirteen callers use the shared list, @M@ tracker moves`
- Body: `Link-first (account B, B6, kit B_SH_LISTBASE_2): thirteen list base destructors and one clear that stood under stand-in or shared names become instances of the shared STLport list, and their callers bind them by name in place of private list types. Leaves unchanged; no header edit. Built at __BASE__.`
