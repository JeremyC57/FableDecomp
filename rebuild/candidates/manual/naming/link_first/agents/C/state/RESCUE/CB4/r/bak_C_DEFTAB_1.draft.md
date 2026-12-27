# C_DEFTAB_1: the definition classes write their whole class tables, 53 landed rows

Account C kit (builder CB4), built from the edits of order 1 of the list of faulty class tables, group DEF. Built at BASESHA. Gated at GATEDSHA. Fifteen shared headers get opt-in switches, off by default; two headers are new (engine/CSpecialAbilitiesBattleChargeDef.h and engine/CThingGroupDef.h).

**Problem.** The constructors of 25 definition classes were landed with small local classes. Their class tables had a wrong deleting destructor in slot 0, missing overrides in slots 18 to 20 or one slot too many, and most deleting destructors carried made-up names.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES

2. **Nineteen deleting destructors take their PDB names** (`??_G` with the class of the table). They are thin rows: the file includes the unit that writes the table and has no code of its own. Where a PDB has only the `??_E` form, the file says so. 0x0045845A was named after `LandscapeBackgroundPatch`, 0x0047200D had a parameter of the class `CEngineSubPrimitiveText`; both are slot 0 of the tables of `CSoundDef` (0x012349B4) and `COpinionDeedReactionDef` (0x012361DC).

3. **Three virtual functions take their PDB names**: 0x0045FEDE `CSpecialAbilitiesPhysicalShieldDef::Copy`, 0x004600C6 `CSpecialAbilitiesDrainLifeDef::Copy` and 0x00457829 `CSpecialAbilitiesPhysicalShieldDef::GetSizeofClass` (FableWin.pdb, one PDB). Fable.exe reaches them through the class tables only. The two `Copy` functions jump to the landed assignments 0x0045FEE3 and 0x004600CB.

4. **The destructor in slot 0 follows the bytes.** Where Fable.exe calls a destructor of the class itself, the header declares it under a new switch `_DTOR_DECL`, so that the call stays. Where slot 0 calls the destructor of the base class directly (`COpinionDeedReactionDef`, `CThingGroupDef`, the `CThing...Def` classes with 0x00454B4C), the class declares none.

5. **0x00F29D00 `CCutsceneDef`** stood on a chain of base classes with invented members. It uses engine/CCutsceneDef.h now, with the constructors of the bases expanded as in Fable.exe; the implicit destructor 0x00F29DC0 is a thin row on it. **0x00459537 `CThingGroupDef`** is the implicit constructor, a thin row on `Alloc` 0x00462864.

6. **New tests**: 0x0045FEDE had a test that only printed a line; the new one checks that both pointers reach the assignment, once. 0x004600C6 checked the call, and the new test also checks the two pointers. 0x00457829 checks the same number as before, on the member function.

7. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x004554AA | 0x004550AC |
| 0x00455DE3 | 0x00455DA3 |
| 0x00456182 | 0x004560E1 |
| 0x00457116 | 0x004570D3 |
| 0x004571EE | 0x00457178 |
| 0x0045782F | 0x00457776 |
| 0x0045791A | 0x004578DE |
| 0x004579A6 | 0x00457973 |
| 0x004580F5 | 0x00458033 |
| 0x004582BA | 0x004581F8 |
| 0x0045845A | 0x00458413 |
| 0x004585A1 | 0x00458573 |
| 0x004592EC | 0x00459102 |
| 0x0045943C | 0x00454D9E |
| 0x00459471 | 0x00454DF4 |
| 0x004594E6 | 0x00454F32 |
| 0x0045951B | 0x00454F7C |
| 0x00459537 | 0x00462864 |
| 0x00459550 | 0x00462864 |
| 0x00459AA2 | 0x00459A6F |
| 0x0047200D | 0x00479574 |
| 0x006710E0 | 0x00670F70 |
| 0x00F29DA0 | 0x00F29D00 |
| 0x00F29DC0 | 0x00F29D00 |

8. **29 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CSpecialAbilitiesPhysicalShieldDef.h, fable_string.h, stlport/fable_containers.h | 2: 0x00457776 0x0045FEDE |
| fable_string.h, stlport/fable_containers.h | 2: 0x00457829 0x00457A83 |
| engine/CSpecialAbilitiesDrainLifeDef.h, fable_string.h, stlport/fable_containers.h | 2: 0x004578DE 0x004600C6 |
| engine/COpinionDeedReactionDef.h, fable_string.h, stlport/fable_containers.h | 2: 0x00471F60 0x00479574 |
| engine/CThingHolySiteDef.h, fable_string.h | 1: 0x00454D9E |
| engine/CThingMarkerDef.h, fable_string.h | 1: 0x00454DF4 |
| engine/CThingVillageDef.h, fable_string.h | 1: 0x00454F32 |
| engine/CThingPhysicalSwitchDef.h, fable_string.h | 1: 0x00454F7C |
| engine/CInventoryDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x004550AC |
| engine/CCombatTypeDef.h, fable_string.h, stlport/fable_containers.h, stlport/fable_map.h | 1: 0x00455DA3 |
| engine/CAppearanceModifierScalingDef.h, engine/CHeroStatsDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x004560E1 |
| engine/CExpressionDef.h, fable_string.h | 1: 0x00456964 |
| engine/CVillagerInteractionsDef.h, fable_string.h | 1: 0x00456F09 |
| engine/CSpecialAbilitiesBattleChargeDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x004570D3 |
| engine/CSpecialAbilitiesMultiStrikeDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00457178 |
| engine/CSpecialAbilitiesHealLifeDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00457973 |
| engine/CSpecialAbilitiesDivineWrathDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00458033 |
| engine/CSpecialAbilitiesUnholyPowerDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x004581F8 |
| engine/CSoundDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00458413 |
| engine/CArmourDef.h, fable_string.h, stlport/fable_map.h | 1: 0x00458573 |
| engine/CThingObjectDef.h, fable_string.h | 1: 0x00459102 |
| engine/CBrainDef.h, engine/CBrainUpdateZone.h, fable_string.h, stlport/fable_containers.h | 1: 0x00459A6F |
| engine/CThingGroupDef.h | 1: 0x00462864 |
| engine/CThingCreatureDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00670F70 |
| engine/CCutsceneDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00F29D00 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. None.

**Rows (53)**


**Own functions.** All 53 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** The copies of the vector constructor iterator `??_H` in 0x00457178 and 0x00457776, and so in the thin rows 0x004571EE and 0x0045782F, equal their home 0x004038C0 now (48 bytes; 34 at HEAD). The landed rows that spell `CSpecialAbilitiesBattleChargeDef`, `CThingGroupDef` or `CCutsceneDef` with a class of their own (fourteen for the first, two for the second, five for the third) can move to the headers later.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: definition classes write their whole class tables, 53 rows (C_DEFTAB_1)`
- Body: `The constructors of 25 definition classes stand on the shared headers now, and each class table they write has all 25 slots of Fable.exe. The deleting destructors in slot 0 take their names from the PDBs and are written by the compiler beside the table.`
