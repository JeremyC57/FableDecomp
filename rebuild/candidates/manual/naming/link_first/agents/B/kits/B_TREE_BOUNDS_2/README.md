# B_TREE_BOUNDS_2: 12 rows, ten rows lose a wrong copy of the tree range erase, and two homes take their own names

Account B link-first kit (B6), sheets TREE_BOUNDS_3 and ERASEKEY_SCAN. Built at 261becd677. Gated at 70cad4153c. No header edit.

**Problem.** Ten landed rows define FABLE_RETAIL_STLP_TREE_ERASE_KEY without FABLE_RETAIL_STLP_TREE_POSTINC. The shared tree iterator then has no `operator++(int)`, and VC7.1 compiles `erase(first++)` with the prefix form (warning C4620). Their objects hold a copy of `erase(first, last)` that steps first and passes the next node to `erase(iterator)`: it would erase the wrong nodes.
No home of these functions is strong, so the linker may keep the wrong copy. The own code of the ten rows is right; each calls `erase(const key&)`, and that copy calls the range erase.

**Fix.**
- **Nine rows** take FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY instead: `erase(const key&)` is only declared, and both copies go. The rows are 0x004C6140, 0x0058148D, 0x005B4A95, 0x005B4EBA, 0x008A9E00, 0x008AA050, 0x008AA2B0, 0x008AA510 and 0x009D6350.
- **0x005CACB9** needs the visible body, because retail keeps the key in a register after the call. It gets FABLE_RETAIL_STLP_TREE_POSTINC, and its range erase equals retail.
- **0x008AE380** is `erase(first, last)` of map<CCharString, vector<CCharString> > under the name its callers use. The old name left out the allocator argument of the vector.
- **0x00475026** is `CPersistContext::TransferMap<long, CCharString>` on the shared map instead of a local model. Its loop calls `_M_increment` 0x004292C0 directly, as before, so no copy of the iterator's `operator++` stays in the object.

**Copies left after the kit.** Every landed row that defines one of these functions was compiled and compared with retail (`logs/COPIES.tsv`). The ten rows work on six trees.

| Tree | Rows of the kit | `erase(first, last)` | `erase(const key&)` |
|---|---|---|---|
| map<void*, CBulletTimeManager::CBulletTimeInfo> | 0x004C6140 | home 0x004C6810 only | home 0x004C6B60 only |
| map<void*, float> | 0x0058148D | home 0x00580658 only | home 0x0058119B; equal copy in 0x0078CD80 |
| set<EClothingSuitPart> | 0x005B4A95, 0x005B4EBA | home 0x005BB102 only | home 0x005BBB34 only |
| map<NUISystem::CComponent*, long> | 0x005CACB9 | home 0x005CC292; equal copy in 0x005CACB9 | home 0x005CC31B; copy of 77 bytes in 0x005CACB9, retail has 73 |
| set<CBankFileAsyncData*> | 0x009D6350 | home 0x009D7760 only | home 0x009D7F40 only |
| map<CCharString, vector<CCharString> > | 0x008A9E00, 0x008AA050, 0x008AA2B0, 0x008AA510 | home 0x008AE380 only | home 0x008AE420 only |

Every range erase left is the home or equals it, and the homes match retail, so none passes the next node.
The 77-byte copy in 0x005CACB9 stands at HEAD too. It counts the nodes with a loop of its own where retail calls __distance; it erases the same nodes.
The kit's rows also emit `map::erase` or `set::erase`, a 5-byte jump to `erase(const key&)`, as at HEAD.

**Names.** 0x00475026: Ego_r.pdb and FableWin.pdb have the member template. 0x008AE380: the spelling follows from the callers' types and the landed 0x008AE420.

**Home changes.** None. 0x00475026 stays strong and 0x008AE380 stays pick-any, as at HEAD.

**Tests.** The test of 0x0058148D used the copies in the row's object. It now instantiates the shared `erase(const key&)` itself, with FABLE_RETAIL_STLP_TREE_POSTINC. The other eleven are unchanged. All 12 pass.

**Proof.** Every row grades RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None new.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00453630 0x0047550F 0x00475861 0x004758E3 0x004759AD 0x00475AA6 0x00475BF6.

**Left.**
- Seven more rows define FABLE_RETAIL_STLP_TREE_ERASE_KEY without _POSTINC and hold no range erase: 0x005BAB9D, 0x00639250, 0x00734320, 0x009D5BF0, 0x0098EB20, 0x0098EFF0 and 0x00990430. B_ERASEKEY_GUARD makes the combination an error.

**Moves.** EXPECTED_MOVES.tsv (3).

## Landing
- Queue subject: `land: 12 rows, ten rows lose a wrong copy of the tree range erase, and two homes take their own names, 3 tracker moves`
- Body: `Link-first (account B, B6, kit B_TREE_BOUNDS_2): ten rows carried a copy of the STLport tree range erase that passed the next node to erase(iterator), because the post-increment was not declared. Nine now only declare erase(const key&), one takes the right iterator. erase(first, last) of map<CCharString, vector<CCharString> > and CPersistContext::TransferMap<long, CCharString> take their own names. Leaves unchanged; no header edit. Built at 261becd677.`
