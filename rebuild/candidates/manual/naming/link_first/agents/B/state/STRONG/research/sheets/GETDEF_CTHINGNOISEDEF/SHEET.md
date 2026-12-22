# GETDEF_CTHINGNOISEDEF
## Name
- 00749ac0 ??$GetDef@VCThingNoiseDef@@@CDefinitionManager@@QBE_NJPAV...: exact spelling in FableWin.pdb (one PDB, read); sole caller 007498e0 copies CThingNoiseDef::Noise into CTCNoise::Definition (read). Note "one PDB" in the README. Twins as in GETDEF_CSPECIALABILITIESMULTISTRIKEDEF.
## Rows to edit (sr/SR8/recipes/<addr>.cpp, both RELOCATION_MATCH on the merged headers)
- 00749ac0: new self, explicit instantiation, strong -> pick-any.
- 007498e0: shared headers; drop the line `#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETCONSTANTFPS`, no header reads it.
## Settled
- Strong -> pick-any is allowed: the only landed copy is in 007498e0 and its recipe copy is IDENTICAL.
- The screen held the group for a copy of 004537e9 in 007498e0. It is CTCNoiseDef::operator= (39 bytes, implicit, nothing in the object calls it). sr/loc/defs.tsv shows that HEAD's 007498e0 object defines the same name, and 004537e4 too. Accept it and list it in the README as an unreached copy.
- No other sheet touches these rows; claimed by B.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY
