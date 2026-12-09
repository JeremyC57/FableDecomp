# Landing def62_bind668 (2026-12-09): four callers spell 0x00668B60 by its PDB name; T3 nf303 retired

Agent DEF62 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF62.md`, R-NFB11-3), coordinator account A. Agent README: AGENT_README.md.

- Binder-only ports: 0x0078E820, 0x00793D20, 0x0096C2E0 and 0x0091EB60 now call the out-of-line pointer ctor 0x00668B60 as
  `??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@PAVCThingCreatureBase@@@Z` (existing opt-in
  FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE). Selves unchanged; no header change.
- Table: one delete, the made-up `??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z 00668b60 0078e820`. The PDB pair already exists.
- T3: the nf303 0x00668B60 line is answered and removed from naming/T3_PORT_QUEUE.tsv (T3_PULL.tsv).
- Gates: pre PASS; lander 4 landed, 0 held; multi-target 21 -> 21; tracker exactly 1 expected move (00668b60 split_fixable -> agree_pdb);
  pk --leaf OK (2 NEQ debt lines, each also NEQ at HEAD); re-witness control 6 of 6; post PASS.
- The witness stage derived 1 hand add and 3 slot adds (stand-in spellings). They are not applied: F62-4 (agent), left for the stand-in census.
- Flag F62-3: 0x0080F270 still declares the made-up ctor without calling it (source hygiene, no byte effect).
