# balverine
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Names
- 008cd0d0 `CDefClassBase::GetSubDef<CBalverineBattleDef>` const: already its self, unchanged.
- 008ccbd0 `CCreatureAction_BalverineDropInFromSky(CThingCreatureBase&)` and 008ccc10 `(CThingCreatureBase&, CThing&)`: both PDBs have the reference form (read). HEAD's selves have pointers.
- `CCreatureAction_WhisperLand` (in 0096af60) is in no PDB set. The body it calls, 008ccbd0, stores the vtable 0x0128390C, which is CCreatureAction_BalverineDropInFromSky's (read). So it is this class.

## Rows to edit (4)
- 008ccd70: sr/SR9/recipes/008ccd70.cpp, whole source.
- 008ccbd0 (claim): `CThingCreatureBase* owner` -> `CThingCreatureBase& owner` in declaration and definition; `*owner` -> `owner` in the base call; Leaf line and comment.
- 008ccc10 (claim): both parameters to references; base call becomes `CCombatActionBase(&owner, &thing, 254, CSoundPair())`, since 00857f30 still has the pointer self (do not touch 00857f30).
- 0096af60 (claim): `struct CCreatureAction_WhisperLand : CCombatActionBase` -> `class CCreatureAction_BalverineDropInFromSky : public CCombatActionBase { public:` with constructor `(CThingCreatureBase& creature)`; last statement `CCreatureAction_BalverineDropInFromSky(*GetCreature())`. Its implicit destructor changes name with it; check that object copy with comdat_cmp if a landed row owns `??1CCreatureAction_BalverineDropInFromSky`.
Pointer and reference compile alike, so the three hand edits should keep their bytes (inferred): one compile each.

## Not in this kit
- 008cc8e0 and 00905550 also call 008cd0d0, through own stand-in bodies that call the undefined `FindSubDef_CDefClassBase_GetSubDef`. A plain respell would put a differing body under the right name (gate 6b). They need a port to engine/CDefinitionManager.h with FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY, as 008ccd70 has it. Second step, two more claims. 008cc8e0's element type must then be CBalverineBattleDef, not its invented CLungeDef.

## Settled
- Copy of 008cd0d0 in 008ccd70: IDENTICAL (read). All its other new copies equal retail (compare.tsv).

STATUS: READY TO TRY (compile 008ccbd0, 008ccc10, 0096af60)
