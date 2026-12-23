# B_TREE_BOUNDS_1: 24 rows, searches of trees and vector maps take their own names, and nine rows lose their strong string compare

Account B link-first kit (B6), sheets TREE_BOUNDS and TREE_BOUNDS_2. Built at 414ce9ef5e. Gated at 0e063804ec. No header edit.

**Problem.** Bounds, finds and lower bounds of different containers share one stand-in symbol, for example `?find@CRetailTree_ulongkey` in 0x00513420, 0x008839E0 and 0x00A2ADC0. Nine rows also define `?Compare_00411570@@YIJPBD0@Z` as a strong free function of their own.

**Fix.** Each search is an instance of the shared STLport tree or map (stlport/fable_map.h) or of CVectorMap, under its own name. The nine rows call `CBasicString<char>::Compare` 0x00411570 of fable_string.h.

**Names.**

| Function | Rows |
|---|---|
| `_M_lower_bound`, `_M_upper_bound` of map<CCharString, long> | 0x0047547D, 0x004754C6 |
| the same of map<CCharString, EGameAction> | 0x00475D07, 0x00475D50 |
| `_M_lower_bound` of map<NUISystem::CManager::EUsedKeys, long> | 0x0042AE0E |
| `_M_lower_bound` of map<long, NUISystem::CComponent*> | 0x00593375 |
| `_M_lower_bound` of map<CCharString, CArray<unsigned long> > | 0x009D2BA0 |
| `_M_lower_bound` of map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> > | 0x00A2AC30 |
| `find` of map<CThingBuilding*, std::list<CThingAICreature*> > | 0x00513420 |
| `find` of set<CScreenEffectPriorityStack::CStackEntry*> | 0x008839E0 |
| `find` of map<unsigned long, CCountedPointer<C3DAnimation2> > | 0x00A2ADC0 |
| CVectorMap::UpperBound for CSkeletalMorphs::CEntry, CRandomAppearanceMorph::CTextureMorph, CDefClassBase::CSubDefInfo | 0x00819FD0, 0x0086A8D0, 0x009B2190 |
| `erase(key)` and `std::distance` of map<CCharString, long> | 0x0047536C, 0x004753B1 |
| `operator[]` and `insert(hint, value)` of map<CCharString, EScriptActiveStatus> | 0x00CD39B1, 0x00CD367C |

- The element types are the members the callers search; each source names its evidence. STLport instances take the spelling the shared header gives.
- 0x00A2ADC0: the map is C3DAnimationInfo::CAnimationData::Animations, at +0x1C with exactly this type in Ego_r.pdb. In the exe, 0x00A26AD0 allocates 0x7C bytes, runs the C3DAnimation2 constructor 0x00A4EE10 on them and stores the counted pointer in this map; the tree's insert 0x00A2C4E0 allocates 0x1C-byte nodes and compares the key unsigned. FableWin.pdb has the find of this map.
- Its caller 0x00A26C60 uses the shared std::map now. It keeps the body of the find in view as a pick-any copy: with a mere declaration the bytes change.

**Rows without the strong compare.** 0x0047547D, 0x004754C6, 0x00475D07 and 0x00475D50 above, and the five CGameScriptThing rows 0x008D19A0, 0x008D1FD0, 0x008D2BB0, 0x008D2D90 and 0x008D2F80. All take fable_string.h instead of a local string model.
- In the five CGameScriptThing rows the loop variable is set behind the two frame numbers, where it stood before them. VC7.1 orders two reloads by it.
- After this kit one landed row, 0x00787F29, still defines `?Compare_00411570@@YIJPBD0@Z`.

**Home changes.** Strong to pick-any, bytes unchanged. Homes: 0x0042AE0E, 0x0047536C, 0x004753B1, 0x0047547D, 0x004754C6, 0x00475D07, 0x00475D50, 0x00513420, 0x00593375, 0x00819FD0, 0x0086A8D0, 0x008839E0, 0x009B2190, 0x009D2BA0, 0x00A2AC30, 0x00A2ADC0, 0x00CD367C, 0x00CD39B1, instances of shared templates.
Every landed row that defines one of these names was compiled and compared with its home (`logs/DEFINERS.tsv`, 3 pairs). All are identical.

**Tests.** Unchanged. All 24 pass.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**For review (A).**
1. PK_DEBT.tsv has one line written by hand, for 0x00CD39B1: HEAD's object already has a copy of `CCharString::operator<` there, a different one of 37 bytes, and the builder books gained copies only. All three booked copies are now the same 39 bytes,
   and nothing in their objects calls them. The operator's home is 0x0042A990, which B_CHARLESS_1 adds; the copies equal it, so the three lines can go once it has landed.

**Debt.** 0x009D2BA0, 0x00A2AC30 and 0x00CD39B1 emit an unreached 39-byte copy of `CCharString::operator<`, the inline member of fable_string.h (PK_DEBT.tsv). It counts as debt only until 0x0042A990 is a landed row; an old line of reloc_bindings.tsv gives the name to 0x009E6530, which is `CCharString::FastCompare`.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x0052CEE0 0x007AE1D0 0x009F03B0 0x009F0D90.

**Left.**
- 0x00787F29 and 0x0064DD9A follow as a pair, because 0x0064DD9A calls its own differing copy of `CBasicString<char>::operator==` 0x004A93C0, and the cure needs a new switch in fable_string.h that only declares that operator.
- 0x009E5120 and 0x009E6FA0 bind 0x009E6530 (`CCharString::FastCompare`) under a wrong name; B_FASTCOMPARE_1 repairs them. It also holds 0x00CBA190 and 0x00CBA1F0, the LowerBound pair of the script bindings, which are not in this kit.
- 0x004C3760 and its caller 0x004BFE20, the find of CTCGraphicAppearance::MeshEffects, need a header opt-in of B_SH_TREEIT_1. They follow after that kit.
- 0x00475026 (CPersistContext::TransferMap) keeps its text and name; B_TREE_BOUNDS_2 takes it. On the shared map it matches, but it gains an unreferenced iterator `operator++` that differs from 0x0050DEA0. The loop step needs a direct `_M_increment` call first.
- 0x008AE380, erase(first, last) of map<CCharString, vector<CCharString> >, keeps its old spelling; B_TREE_BOUNDS_2 takes it. Its source matches, but 0x008A9E00, 0x008AA050, 0x008AA2B0 and 0x008AA510 hold a 154-byte copy of it where retail has 156 bytes: their copy passes the next node to erase. Those four rows must be mended with it.
- Callers that bind a private stand-in of a home here are not edited; the alias table resolves them.

**Moves.** EXPECTED_MOVES.tsv (12).

## Landing
- Queue subject: `land: 24 rows, searches of trees and vector maps take their own names and nine rows no longer define their own string compare, 12 tracker moves`
- Body: `Link-first (account B, B6, kit B_TREE_BOUNDS_1): bounds, finds, erase, distance, insert and subscript homes that shared stand-in symbols become instances of the shared STLport tree and CVectorMap templates, and nine rows call CBasicString<char>::Compare 0x00411570 where each defined a strong copy. Leaves unchanged, no header edit. Built at 414ce9ef5e.`
