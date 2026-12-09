# Landing nfb17_setdtor (2026-12-09): 0x004AC8A0 gets the set<long> destructor name

Agent NFB17 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB17.md`, queue `PRIORITY nfb17`, F-NFB16-1), coordinator account A.
Agent README: AGENT_README.md.

- Self 0x004AC8A0: the made-up `??1CRetailTree_erase004a9cb0@@QAE@XZ` -> `??1?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAE@XZ`.
  One PDB set (FableWin), used as proven (owner rule 2026-11-30); Ego_r's release world.obj emits ~set<long> in the same unit as
  ~COpinionReactionManager. Strict LEAF_MISMATCH -> RELOCATION_MATCH.
- 0x00519F50 (the other byte-identical copy) is held: no name can be proven; it keeps the made-up self, now used at one address only.
- No table, header or catalog change. Tracker: 0x004AC8A0 standin -> agree_pdb, 0x00519F50 standin -> agree_unverified.
- Gates: pre PASS, lander 1 landed, multi-target 21 -> 21, tracker exactly the 2 expected moves, pk 0 leaf-referenced NEQ, post PASS.
