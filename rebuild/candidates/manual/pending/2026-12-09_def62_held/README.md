# DEF62 held work and resume notes (2026-12-09)

Agent DEF62 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF62.md`) landed five runs: def62_vec, iterp2, bind668, insn and clothenum
(batches/2026-12-0{8,9}_landing_def62_*).

- **Held:** 0x00DA6740 and 0x00E33B00 (clothenum).
  - Both are ported onto FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM and grade RELOCATION_MATCH as at HEAD, with unchanged code bytes.
  - land_check holds them on the open T3 line nf328 (their ~CScriptThing pick-any copy). Sources are in clothenum/.
  - They land when nf328 closes.
- **Not reached:**
  - nb1: the 8 nB1 script Alloc families. NOTES names 0x00EEC390 as the cheapest first family, since it already includes
    engine/CExpression_StealScript.h.
  - The ~21 row-local CModeHoverBase models, 0x00743DB0, 0x008E3720, and beh66..beh60.
  - These are the rest of `PRIORITY beh71`.
- **Flags** (AGENT_FLAGS.tsv): F62-1 .. F62-6. F62-5 / F62-6 are the libpk request-queue helpers' spellings and the PostMessage / Push split.
