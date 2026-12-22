# B_SH_LISTBASE_1: 17 rows, nine list base destructors on the shared STLport list, and the rows that call them

Account B link-first kit (B6), link list first. Built at 65835683bf. Gated at ccf96d83de. No header edit.

**Problem.** Nine rows hold the 62-byte STLport list destructor as a strong body under one stand-in name, `SortTreeRecursively_00436900`, copied from a row-local tree model, so every one of them defines the same symbol. Their callers bind other stand-ins
(`CPlayerModeList`, `SParticleList`, `CRetailList`).

**Fix.**
- **Homes.** 0x00436900, 0x0044B970, 0x0048CA60, 0x0055C300, 0x00615420, 0x00729900, 0x00A376A0, 0x00AF6710 and 0x00AF6770 are explicit instantiations of `std::_List_base<T>::~_List_base` from stlport/fable_containers.h,
  in the form of the landed 0x006F09D0.
- **Owners of the lists.** ~CEngineManager 0x00437040, ~CPlayer 0x00488020, ~CClassFactory 0x00A37360 and ~CParticleSystem 0x00AF5900 hold the real `std::list` members and call the base destructor by name. 0x00A377A0 and 0x00A379C0 call it on the
  list at +0x0.
- **Hovered components.** 0x0055BF10 drops its local list and node types for the shared list, and binds the static CHoverable::GAlreadyHovered (0x013B8AD4) and the list's copy constructor 0x0055C4C0 by name. Its copies of 0x0055C300 and 0x0055C4C0 equal
  the homes. 0x01228E50 is the destructor that the compiler registers for that static, and the row now defines the static, as the landed 0x01228E44 does for CList::GPreviousSelected.

**Names.**
- The body is ~_List_base, not ~list: behind each list constructor stands a 5-byte jump to it, and that jump is ~list (`~list() { }` in STLport 4.6). Retail's callers call the body.
- Element types: members CEngineManager::Engines, CPlayer::PlayerModes, CTCCreatureExpression::ExpressionStates and CClassFactory::ClassList in Ego_r.pdb; the landed accessors of CParticleSystem return list<CParticle*> and list<CDecal*>. Five landed rows already bind 0x0048CA60 by its name.
- 0x00615420: retail 0x00877690 fills the list through CTools::GetThingsOfType<CThingBuilding> (0x00878390, PDB name) and destroys it here.
- 0x01228E50: `dynamic atexit destructor for 'NUISystem::CHoverable::GAlreadyHovered'` in Ego_r.pdb and FableWin.pdb; Ego_d.pdb has the static. Its symbol is `_$E2`, the compiler's name for such a destructor in every translation unit, so SELF_MULTI_OK.tsv has one line for it.

**Home changes.** Strong to pick-any, bytes unchanged: 0x00436900, 0x0044B970, 0x0048CA60, 0x0055C300, 0x00615420, 0x00729900, 0x00A376A0, 0x00AF6710 and 0x00AF6770, all instances of a shared template.
Every landed row that defines one of the nine names was compiled and compared with its home (`logs/DEFINERS.tsv`, 83 pairs, 71 of them for 0x0048CA60). All are identical but one, which is at HEAD already: 0x00435530 holds a 25-byte copy of
0x00436900. Nothing in that object refers to it, and the home comes first in catalog order (DIFFCOPY_OK.txt).

**Tests.** The test of 0x00436900 called the stand-in name; it now runs the shared destructor over a list of two nodes and checks what is freed. The test of 0x01228E50 checks that the registered destructor runs once, on the static.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00558AA0 0x005FBD90 0x00615360 0x008501E0 0x00A214C0.

**Left.**
- 0x00616870 calls 0x00615420, and 0x00A37850 calls 0x00A376A0, under stand-in names. Account A holds both; they are not edited. The homes are `~_List_base<CThingBuilding const*>` and `~_List_base<CClass*>` from this kit on.
- 0x006153C0 (~_List_base<CThingMarker*>) with its caller 0x005FBD90, and 0x00936910 (landed as ~list, it is ~_List_base) with 0x00936C70, are not in this kit. The home's copy in 0x005FBD90 differs at HEAD. The changed callers match and hold equal
  copies, but also STLport's 5-byte ~list, and the table line that binds ~list to these homes makes the build count that as a differing copy. They go together, later.
- 0x00729A00 calls 0x00729900, and 0x006FE780, 0x008FAA80 and 0x00850240 call 0x0048CA60 under private names, which the alias table resolves.
- 0x0121A6D0, the initializer of GAlreadyHovered, and 0x0053D970, 0x0055BB40, 0x0055BBF0 and 0x0055BC30 keep their own spellings of the static.
- Other bodies still landed as ~list by the same mistake: 0x004DB5BB, 0x0053C9BC, 0x0090B7D0, 0x009C6730, 0x009C67D0 and 0x00A16CB0.

**Moves.** EXPECTED_MOVES.tsv (7).

## Landing
- Queue subject: `land: 17 rows, nine list destructors become std::_List_base<T>::~_List_base and their owners hold the real lists, 7 tracker moves`
- Body: `Link-first (account B, B6, kit B_SH_LISTBASE_1): nine strong copies of one stand-in symbol become instances of the shared STLport list under their own names, and CEngineManager, CPlayer, CClassFactory, CParticleSystem and CHoverable use std::list. Leaves unchanged; no header edit. Built at 65835683bf.`
