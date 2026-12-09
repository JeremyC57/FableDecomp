# Landing def68_maze3 (2026-12-09): the three Maze constructors as thin rows of their Alloc units

Agent DEF68 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF68.md`, scope item 2), coordinator account A. Agent README: AGENT_README.md.

- Rows 0x0090082B / 0x0090088F / 0x009007C7: selves unchanged. Each is now a thin row including its class's landed Alloc unit (0x00902777 /
  0x009027BF / 0x0090272F), whose object emits the compiler-generated constructor. The base constructor call binds
  `??0CAIStateGroup_MazeBase@@QAE@XZ` at 0x00900720 (was spelled as CAIStateGroupBehaviourBase's, the name of 0x009009A7).
- Strict HEADER_POLICY -> RELOCATION_MATCH PASS; relsym 3 -> 0; vtgate2 BAD -> OK. No table, self, header, T3 or descriptive change;
  tracker 0 moves.
- pk: NF532-4 findings waived by identity (RN66-1 form): the thin objects gain `??0?$CIntelligentPointer@VCThing@@@@QAE@XZ` and
  `??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z`, the copies the landed Alloc objects already carry. Coordinator check on the landed
  tree: SYMEQ_coordinator.txt (one hash per symbol across the three new objects and the three Alloc objects).
- The row tests model the old stand-in classes, so their PASS does not cover the thin rows.
- Gates: in GATES.txt.
