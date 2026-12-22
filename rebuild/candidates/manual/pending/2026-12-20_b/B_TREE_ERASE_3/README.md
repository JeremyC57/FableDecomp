# B_TREE_ERASE_3: five map tree members take their real names, nine landed rows emit the same copies, and one vftable slot takes its PDB name

Account B link-first kit (B7), from sheet TREE_ERASE_2 and `naming/link_first/LINK_OWN_NAMES.tsv`. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_TREE_ERASE_3.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 9863079be5. Gated at aa4f1aade2.

**Problem.** The homes had stand-in names (`BuildTreeArray`, `OnKill`, `list_T_004301f3`), so a link does not find the functions their callers bind. Nine landed rows also emit a pick-any `_M_erase` of map<unsigned long, unsigned long> in its speed form (51 bytes; retail's is 45), and code in the same objects calls it: without the home's name that copy would be linked.

**Rows (6 named, 9 that emit copies).**

| Rows | Change |
|---|---|
| 0x0042FE07 | `_Rb_tree<unsigned long, pair<const unsigned long, unsigned long> >::_M_erase`: explicit instantiation of stlport/fable_map.h's body, compiled for size |
| 0x00430046 | its `clear()`, the same way |
| 0x004301F3 | its `~_Rb_tree()`, the same way |
| 0x004E35D4 | `_M_erase` of map<long, CEnginePrimitiveHandle>, the same way |
| 0x004E4108 | its `clear()`, the same way |
| 0x004308F0 | NUISystem::CUIMiscThingsDef::GetSizeofClass, slot 20 of vftable 0x01230EEC: takes engine/NUISystem_CUIMiscThingsDef.h instead of a local struct without namespace and `virtual` |
| 0x004304E0 0x004317D0 0x00555120 0x00555130 0x00555140 0x006303C0 0x009CDA70 0x00A8B990 | take the existing opt-in FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26 and the new FABLE_RETAIL_STLP_TREE_ULONG_ULONG_DTOR_SIZE_OWNER, so their copies of `_M_erase`, `clear` and `~_Rb_tree` are the size-optimised ones |
| 0x00ACA0C0 | takes the STLport map, set and vector from stlport/fable_map.h (existing opt-ins and the same two among them) instead of a local copy of their text |

The nine rows match as before; their names stay.
- 0x004317D0 also takes the existing opt-ins FABLE_RETAIL_DEF_CLASS_BASE_CTORS and FABLE_RETAIL_CVECTORMAP_CTOR, so that its copy of the CUIMiscThingsDef constructor equals 0x004304E0. Both objects define the vftable 0x01230EEC; with 0x004308F0 under its own name all of its slots agree.
- 0x004E35D4 and 0x004E4108 specialise `pair<const long, CEnginePrimitiveHandle>` in the row with its destructor declared only, as landed 0x005BBAF9 and 0x005B12F4 do. Retail calls that destructor 0x004DD728 out of line. With the shared pair the rows would emit a copy of it, and with that a pick-any copy of ~CEnginePrimitiveHandle 0x0041C4A0, which is a strong definition in its own row.

**Names.** 0x004308F0: Ego_r.pdb and FableWin.pdb. The tree members have one source each: the callers that bind the address by this name (`DESCRIPTIVE.tsv`, basis one-source:caller-binding, as their landed siblings). No PDB name set lists these STLport instances.

**Home changes, strong -> pick-any (rule 3).** The five members are instantiations of shared templates. Homes: 0x0042FE07, 0x00430046, 0x004301F3, 0x004E35D4, 0x004E4108 (5). Step 6b compares 53 landed copies outside the kit: 50 are IDENTICAL to their homes; 3 differ. Those are pre-existing and unchanged, and no code calls them (`DIFFCOPY_OK.txt`).

**Copies.** `logs/ALLCOPIES.txt`: the objects gain no differing copy of a landed home. No PK_DEBT line.

**Header.** One add-only opt-in in stlport/fable_map.h, off by default: FABLE_RETAIL_STLP_TREE_ULONG_ULONG_DTOR_SIZE_OWNER, inside the block of FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26. It compiles `~_Rb_tree() { clear(); }` of map<unsigned long, unsigned long> for size, as FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER does for 0x004518E1. Without it the nine copies expand `clear` and differ from 0x004301F3 (23 bytes).

**EXPECTED_MOVES (5).**
- split_unknown to agree_descriptive: 0x00430046, 0x004E35D4.
- standin to agree_descriptive: 0x004301F3.
- agree_unverified to agree_pdb: 0x004308F0.
- split_fixable to agree_pdb: 0x004DD728.
Nothing gets worse.

**Tests.** The rows' landed tests, unchanged.

## Landing

- Queue subject: land: B_TREE_ERASE_3, five map tree members take the names their callers bind and one slot its PDB name, 6 rows and 9 rows that emit copies
- Body: 15 rows, one add-only opt-in in stlport/fable_map.h, no order with other kits.
