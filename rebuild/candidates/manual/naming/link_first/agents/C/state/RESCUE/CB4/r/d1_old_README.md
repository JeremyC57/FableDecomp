# C_DEFTAB_1: the definition classes write their whole class tables, 54 landed rows

Account C kit (builder CB4), built from the edits of order 1 of the list of faulty class tables, group DEF. Built at 2b4d555c01. Gated at GATEDSHA. Sixteen shared headers get opt-in switches, off by default; two headers are new (engine/CSpecialAbilitiesBattleChargeDef.h and engine/CThingGroupDef.h).

**Problem.** The constructors of 25 definition classes were landed with small local classes. Their class tables had a wrong deleting destructor in slot 0, missing overrides in slots 18 to 20 or one slot too many, and most deleting destructors carried made-up names.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01230BCC `CDefClassBase` | 25 | not written | right | 0x00F29D00 0x00F29DA0 0x00F29DC0 |
| 0x01230CBC `CParentDefClassBase` | 25 | not written | right | 0x00F29D00 0x00F29DA0 0x00F29DC0 |
| 0x012331FC `CThingHolySiteDef` | 25 | 25 slots, 3 wrong, 1 unnamed | right | 0x00454D9E 0x0045943C |
| 0x01233264 `CThingMarkerDef` | 25 | 25 slots, 3 wrong, 1 unnamed | right | 0x00454DF4 0x00459471 |
| 0x01233334 `CThingVillageDef` | 25 | 25 slots, 3 wrong, 1 unnamed | right | 0x00454F32 0x004594E6 |
| 0x0123339C `CThingPhysicalSwitchDef` | 25 | 1 slot, 1 wrong | right | 0x00454F7C 0x0045951B |
| 0x01233404 `CInventoryDef` | 25 | 25 slots, 3 wrong, 1 unnamed | right | 0x004550AC 0x004554AA |
| 0x01233744 `CCombatTypeDef` | 25 | 25 slots, 3 wrong, 1 unnamed | right | 0x00455DA3 0x00455DE3 |
| 0x012339DC `CHeroStatsDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004560E1 0x00456182 |
| 0x01233D1C `CExpressionDef` | 25 | 26 slots, 4 wrong | right | 0x00456964 |
| 0x01233F24 `CVillagerInteractionsDef` | 25 | 25 slots, 3 wrong | right | 0x00456F09 |
| 0x012340C4 `CSpecialAbilitiesBattleChargeDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004570D3 0x00457116 |
| 0x0123412C `CSpecialAbilitiesMultiStrikeDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00457178 0x004571EE |
| 0x0123439C `CSpecialAbilitiesPhysicalShieldDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00457776 0x0045782F |
| 0x01234404 `CSpecialAbilitiesDrainLifeDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004578DE 0x0045791A |
| 0x0123446C `CSpecialAbilitiesHealLifeDef` | 25 | 25 slots, 3 wrong, 1 unnamed | right | 0x00457973 0x004579A6 |
| 0x0123487C `CSpecialAbilitiesDivineWrathDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00458033 0x004580F5 |
| 0x012348E4 `CSpecialAbilitiesUnholyPowerDef` | 25 | 26 slots, 4 wrong | right | 0x004581F8 0x004582BA |
| 0x012349B4 `CSoundDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00458413 0x0045845A |
| 0x01234AEC `CArmourDef` | 25 | 25 slots, 3 wrong, 1 unnamed | right | 0x00458573 0x004585A1 |
| 0x01234E94 `CThingObjectDef` | 25 | 25 slots, 4 wrong, 1 unnamed | right | 0x00459102 0x004592EC |
| 0x01234F8C `CThingGroupDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00459537 0x00459550 0x00462864 |
| 0x0123520C `CBrainDef` | 25 | 25 slots, 3 wrong | right | 0x00459A6F 0x00459AA2 |
| 0x012361DC `COpinionDeedReactionDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00471F60 0x0047200D 0x00479574 |
| 0x0125B2DC `CThingCreatureDef` | 25 | 1 slot, 1 wrong | right | 0x00670F70 0x006710E0 |
| 0x012FB6E0 `CCutsceneDef` | 25 | 25 slots, 10 wrong | right | 0x00F29D00 0x00F29DA0 0x00F29DC0 |

2 more tables have every slot right, as at HEAD.

2. **Nineteen deleting destructors take their PDB names** (`??_G` with the class of the table). They are thin rows: the file includes the unit that writes the table and has no code of its own. Where a PDB has only the `??_E` form, the file says so. 0x0045845A was named after `LandscapeBackgroundPatch`, 0x0047200D had a parameter of the class `CEngineSubPrimitiveText`; both are slot 0 of the tables of `CSoundDef` (0x012349B4) and `COpinionDeedReactionDef` (0x012361DC).

3. **Three virtual functions take their PDB names**: 0x0045FEDE `CSpecialAbilitiesPhysicalShieldDef::Copy`, 0x004600C6 `CSpecialAbilitiesDrainLifeDef::Copy` and 0x00457829 `CSpecialAbilitiesPhysicalShieldDef::GetSizeofClass` (FableWin.pdb, one PDB). Fable.exe reaches them through the class tables only. The two `Copy` functions jump to the landed assignments 0x0045FEE3 and 0x004600CB.

4. **The destructor in slot 0 follows the bytes.** Where Fable.exe calls a destructor of the class itself, the header declares it under a new switch `_DTOR_DECL`, so that the call stays. Where slot 0 calls the destructor of the base class directly (`COpinionDeedReactionDef`, `CThingGroupDef`, the `CThing...Def` classes with 0x00454B4C), the class declares none. For `CThingObjectDef` that is the new switch FABLE_RETAIL_CTHINGOBJECTDEF_IMPLICIT_DTOR: the shared class declared a destructor, and 0x004592EC would have called it instead of 0x00454B4C.

5. **0x00472033 takes its real name.** It had the generated name `_ForwardCall_00472033`. It is the destructor of `std::vector<EOpinionAttitudeType>` (Ego_d.pdb and FableWin.pdb 0x01A0F7A0), a jump to the landed `~_Vector_base` 0x00472038; its only caller is 0x0047200D, for the member `Attitudes`. Its line in `descriptive_names.tsv` goes. **Thirteen landed objects outside the kit hold a differing copy of it that nothing uses**: 0x0047955B, 0x0067C370, 0x0067C4D0, 0x0067C520, 0x0067C6D0, 0x0067C720, 0x0067C7E0, 0x0067C8B0, 0x0067C9F0, 0x0067CA70, 0x0067CB20, 0x0067D610, 0x0067D6B0. The copy has ~_Vector_base expanded (14 bytes), the home jumps to it (5 bytes). They stand there at HEAD under this name, and no file that these rows read is in the kit. DIFFCOPY_OK.txt has the points (a) to (e) of "Unused copies" for each.

6. **0x00F29D00 `CCutsceneDef`** stood on a chain of base classes with invented members. It uses engine/CCutsceneDef.h now, with the constructors of the bases expanded as in Fable.exe; the implicit destructor 0x00F29DC0 is a thin row on it. **0x00459537 `CThingGroupDef`** is the implicit constructor, a thin row on `Alloc` 0x00462864.

7. **Three tests of deleting destructors are written anew: 0x0045845A, 0x00459AA2 and 0x0047200D.** The row's unit writes the whole class table now, so its object names more functions than the old tests supplied, and they failed at the link. What the old ones checked: the destructor is called once without the flag and once with it, `operator delete` only with bit 0 of the flags, and the object is returned; 0x00459AA2 also checked the pointer the destructor gets, and 0x0047200D that the destructors of the member and of the base each run once per call and that the freed pointer is the object. The new ones check all of this in all three, and no less: also the order of the two destructors in 0x0047200D and the address of its member (+0x3C), a call with another flag (2), which must not free the object, the freed pointer in every test, and that none of the functions supplied for the link alone is called.

8. **Four more new tests**: 0x0045FEDE had a test that only printed a line; the new one checks that both pointers reach the assignment, once. 0x004600C6 checked the call, and the new test also checks the two pointers. 0x00457829 checks the same number as before, on the member function. 0x00472033 had a test that only printed a line; the new one checks that the base destructor runs once, on the same object, and that the vector is not changed.

9. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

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

10. **30 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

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
| stlport/fable_containers.h | 1: 0x00472033 |
| engine/CThingCreatureDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00670F70 |
| engine/CCutsceneDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00F29D00 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. None.

**Rows (54)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x00454D9E | (caller) | own name unchanged; new callee names: none | |
| 0x00454DF4 | (caller) | own name unchanged; new callee names: none | |
| 0x00454F32 | (caller) | own name unchanged; new callee names: none | |
| 0x00454F7C | (caller) | own name unchanged; new callee names: none | |
| 0x004550AC | (caller) | own name unchanged; new callee names: none | |
| 0x004554AA | `CInventoryDef_scalar_deleting_destructor(CInventoryDef *, int, unsigned int)` | `CInventoryDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x00455DA3 | (caller) | own name unchanged; new callee names: none | |
| 0x00455DE3 | `CCombatTypeDef::scalar_deleting_destructor(unsigned int)` | `CCombatTypeDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004560E1 | (caller) | own name unchanged; new callee names: none | |
| 0x00456182 | `CHeroStatsDef_scalar_deleting_destructor(CHeroStatsDef *, int, unsigned int)` | `CHeroStatsDef::deleting destructor(unsigned int)` | Ego_r.pdb and FableWin.pdb |
| 0x00456964 | (caller) | own name unchanged; new callee names: none | |
| 0x00456F09 | (caller) | own name unchanged; new callee names: none | |
| 0x004570D3 | (caller) | own name unchanged; new callee names: none | |
| 0x00457116 | `CSpecialAbilitiesBattleChargeDef_scalar_deleting_destructor(void *, int, unsigned int)` | `CSpecialAbilitiesBattleChargeDef::deleting destructor(unsigned int)` | Ego_r.pdb |
| 0x00457178 | (caller) | own name unchanged; new callee names: none | |
| 0x004571EE | `CSpecialAbilitiesMultiStrikeDef_scalar_deleting_destructor(CSpecialAbilitiesMultiStrikeDef *, int, unsigned in` | `CSpecialAbilitiesMultiStrikeDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x00457776 | (caller) | own name unchanged; new callee names: none | |
| 0x00457829 | `CSpecialAbilitiesPhysicalShieldDef_GetSizeofClass(CSpecialAbilitiesPhysicalShieldDef const *)` | `CSpecialAbilitiesPhysicalShieldDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x0045782F | `CSpecialAbilitiesPhysicalShieldDef_scalar_deleting_destructor(CSpecialAbilitiesPhysicalShieldDef *, int, unsig` | `CSpecialAbilitiesPhysicalShieldDef::deleting destructor(unsigned int)` | Ego_r.pdb |
| 0x004578DE | (caller) | own name unchanged; new callee names: none | |
| 0x0045791A | `CSpecialAbilitiesDrainLifeDef_scalar_deleting_destructor(CSpecialAbilitiesDrainLifeDef *, int, unsigned int)` | `CSpecialAbilitiesDrainLifeDef::deleting destructor(unsigned int)` | Ego_r.pdb |
| 0x00457973 | (caller) | own name unchanged; new callee names: none | |
| 0x004579A6 | `CSpecialAbilitiesHealLifeDef_scalar_deleting_destructor(CSpecialAbilitiesHealLifeDef *, int, unsigned int)` | `CSpecialAbilitiesHealLifeDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x00457A83 | (caller) | own name unchanged; new callee names: none | |
| 0x00458033 | (caller) | own name unchanged; new callee names: none | |
| 0x004580F5 | `CSpecialAbilitiesDivineWrathDef_scalar_deleting_destructor(CSpecialAbilitiesDivineWrathDef *, int, unsigned in` | `CSpecialAbilitiesDivineWrathDef::deleting destructor(unsigned int)` | Ego_r.pdb |
| 0x004581F8 | (caller) | own name unchanged; new callee names: none | |
| 0x004582BA | (caller) | own name unchanged; new callee names: none | |
| 0x00458413 | (caller) | own name unchanged; new callee names: none | |
| 0x0045845A | `LandscapeBackgroundPatch_vector_deleting_dtor(CLandscapeBackgroundPatch *, int, unsigned int)` | `CSoundDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x00458573 | (caller) | own name unchanged; new callee names: none | |
| 0x004585A1 | `CArmourDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CArmourDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x00459102 | (caller) | own name unchanged; new callee names: none | |
| 0x004592EC | `CThingObjectDef::ScalarDeletingDestructor(unsigned int)` | `CThingObjectDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x0045943C | `CThingHolySiteDef::ScalarDeletingDestructor(unsigned int)` | `CThingHolySiteDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x00459471 | `CThingMarkerDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CThingMarkerDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004594E6 | `CThingVillageDef::ScalarDeletingDestructor(unsigned int)` | `CThingVillageDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x0045951B | `CThingPhysicalSwitchDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CThingPhysicalSwitchDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x00459537 | (caller) | own name unchanged; new callee names: none | |
| 0x00459550 | `CThingGroupDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CThingGroupDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x00459A6F | (caller) | own name unchanged; new callee names: none | |
| 0x00459AA2 | (caller) | own name unchanged; new callee names: none | |
| 0x0045FEDE | `CSpecialAbilitiesPhysicalShieldDef_Copy(CSpecialAbilitiesPhysicalShieldDef *, void *, CDefClassBase const *)` | `CSpecialAbilitiesPhysicalShieldDef::Copy(CDefClassBase const *)` | Ego_r.pdb and FableWin.pdb |
| 0x004600C6 | `CSpecialAbilitiesDrainLifeDef_Copy(CSpecialAbilitiesDrainLifeDef *, void *)` | `CSpecialAbilitiesDrainLifeDef::Copy(CDefClassBase const *)` | Ego_r.pdb and FableWin.pdb |
| 0x00462864 | (caller) | own name unchanged; new callee names: none | |
| 0x00471F60 | (caller) | own name unchanged; new callee names: 0x00471F97 | |
| 0x0047200D | `COpinionDeedReactionDef_scalar_deleting_dtor(CEngineSubPrimitiveText *, int, unsigned int)` | `COpinionDeedReactionDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x00472033 | `_ForwardCall_00472033` | `std::vector<EOpinionAttitudeType>::~vector<EOpinionAttitudeType>(void)` | FableWin.pdb |
| 0x00479574 | (caller) | own name unchanged; new callee names: none | |
| 0x00670F70 | (caller) | own name unchanged; new callee names: none | |
| 0x006710E0 | `CThingCreatureDef_scalar_deleting_destructor(CThingCreatureDef *, int, unsigned int)` | `CThingCreatureDef::deleting destructor(unsigned int)` | Ego_r.pdb |
| 0x00F29D00 | (caller) | own name unchanged; new callee names: none | |
| 0x00F29DA0 | (caller) | own name unchanged; new callee names: none | |
| 0x00F29DC0 | (caller) | own name unchanged; new callee names: none | |

**Own functions.** All 54 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at b25811b4f3: pre-check PASS; step 4: 69 of 69 rows; step 4c: 139 references, 0 BAD; step 4d: 57 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 57 OK. Behaviour tests, `logs/kit_tests.log`: 57 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

No line had to be corrected.

**Open, as at HEAD.** The copies of the vector constructor iterator `??_H` in 0x00457178 and 0x00457776, and so in the thin rows 0x004571EE and 0x0045782F, equal their home 0x004038C0 now (48 bytes; 34 at HEAD). The landed rows that spell `CSpecialAbilitiesBattleChargeDef`, `CThingGroupDef` or `CCutsceneDef` with a class of their own (fourteen for the first, two for the second, five for the third) can move to the headers later.

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing

- Queue subject: `land: definition classes write their whole class tables, 54 rows (C_DEFTAB_1)`
- Body: `The constructors of 25 definition classes stand on the shared headers now, and each class table they write has all 25 slots of Fable.exe. The deleting destructors in slot 0 take their names from the PDBs and are written by the compiler beside the table.`
