# GETDEF_CSPECIALABILITIESMULTISTRIKEDEF
## Name
- 007cd760 ??$GetDef@VCSpecialAbilitiesMultiStrikeDef@@@CDefinitionManager@@QBE_NJPAV...: exact spelling in FableWin.pdb (one PDB, read); the callers are the CastStrengthMultiStrikeProper action and CTCMultiStrike (read). Note "one PDB" in the README.
- Twins (same body, other T): 00737f80 00749ac0 0078b230 0079bd80 0083cfa0. Only the def type used by the caller tells them apart; these three callers read CSpecialAbilitiesMultiStrikeDef.
## Rows to edit (sr/SR8/recipes/<addr>.cpp, all RELOCATION_MATCH on the merged headers)
- 007cd760: new self, explicit instantiation of the header body, strong -> pick-any.
- 008e6690: shared headers, binds the name above.
- 008e6bb0: same; own self -> ??0CCreatureAction_CastStrengthMultiStrikeProper@@QAE@AAVCThingCreatureBase@@0J@Z (both PDBs).
- 008e6c90: same; own self -> ??0...@@QAE@AAVCThingCreatureBase@@J@Z (both PDBs).
## Settled
- Strong -> pick-any is allowed: every landed copy is in the three callers and becomes IDENTICAL. 007cd390 binds the right name already.
- 008e6bb0 calls 00857f30 as ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z (both PDBs). About 100 landed objects use that spelling, 33 use the pointer spelling, and the self of 00857f30 is the pointer one. reloc_bindings has the line; do not touch 00857f30 here, keep the old line.
- Follow-up, own kit, link-breaking: 00857f30 to the reference spelling plus the 33 pointer callers (symbol list: grep the pointer spelling in sr/loc/refs.tsv).
- No other sheet touches these rows; claimed by B.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY
