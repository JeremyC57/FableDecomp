# B_TREE_ERASE_2: twenty-two STLport members take their real names

Account B link-first kit (B7), from sheets TREE_ERASE_2 and TREE_ERASE_4 and `naming/link_first/LINK_OWN_NAMES.tsv`. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_TREE_ERASE_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at a7bb2b445e. Gated at 29608fa586.

**Problem.** These homes had stand-in names (`BuildTreeArray`, `OnKill`, `list_T_...`, `SortTreeRecursively`), many of them shared by several rows. Their callers bind the real names, so a link does not find these functions.

**Rows (26).**

| Rows | Change |
|---|---|
| 0x004506C0 0x004506ED 0x004857E0 0x004DA306 0x00593795 0x0059AD64 | `_Rb_tree<K, pair<const K, V> >::_M_erase`: explicit instantiation of stlport/fable_map.h's body, compiled for size |
| 0x00450EDF 0x00485AEF 0x004DB9EC 0x004DBA86 0x00593B99 0x00CD3699 | `clear()`, the same way |
| 0x004DD36C 0x004DD3EE | `~_Rb_tree()`, the same way |
| 0x005CC0CB 0x005D8417 | `erase(iterator)`, the same way |
| 0x004E4AEB 0x004E4B5E | `operator=` and `_M_copy` of the CWeaponDef::WeaponTrails tree, instead of a local CRetailTree |
| 0x004CC220 0x007E6DC0 | `~_List_base` of list<CTCBase*> and list<EOracleMinigameInput> |
| 0x0053CAA0 | `_M_insert_dispatch` of list<pair<long, long> > |
| 0x005794C3 | keeps its name; its callee 0x0042AB33 is now called as `list<long>::insert`, the landed name. It had called it `CList<CClass*>::insert`, the spelling that 0x0053CAA0 had for 0x0053CA7B. This also settles its line in A's CALL_TARGETS.tsv (+1f, 0x0042AB33) |
| 0x0059271D | deleting destructor of pair<const CDateAndTime, CWideString>, instead of a local record |
| 0x004E3D4A 0x004E493E | ~CWeaponDef and CWeaponDef::operator= take std::map members instead of two stand-in structs, so their calls bind the tree members. Their names stay |
| 0x00673DD0 | takes the shared tree and binds `_M_erase` 0x004506ED by its name. Its own link-only name stays |

**Names.** One source each for 21 of the 22: the callers that bind the address by this name, or the member type of the class that calls it (`DESCRIPTIVE.tsv`, basis one-source:caller-binding, as their landed siblings). No PDB name set lists these STLport instances.
0x0059271D is in FableWin.pdb (one PDB).

**Home changes, strong -> pick-any (rule 3).** The 22 members are instantiations of shared templates. Step 6b compares 162 landed copies outside the kit: 45 are IDENTICAL to their homes; 117 differ. Those are pre-existing and unchanged, and no code calls them (`DIFFCOPY_OK.txt`).

Homes (added at review from SELF_SYMBOLS.tsv, 22): 0x004506C0, 0x004506ED, 0x00450EDF, 0x004857E0, 0x00485AEF, 0x004CC220, 0x004DA306, 0x004DB9EC, 0x004DBA86, 0x004DD36C, 0x004DD3EE, 0x004E4AEB, 0x004E4B5E, 0x0053CAA0, 0x0059271D, 0x00593795, 0x00593B99, 0x0059AD64, 0x005CC0CB, 0x005D8417, 0x007E6DC0, 0x00CD3699. Review: the 117 differing copies were read in the 117 objects; only .debug$F records refer to them, no code or data.

**Copies.** `logs/ALLCOPIES.txt`: the kit's objects gain 13 copies of landed homes, all IDENTICAL (bytes, relocation names, selection). No PK_DEBT line.
- The log's one DIFFERENT line is not a copy: it compares 0x005794C3 with 0x0053CAA0 under the name both had at HEAD. 0x0053CAA0 leaves that name in this kit.
- 0x004E4B5E takes the existing opt-in FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27, and `#pragma optimize("a", off)` (its catalog flags have /Oa), so that its copy of `_M_create_node` equals 0x004E4BEE.
- 0x004E4B5E and 0x0053CAA0 lose their `optimize("y", off)`: the leaf is the same without it, and the copies then equal their homes.

**Left out.** 0x004E35D4 and 0x004E4108 (`_M_erase` and `clear` of map<long, CEnginePrimitiveHandle>): both emit a copy of ~CEnginePrimitiveHandle 0x0041C4A0, so that home would have to become pick-any too, and ten landed rows hold a differing copy that their own code calls (0x005BBBA5, 0x005BBCBE, 0x0064E978, 0x006507D5, 0x006509F8, 0x00650E98, 0x00651B04, 0x00652FA4, 0x00B012E0, 0x00B1DFD0). They need their own kit. The map<unsigned long, unsigned long> members 0x0042FE07, 0x00430046 and 0x004301F3 are kit B_TREE_ERASE_3, with the nine landed rows that emit copies of them. The own name of 0x005794C3 (sheet TREE_ERASE_4) waits: it is still the self of 0x00513B60.

No header edit.

**Correction to B_OWN_1.** The binding line of `?_Push_heap@@YIXPAUSPair@@JJU1@USLess@@@Z` with witness 0x004D04F0 moves from 0x004CB640 to 0x004CFD80: 0x004D04F0 calls 0x004CFD80 under this spelling (its source and its call). No row changes for it.

**EXPECTED_MOVES (20).**
- split_unknown to agree_descriptive: 0x004506C0, 0x004506ED, 0x00450EDF, 0x004857E0, 0x00485AEF, 0x004CB640, 0x004DA306, 0x004DB9EC, 0x004DBA86, 0x004DD36C, 0x004DD3AD, 0x004E4AEB, 0x004E4B5E, 0x00593795, 0x00593B99, 0x0059AD64, 0x005CC0CB, 0x005D8417.
- split_unknown to agree_std: 0x004E4BEE.
- split_unknown to agree_pdb: 0x0059271D.
Nothing gets worse.

**Tests.** The rows' landed tests, unchanged.

## Landing

- Queue subject: land: B_TREE_ERASE_2, twenty-two STLport tree and list members take the names their callers bind, 26 rows
- Body: 26 rows, no header edit, one corrected binding line (_Push_heap of 0x004D04F0, after B_OWN_1). No order with other queued kits.
