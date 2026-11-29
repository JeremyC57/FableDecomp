# nf505 E1 (2026-11-29): 0x00B7F0F0, the virtual-letter rename-set proof (R505-2)

CEngineWaterRenderer::SetupBackgroundShaderConstantsAndFog goes Q -> A (private), as Ego_r / FableWin spell it. Its function-local
statics `lowEndColour` and `lowEndConstant`, and their `$S1` guard, embed the self's mangled name, so they are renamed with it.
NF505 held the row for R505-2, now ruled; this run's RESULTS line is flipped HOLD -> ACCEPT under that ruling.

- **R505-2's conditions, checked by the coordinator** (objects of the row at HEAD and new, objdump -t): swapping `@@QAEXXZ@` for
  `@@AAEXXZ@` in each of the three HEAD symbols gives the new symbol exactly. Storage class (3, static), section and value are equal.
  The table edits are 3 `replace` lines at the same targets (0x014378A8, 0x01437888, 0x01437898; witness 0x00B7F0F0), applied with 0
  misses.
- NF505's proof: objgate is ALL_EQ with the derived renames and NOT_EQ RELOC without them. The layout is SAME, pk has 0 NEQ, and the
  link goes 0 -> 0.
- The test object keeps the old Q spelling for its two non-static copies, because the harness has its own model. Tests are not
  name-graded.
- vland: RELOCATION_MATCH on the landed tree. Tracker: exactly 0x00B7F0F0 agree_unverified -> agree_pdb.
