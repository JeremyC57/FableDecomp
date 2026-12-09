# Landing def62_clothenum (2026-12-09): two rows take the PDB EClothingCoversArea enumerators

Agent DEF62, coordinator account A. Agent README: AGENT_README.md.

- 0x00DA6240 and 0x00E7B970 replace the EClothingCoversArea placeholder with the existing opt-in FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM
  (engine/fable_nscript_forward.h). Code bytes are identical to HEAD; there are no table changes and no tracker moves.
- Gates: pre PASS; lander 2 landed; multi-target 21 -> 21; pk --leaf OK (1 NEQ debt line, also NEQ at HEAD); re-witness 2 of 2; post PASS.
- Held by the agent: 0x00DA6740 and 0x00E33B00 (same port, graded RELOCATION_MATCH as HEAD). land_check holds them on the open T3 line
  nf328 (the ~CScriptThing pick-any debt). They land when nf328 closes (agent HELD.tsv; sources at the agent's x/cl_save/).
