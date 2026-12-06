# BEH round two: 33 Alloc factories (2026-12-06, Account A)

Agent BEH handed back 60 rows (b4-b6), all RELOCATION_MATCH strict with tests passing; 33 landed, 27 held (`HELD.txt`).

- **Landed:** 28 `tailjmp` CAIStateGroup rows (house `_ALLOC_DECLS` opt-ins, 27 headers) and 5 NCreatureMode rows whose landed ctor
  rows already spell the PDB ctor (`??0CModeX@NCreatureMode@@QAE@AAVCThing@@@Z`); mode rows declare the class in the row on its RTTI
  base (landed NF462 form), no header. Known functions 57,662 / 57,987; original catalog unchanged.
- **Includers:** 151 landed rows regrade MATCH 25 / RELOCATION_MATCH 126, all PASS.
- **Object check (coordinator):** leaf in a PDB set, externals only `operator new` + PDB ctors, 4 sections; and every ctor spelling the
  new rows reference equals the `// Leaf:` of the landed ctor row at that address (33/33; self_symbols.tsv lacks these addresses).
  bindings_multi_check unchanged.

## Held (27)
- **26 NCreatureMode rows** whose landed ctor rows define a wrong spelling (24 in the global namespace, 2 with `CThing*`; both PDB
  name sets and type records give `NCreatureMode::` + `CThing&`, user-declared): `NAME_FIXES.tsv`. They land as units with the ctor
  respell (BEH round three). The `descriptive_names.tsv` lines for those ctors claim no PDB name; they are wrong and go with the units.
- **0x00902BA2 CAIStateGroup_VersusScorpionKing::Alloc:** its opt-in re-declares `Update`, which `FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29`
  already declares (C2535 when both are defined). Ruling: reuse PASS29 with C3DVector included first. Its header was not copied.

## R1 data
`R1_CTOR_FLAGS.tsv`: all 311 BEH classes; Ego_r and FableWin agree on every class. 194 compiler-generated (84 tailjmp + 109 inline
CAIStateGroup, CalextestData), 117 user-declared (9 tailjmp CAIStateGroup, 62 modes, 39 scripts, 7 CThing). Round-two opt-ins that declare
a compiler-generated ctor carry `// R1: compiler-generated in Ego_r + FableWin` (round one's 43 do not yet).
