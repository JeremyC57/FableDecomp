# DEF65 hand-back (2026-12-09): beh71 script Mains and ten hover rows landed; the rest not started

Agent DEF65 (`pending/2026-12-06_alloc_factories/BRIEF_DEF65.md`). Resume point for agent DEF66.

- Landed: `batches/2026-12-09_landing_def65_{mainsa,mainsb,hover3,hover4,hover5}` (17 rows, body re-ports onto shared headers, no self respell).
- Rulings (coordinator, 2026-12-09):
  - **RN65-1:** a `// Leaf:` line is the full symbol, never a prefix. Applied to 0x008EBB50 / 0x008EBC90 at the hover4 landing.
  - **RN65-2:** the 10 slot add lines the witness proposes for the script Main rows are NOT added now: 9 are PDB spellings against the made-up
    selves at 0x007E72E0 .. 0x007E7480, and adding them first would put two names on one address. They go in with the run that respells
    those seven rows (AGENT_NAME_FIXES.tsv), which also clears the vtgate2 BAD on the Main rows.
  - The NF532-4 identity waiver was applied to mainsa (1 copy) and mainsb (4 copies); see those records.
- Not started (AGENT_DEBT.tsv, AGENT_FLAGS.tsv):
  - the seven rows at 0x007E72E0 .. 0x007E7480 (self respell + re-port; names in AGENT_NAME_FIXES.tsv are unproven at the byte level);
  - 0x008EA9F0 UpdateHoverAnim (hand-written list / CCountedPointer models; the real STLport list is the risk);
  - hover STL / helper rows 0x008EC1A0, 0x008EC070, 0x008EBA90, 0x008EBF30, 0x008EBF90, 0x008EBE90, 0x0073D630;
  - 0x008E3720 and the beh66..beh60 lists;
  - the nfb21 rest (0x00639590, 0x0065C146, 0x0065C2D0, 0x0065CE56, the out-of-run made-up lines; `pending/2026-12-09_def64_held`);
  - 0x0055FC90, 0x0070A570, 0x00519F50.
- Flag F-DEF65-9: whether `??_E` at 0x006E7BD0 / 0x007E7520 is the alias of the `??_G` body was not checked.

## After DEF66 run stb7 (2026-12-09)
The seven rows and both deleting destructors landed (`batches/2026-12-09_landing_def66_stb7`), with RN65-2's ten slot lines. Standing ruling
**RN66-1** is in that record: the short `??_G` copies of ScriptedThingBase / MovieBase in OUTOFLINE_DTOR rows are T3 symeq debt, and a port
that gains one takes the identity waiver without a new ruling.
