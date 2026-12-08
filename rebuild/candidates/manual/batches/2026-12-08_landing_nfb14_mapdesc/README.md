# Landing nfb14_mapdesc (2026-12-08): the vector<CMapDesc> / set<long> family (acctB_b12a17, R-NFB13-3)

Agent NFB14 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB14.md`), coordinator account A. Agent README: AGENT_README.md (identity evidence,
every table line).

## Rows (15 respelt / ported, 0 held)
- The element is `CStaticMapGenerationVisibiilityInfo::CMapDesc { std::set<long> VisibleMaps; }` (Ego_r + FableWin, retail spelling `Visibiility`).
  The HEAD `set<unsigned long>` spellings named the wrong instantiation.
- 0x0051AC70 (B's request) is `__destroy_aux<CMapDesc*>`.
- 0x00512CE0 is the long `_Rb_tree::operator=` (R-NFB13-3). Its unsigned-long binding (witness 0x00517060) is deleted, so the symbol's only
  target is now 0x00AD3720, and NFB13's parked run rbt can land.
- 0x00AE76E0 is the `set<unsigned long>*` `__destroy_aux` that B's 0x00AE2E20 references.
  - HAND_TABLE_CHANGES.tsv adds that binding (witness B's row), which should clear B's RELOC_CONFLICT on B's next regrade (A did not regrade B's row).
  - B's row source is untouched.
- All 15 are RELOCATION_MATCH non-strict and strict (HEAD strict: 6 LEAF_MISMATCH). No header change; CMapDesc is modelled locally (no shared
  header exists; DEBT).

## Landing
- Lander: 15 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 9 expected moves.
- reloc_bindings:
  - TABLE_CHANGES.tsv: 15 deletes, 13 adds.
  - 1 hand add.
- pk: no NEQ. Witness: 0 of 15 rows miss a pair, control 13 of 13. No derived slot lines.

## Flags (agent)
- 0x00513700 is probably the `_Rb_tree<long>` copy ctor. Its self is unchanged and strict stays LEAF_MISMATCH, as at HEAD.
- 0x00514210 / 0x00515660: assigning the wrapper rests on COMDAT adjacency.
