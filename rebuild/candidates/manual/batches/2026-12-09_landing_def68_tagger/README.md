# Landing def68_tagger (2026-12-09): CTCCreatureGroupTag::GetTagger takes its PDB self

Agent DEF68 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF68.md`, scope item 2), coordinator account A. Agent README: AGENT_README.md.

- 0x008138E0: self line inserted, `?GetTagger@CTCCreatureGroupTag@@QBEPBVCThingAICreature@@XZ` (Ego_r + FableWin). Bytes unchanged.
- 0x00934100 / 0x00934120: selves unchanged; each now declares the callee by that spelling.
- Table: 2 deletes (the made-up `CheckValid` and the non-const `GetTagger` binder lines at 0x008138E0). No header, T3 or descriptive change.
- Inherited, accepted: strict stays HEADER_POLICY on all three (row-local models, identical lines at HEAD). A port onto
  engine/CTCCreatureGroupTag.h is debt (the map `find` keeps its landed non-const binder through a const_cast).
- Gates: in GATES.txt.
