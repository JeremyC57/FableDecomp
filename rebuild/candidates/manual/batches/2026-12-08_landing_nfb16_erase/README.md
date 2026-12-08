# Landing nfb16_erase (2026-12-08): the set<long> `_M_erase` 0x004A9CB0 / `~_Rb_tree` 0x004AC140 selves and their binders

Agent NFB16 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB16.md`, queue `PRIORITY nfb16`), coordinator account A. Agent README: AGENT_README.md.

## Rows (9: 2 self respells, 7 binder ports)
- Selves:
  - 0x004A9CB0 -> `?_M_erase@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@AAEXPAU?$_Rb_tree_node@J@2@@Z`;
  - 0x004AC140 -> `??1?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAE@XZ`.
  - Both are repo STLport spellings (no PDB set spells `_Rb_tree`), and both pairs were already in reloc_bindings.
- Binder ports onto std::set<long> (existing stlport/fable_map.h opt-ins only): 0x0065B598, 0x006380C0, 0x0075FC40, 0x006CF1D0, 0x004AD8D0,
  0x004AC8A0, 0x00519F50. Strict stays as at HEAD for the binders (R-NFB11-3); the two selves go LEAF_MISMATCH -> RELOCATION_MATCH.
- 0x004AC140's second binding `??1CCrimeSet@@QAE@XZ` (witness 0x0065B598) is deleted: CCrimeSet is in no PDB, Ego_r types
  CTCVillage::PlayersCrimes as set<long>, and retail ~CTCVillage calls 0x004AC140 directly. No fold.

## Landing
- Lander: 9 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 2 expected moves (0x004A9CB0 / 0x004AC140, split_unknown -> agree_std).
- reloc_bindings: TABLE_CHANGES.tsv, 7 deletes, no adds. None is B's.
- T3: nf374 0x0065B598 pulled (T3_PULL.tsv). It was stale: the binder 0x0066126B already binds `??1CTCVillage@@UAE@XZ`, and the tracker reads agree_pdb.
- pk: 0 leaf-referenced NEQ outside RN564-2. 5 debt lines, each also NEQ in HEAD's object (logs/UNEXPECTED.txt). The one gained `??_G`
  (set<long>) is EQ at retail 0x00519100 (agent evidence).
- Witness: 1 of 9 rows misses a pair; control 14 of 14.
- Derived lines: none applied. 1 hand add and 4 slot adds are all other_spelling (none is the target's self), so they are recorded in
  DERIVED_skipped.tsv.

## Flags (agent)
- 0x004AC8A0 / 0x00519F50 keep the made-up self `??1CRetailTree_erase004a9cb0@@QAE@XZ`. They are retail set<long> dtor copies with no references.
  One name now sits at two addresses: queued under `PRIORITY nfb16`.
