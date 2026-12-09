# Landing def68_ora (2026-12-09): OnReadyToAttack takes its protected PDB self

Agent DEF68 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF68.md`, scope item 2), coordinator account A. Agent README: AGENT_README.md.

- 0x0093D720 `?OnReadyToAttack@CAIStateGroup_MeleeCombatNearbyBase@@UAEXXZ` -> `...@@MAEXXZ` (Ego_r + FableWin). Bytes unchanged.
- Rows 0x00902392 / 0x00902DB9 / 0x0090236E / 0x008FF9A0 each gain one `#define` (selves unchanged); in the three Alloc objects the only
  symbol change is the slot-15 reference.
- Header `engine/CAIStateGroup_MeleeCombatNearbyBase.h`: add-only opt-in
  `FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_ONREADYTOATTACK_PROTECTED`. Coordinator ppid in PPID.txt (differ_raw=0); agent ppid 19
  includers same.
- Table: 1 add (the derived slot line, witness 0090236e). No delete.
- T3 (RN67-1): the nf290 line (0x008FCFF0) names 0x0093D720 as a binder of PeekWorldMap, which this run does not touch. Set aside for the
  land and restored byte-identical.
- Also applied by hand (agent run relab1, no source change): catalog / manifest label of 0x0091CDC0 -> `CAIStateGroup_MinionReactToNoise`
  `IsRunnable`.
- Gates: in GATES.txt. Inherited, accepted: 0x0093D720 strict HEADER_POLICY (row-local model, as at HEAD); vtgate2 one ambiguous-vftable
  line on the three Allocs, identical at HEAD (RN67-2).
