# Landing nfb13_rbt (2026-12-08): F-NFB12-4, the 0x00AD3720 half (CUniqueVertex copy / fill binders)

Agent NFB13 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB13.md`), coordinator account A. Agent README: AGENT_README.md.
The run was parked (`pending/2026-12-08_nfb13_held`) until NFB14's mapdesc landed (R-NFB13-3). That run deleted the unsigned-long
`_Rb_tree::operator=` binding at 0x00512CE0, so this run's add gives the symbol exactly one target, 0x00AD3720 (CIndexList set<unsigned long>, Ego_r).

## Rows (3 respelt / ported, 0 held)
- 0x00AD6B50 fill<CUniqueVertex*>: binder port, self unchanged.
- 0x00AD6360: self -> `std::__copy_backward<CUniqueVertex*,CUniqueVertex*,int>`.
- 0x00AD6FF0: self -> `std::__copy<CUniqueVertex*,CUniqueVertex*,int>` (the spelling 0x00AD7C20 already binds).
- All three are strict RELOCATION_MATCH (LEAF_MISMATCH at HEAD), on engine/QuadricOptimiserTypes.h. No header change.
- The agent's evidence/ grades predate mapdesc and show WARN RELOC_CONFLICT. The lander's regrade at this HEAD has no conflict.

## Landing
- Lander: 3 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 2 expected moves (0x00AD3720 / 0x00AD6FF0 -> agree_std).
- reloc_bindings: 2 deletes (`??4STree_00ad3720`, the 3-argument `_Rb_tree<K,K,less<K>>`), 1 add (0x00AD3720's 5-argument self, witness 0x00AD6B50).
- pk: no NEQ. Witness: 0 of 3 rows miss a pair, control 1 of 1.

## Flag
F-NFB13-7: 0x00AD7E80's made-up model still binds 7 callees, so 0x00AD6360 / 0x00AD6B50 stay split.
