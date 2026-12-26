# C_DEFTAB_3G: definition classes with maps, vectors and typed members: constructors with whole class tables, and the functions of those tables under their PDB names, 68 landed rows

Account C kit (builder CB4), built from the edits of orders 2 and 3 of the list of faulty class tables, group DEF. Built at f2298cb1fe. Gated at c42e01b5cc. Six shared headers get opt-in switches, off by default: engine/CAppearanceModifierGraphics.h (`FABLE_RETAIL_CAPPEARANCEMODIFIERGRAPHICS_INLINE_CTOR`), engine/CActionUseDef.h and engine/CSmashableDef.h (`FABLE_RETAIL_<CLASS>_MEMBER_TYPES`), engine/CWeaponDef.h (`FABLE_RETAIL_CWEAPONDEF_RELOADSPEEDRANGE`), engine/CObjectAugmentationParticleSet.h (`FABLE_RETAIL_COBJECTAUGMENTATIONPARTICLESET_INLINE_CTOR`) and engine/CAnimationSet.h (`FABLE_RETAIL_CANIMATIONSET_CTOR_DECL`, `FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYOUT`, `FABLE_RETAIL_CANIMATIONSET_ASSIGN_DECL`). engine/CPersistContext.h gets one opt-in switch, `FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERSUBCOMPONENT_NAMED`, off by default: with it off the text is the text at HEAD. engine/CPersistContext_TransferableSubComponent.h and engine/CPersistContext_TransferableSubComponentGenericType.h are new.

**Problem.** The constructors of these definition classes were landed with small local classes and wrote a class table with one or two slots in place of 25. In many of the tables a function of the class itself also had a made-up name. The transfer wrapper of `CTCNoiseDef` had the same fault: a table with one function in place of three.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01230BA0 `CDefPointeeBase` | 10 | 2 slots, 1 wrong, 1 unnamed | right | 0x0044C213 0x0044C253 0x0044F78B 0x0044F7C3 0x004546AF 0x004563FE 0x0045641A 0x0045645D 0x0045647D 0x0045CE06 0x0045CE22 0x0046A130 0x0046CDFC 0x0046FECE 0x004E00BC 0x004E0860 0x004E0900 0x004E1049 0x004E2349 0x004E2365 0x004E2612 0x004E27C4 0x004E27E0 0x004E281F 0x004E2D54 0x004E3D2E 0x004E3D4A 0x004E9627 0x004EA1F0 0x004EB9E8 0x004EBA84 0x004EBB00 |
| 0x01231F7C `CSmashableDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C213 0x0044F78B |
| 0x0123200C `CActionUseDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C253 0x0044F7C3 |
| 0x012330DC `CAppearanceModifierDef` | 25 | 1 slot, 1 unnamed | right | 0x004546AF 0x004563FE 0x0045641A 0x0046FECE |
| 0x01233144 `CThingBuildingDef` | 25 | 1 slot, 1 unnamed | right | 0x00454B5F 0x00459321 |
| 0x012338FC `CPersistContext_TransferableSubComponent<class CTCNoiseDef>` | 3 | 1 slot, 1 unnamed | right | 0x00455F3C |
| 0x01233A44 `CEntitySoundDef` | 25 | 1 slot, 1 unnamed | right | 0x0045645D 0x0045647D 0x0045CE06 0x0045CE22 |
| 0x012354DC `CAppearanceDef` | 25 | 1 slot | right | 0x0046A130 0x0046CDFC |
| 0x0123610C `CAbilityButtonGuiDef` | 25 | 26 slots, 4 wrong | right | 0x0046F1B4 |
| 0x01236244 `CEnvironmentThemeDef` | 25 | 26 slots, 4 wrong | right | 0x0047318D |
| 0x012362E4 `CEngineLocalDetailLayerDef` | 25 | 25 slots, 3 wrong | right | 0x00477460 0x004799A0 |
| 0x01236434 `CAppearanceModifierScalingDef` | 25 | 26 slots, 4 wrong | right | 0x004784B3 |
| 0x0123649C `CAbilityTrackDef` | 25 | 25 slots, 3 wrong | right | 0x00478706 0x0047A3EA |
| 0x01241E44 `CQuestCardDef` | 25 | 1 slot, 1 unnamed | right | 0x004E00BC 0x004E2349 0x004E2365 |
| 0x01242104 `CExperienceDef` | 25 | 1 slot, 1 unnamed | right | 0x004E0860 0x004E27C4 0x004E27E0 |
| 0x0124216C `CHeroSuitDef` | 25 | 1 slot, 1 unnamed | right | 0x004E0900 0x004E281F |
| 0x012424BC `CTavernGameDef` | 25 | 1 slot, 1 unnamed | right | 0x004E1049 0x004E2D54 |
| 0x0124291C `CWeaponDef` | 25 | 1 slot, 1 unnamed | right | 0x004E2612 0x004E3D2E 0x004E3D4A 0x004E9627 |
| 0x0124376C `CAnimatingObjectDef` | 25 | 1 slot, 1 unnamed | right | 0x004EA1F0 0x004EBA84 |
| 0x0124390C `CHeroExperienceDef` | 25 | 1 slot, 1 unnamed | right | 0x004EB9E8 0x004EBB00 |

2. **0x004E9627 is `CObjectAugmentationParticleSet::CObjectAugmentationParticleSet()`** (FableWin.pdb 0x01BA52BF, one PDB), not `CDateAndTime`. The bytes set a float at +0x00 to 0 and the six words of the two arrays at +0x14 and +0x20, which are `PeriodSecs`, `StartPoint` and `EndPoint` of Ego_r.pdb. Its only caller, 0x004E9550, had the right name for it already. It is a thin row on the unit of 0x004E2612 (`CWeaponDef`), which expands the constructor (0x004E2628 to 0x004E2640) and leaves this copy (Option S). FableWin.pdb has the function in tc_register.obj, a file that only uses the class, so it is an inline function and pick-any (`HOME_CHANGE.tsv`).

3. **Members with their own type.** Where a constructor of Fable.exe sets a member through the constructor of the member's class, the store stands behind the store of the class table; with a plain `long` and an initialiser VC7.1 puts it before. The header switches named above give such members their type of Ego_r.pdb.

4. **Maps and vectors.** The constructors call the map constructors out of line, as Fable.exe does, and bind them by their STLport names; at HEAD some of them called stand-in classes (`CMember_004df7ff`, `CPrerequisiteMap`, `CMapLongDefString`, `CMapLongComboMultiplierData`, `CMapStatIncreasePerHitType`). The switches of stlport/fable_map.h and stlport/fable_containers.h which keep them out of line are used by other rows already.

5. **0x00471832 is `CAnimationSet::operator=`** (Ego_r.pdb, Ego_d.pdb, FableWin.pdb); it was landed as the assignment of a class made from its address. 0x004EBBF2 calls it, and so does the landed 0x004717C7, which had the right name for it. The old test checked a class of its own; the new one links the row and checks the call, each member and the bytes that stay.

6. **Four map constructors take their STLport names**, because constructors of this kit call them: 0x004DF7D3 (`CQuestCardDef::Prerequisites`), 0x004DF7FF (`std::map<EClothingSuitPart, long>`), 0x004EB953 and 0x004EB971 (`CHeroExperienceDef`). They had names made from their addresses. Their units have the form of the landed 0x00453554. The tree constructors and tree base constructors behind them come with them, for the same reason: 0x004DD0EE, 0x004DD12F, 0x004DD233, 0x004DD25D and 0x004DB771, 0x004DB7BE, 0x004DB8D7, 0x004DB8FB.

7. **0x0047367A `CPersistContext::Transfer<CAnimationSet>`** had a class of its own whose destructor it bound to 0x00461F3B. That address is the destructor of the vector inside `CAnimationSet::Anims` (its landed name); `~CAnimationSet` is a jump to it in Fable.exe (0x0046A12B). On engine/CAnimationSet.h the row calls the vector destructor by its name, and the copies of `~CAnimationSet` in 0x0046A130 and 0x004EA1F0 have no wrong home any more.

8. **Homes of the slots 0, 18, 19 and 20** take the PDB names of the table's class. The deleting destructors are thin rows on the constructor's unit (Option S, owner ruling of 2026-11-24).

9. **Three compiler-generated destructors change from a strong function to a pick-any copy** (HOME_CHANGE.tsv): 0x0045CE22 `CEntitySoundDef::~CEntitySoundDef`, landed with the name of a `CAIStateGroup_HoverHornetQueen`; 0x004E27E0 `CExperienceDef::~CExperienceDef`, landed as `CDefPointeeBase_Derived_004e27e0`; and 0x0045645D `CSoundMap::~CSoundMap`, landed as `CSystemRegistry_dtor`. The class records of Ego_r.pdb and FableWin.pdb flag all three as compiler-generated, and none stores a class table of its own (EXTRA_RULES, 2026-12-19). The name of 0x0045645D stands in FableWin.pdb only (one PDB). They are thin rows on the constructor units 0x0045647D and 0x004E0860, which write them beside the class table.

10. **Four more compiler-generated functions become pick-any** (`HOME_CHANGE.tsv`), because objects of this kit hold a copy of them: the destructors 0x0045641A `~CAppearanceModifierDef`, 0x004E2365 `~CQuestCardDef` and 0x004E3D4A `~CWeaponDef`, each called by its deleting destructor only, and the constructor 0x0046FECE `CAppearanceModifierGraphics`, called by 0x0046FE40 only. Ego_r.pdb and FableWin.pdb flag all four as compiler-generated. The body of the constructor stays written out, inline in the unit of 0x004546AF behind its size pragma (the header only declares it, behind a switch); the three destructors have the implicit form. They keep their names and are thin rows. No landed object outside the kit holds a copy of one. **0x004546AF is aligned to one byte now, and to 16 at HEAD.** The pragma that compiles the unit for size stands in front of both constructors. 0x004546AF is no multiple of 16, so the new alignment fits the address in Fable.exe and the old one did not; the bytes of the function are the same.

11. **The transfer wrapper of `CTCNoiseDef`.** `CPersistContext::TransferSubComponent<CTCNoiseDef>` 0x00455F3C was landed with a local wrapper class, and the class table 0x012338FC that it wrote had one function; Fable.exe has three. The three had landed with invented names (`vfunc_0`, `vfunc_1`, `vfunc_2`). They lie one behind the other in Fable.exe and are the private overrides of `CPersistContext_TransferableSubComponent<CTCNoiseDef>`:

| Slot | Address | New name | Old name | Ego_r.pdb | FableWin.pdb |
|---|---|---|---|---|---|
| 0 | 0x00455FA0 | `Transfer` | `vfunc_0` | 0x0045A5E2 | 0x019AA1C7 |
| 1 | 0x00455FA8 | `AreDefaultValsApplied` | `vfunc_1` | 0x0045A5EA | 0x019AA1ED |
| 2 | 0x00455FB4 | `SetDefaulValsApplied` | `vfunc_2` | 0x0045A5F6 | 0x019AA206 |

The third name has no `t` in "Default" in both PDBs; the kit keeps that spelling. No landed row calls the three by name.

12. **One class in place of four.** Each of these four rows had a wrapper class and an owner class of its own. They use `CTCNoiseDef` and the wrapper of the shared header now. The interface class `CPersistContext_TransferableSubComponentGenericType` is named in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; its functions are the three overrides, in the order of the class table. Fable.exe has no class table of the interface, so its header declares it `__declspec(novtable)`; the object of 0x00455F3C had written one, `??_7CPersistContext_TransferableSubComponentBase@@6B@`, at HEAD (`VT_GONE.tsv`: that table is gone, and the one table that is left is 0x012338FC).

13. **New tests** for 0x00455FA0, 0x00455FA8 and 0x00455FB4: the old ones tested a copy of the function on a class of their own. The new ones run the code of the shared header through the interface. They check the same as before (the call is handed on, only the flag `DefaultValsApplied` is read or written) and that a second component and the other flags do not change.

14. **The test of 0x0046FECE** links the row as before and checks the same. The row's code comes from the unit of 0x004546AF now, whose class tables name the virtual functions of `CDefClassBase` and `CResource`; the test defines these with empty bodies, and none of them runs.

15. **Functions on a 16-byte boundary.** The definition modules are compiled for size, which aligns a function to one byte. The constructors 0x004799A0, 0x004E0860, 0x004E0900 and 0x004EA1F0 and the destructor 0x004E27E0 were landed with the alignment 16 and stand on such a boundary in Fable.exe, so the kit keeps it: they are compiled for speed (`#pragma optimize("", on)`, the /O2 of the command line; no compiler flag of a row changes), with the same bytes. The deleting destructors beside them stay compiled for size, as Fable.exe has them (28 and 44 bytes). VC7.1 takes the setting of a function that it writes itself from the place that names it first; an inline function that is never called and leaves no code names the class table (and in 0x004E0860 the destructor) under the right setting. It is marked as scaffolding.

16. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x0044F78B | 0x0044C213 |
| 0x0044F7C3 | 0x0044C253 |
| 0x004563FE | 0x004546AF |
| 0x0045641A | 0x004546AF |
| 0x0045645D | 0x0045647D |
| 0x00459321 | 0x00454B5F |
| 0x0045CE06 | 0x0045647D |
| 0x0045CE22 | 0x0045647D |
| 0x0046CDFC | 0x0046A130 |
| 0x0046FECE | 0x004546AF |
| 0x00477460 | 0x004799A0 |
| 0x00478706 | 0x0047A3EA |
| 0x004E2349 | 0x004E00BC |
| 0x004E2365 | 0x004E00BC |
| 0x004E27C4 | 0x004E0860 |
| 0x004E27E0 | 0x004E0860 |
| 0x004E281F | 0x004E0900 |
| 0x004E2D54 | 0x004E1049 |
| 0x004E3D2E | 0x004E9627 |
| 0x004E3D4A | 0x004E2612 |
| 0x004E9627 | 0x004E2612 |
| 0x004EBA84 | 0x004EA1F0 |
| 0x004EBB00 | 0x004EB9E8 |

17. **39 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CPersistContext_TransferableSubComponent.h, engine/CTCNoiseDef.h, fable_string.h | 3: 0x00455FA0 0x00455FA8 0x00455FB4 |
| stlport/fable_map.h | 3: 0x004DB771 0x004DD0EE 0x004DF7D3 |
| engine/EClothingSuitPart.h, stlport/fable_map.h | 3: 0x004DB7BE 0x004DD12F 0x004DF7FF |
| engine/CComboMultiplierData.h, stlport/fable_map.h | 3: 0x004DB8D7 0x004DD233 0x004EB953 |
| engine/CHeroStatIncreaseData.h, engine/EDamageAttribute.h, stlport/fable_map.h | 3: 0x004DB8FB 0x004DD25D 0x004EB971 |
| engine/CAppearanceModifierDef.h, fable_string.h | 2: 0x004546AF 0x004546D5 |
| engine/CExperienceDef.h, fable_string.h | 2: 0x004E0860 0x004E088A |
| engine/CHeroSuitDef.h, fable_string.h | 2: 0x004E0900 0x004E091A |
| engine/CSmashableDef.h | 1: 0x0044C213 |
| engine/CActionUseDef.h | 1: 0x0044C253 |
| engine/CThingBuildingDef.h, fable_string.h | 1: 0x00454B5F |
| engine/CPersistContext.h, engine/CTCNoiseDef.h, fable_string.h | 1: 0x00455F3C |
| engine/CEntitySoundDef.h, fable_string.h | 1: 0x0045647D |
| engine/CAnimationEntry.h, engine/CAppearanceDef.h, fable_string.h | 1: 0x0046A130 |
| engine/CAbilityButtonGuiDef.h | 1: 0x0046F1B4 |
| engine/CAnimationSet.h | 1: 0x00471832 |
| engine/CEnvironmentThemeDef.h | 1: 0x0047318D |
| engine/CAnimationEntry.h, engine/CAnimationSet.h, fable_string.h | 1: 0x0047367A |
| engine/CAppearanceModifierScalingDef.h | 1: 0x004784B3 |
| engine/CQuestCardDef.h, fable_string.h | 1: 0x004E00BC |
| engine/CTavernGameDef.h, fable_string.h | 1: 0x004E1049 |
| engine/CDefString.h, engine/CFloatRange.h, engine/CObjectAugmentationParticleSet.h, engine/CSubDefClassBase.h, engine/CWeaponDef.h, fable_string.h | 1: 0x004E2612 |
| engine/CAnimatingObjectDef.h, engine/CAnimationEntry.h, fable_string.h | 1: 0x004EA1F0 |
| engine/CHeroExperienceDef.h, fable_string.h, stlport/fable_map.h | 1: 0x004EB9E8 |
| engine/CAnimatingObjectDef.h, fable_string.h | 1: 0x004EBBF2 |
| engine/CDataOutputStream.h, engine/CDefString.h, engine/CMemoryDataInputStream.h, fable_string.h | 1: 0x006773F0 |

18. **The constructor 0x00457F73 `CSpecialAbilitiesThunderLightningStormDef::CSpecialAbilitiesThunderLightningStormDef()` is pick-any again. This corrects C_DEFTAB_3F.** Both PDBs flag it as compiler-generated (`tpi_flags.py`), and E2_HOME_2 had landed it as pick-any for that reason; C_DEFTAB_3F defined it outside the class without `inline`, which made it strong. It is defined inline again, and a marked helper in the same file makes the object emit it. Nothing else changes: own bytes, the class table 0x01234814 (25 of 25 slots) and the thin row 0x00458017 are as at HEAD. The constructor 0x0046A130 of `CAppearanceDef` has the same flag in both PDBs and keeps the form of HEAD, pick-any with such a helper.

**Selection.** 36 homes, 0x0044F78B, 0x0044F7C3, 0x00455FA0, 0x00455FA8, 0x00455FB4, 0x004563FE, 0x0045641A, 0x0045645D, 0x00457F73, 0x00459321, 0x0045CE06, 0x0045CE22, 0x0046FECE, 0x004DB771, 0x004DB7BE, 0x004DB8D7, 0x004DB8FB, 0x004DD0EE, 0x004DD12F, 0x004DD233, 0x004DD25D, 0x004DF7D3, 0x004DF7FF, 0x004E2349, 0x004E2365, 0x004E27C4, 0x004E27E0, 0x004E281F, 0x004E2D54, 0x004E3D2E, 0x004E3D4A, 0x004E9627, 0x004EB953, 0x004EB971, 0x004EBA84, 0x004EBB00, go from strong to pick-any. Twelve are deleting destructors, which the compiler writes: 0x0044F78B, 0x0044F7C3, 0x004563FE, 0x00459321, 0x0045CE06, 0x004E2349, 0x004E27C4, 0x004E281F, 0x004E2D54, 0x004E3D2E, 0x004EBA84, 0x004EBB00. Twelve are constructors of STLport's `map`, `_Rb_tree` and `_Rb_tree_base`, so template members: 0x004DB771, 0x004DB7BE, 0x004DB8D7, 0x004DB8FB, 0x004DD0EE, 0x004DD12F, 0x004DD233, 0x004DD25D, 0x004DF7D3, 0x004DF7FF, 0x004EB953, 0x004EB971. Three are members of the class template `CPersistContext_TransferableSubComponent`: 0x00455FA0, 0x00455FA8, 0x00455FB4. The other nine are compiler-generated or inline and stand in `HOME_CHANGE.tsv` with their proof (items 2, 9, 10 and 18): 0x0045641A, 0x0045645D, 0x00457F73, 0x0045CE22, 0x0046FECE, 0x004E2365, 0x004E27E0, 0x004E3D4A, 0x004E9627. Every other copy that a landed object holds of one of the 36 is identical to the home (gate step 6b). No own function goes from pick-any to strong (`TO_STRONG.tsv` is not needed).

**Copies without a landed home.** Five objects, 0x0046A130, 0x0046CDFC, 0x0047367A, 0x004EA1F0 and 0x004EBA84, work with `CAnimationSet` and hold a copy of its destructor, `??1CAnimationSet@@QAE@XZ`. The copies are new with this kit: at HEAD none of the five objects defines the function. Fable.exe has it at 0x0046A12B, five bytes, directly before the constructor 0x0046A130: a jump to 0x00461F3B, the destructor of the vector inside the class. All five copies are that jump with the same target, so they differ from nothing. 0x0046A12B is no landed row, and nothing in Fable.exe refers to it; it can be landed later, as a thin row of 0x0046A130. HEAD binds the name to 0x00461F3B itself, which is wrong; the kit takes that line out (TABLE_CHANGES.tsv). In the five objects only the debug record of the copy itself (`.debug$F`) names it, no code and no class table.

**One local class more.** 0x00471832 declares `CAnimationVector`, the class of the landed home 0x00471865, because `CAnimationSet::operator=` calls that function and its landed name belongs to a class that no shared header has. It goes when 0x00471865 takes its STLport name.

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB. All new names are, apart from deleting destructors, which the compiler writes, and `??$Transfer@VCAnimationSet@@@CPersistContext@@QAEXAAVCAnimationSet@@@Z`. Both PDBs know this template only with the member name in front (`QAEXPBDAAV...`, Ego_r.pdb 0x0047F5DE, FableWin.pdb 0x01998A2D). Retail passes one argument and ends in `ret 4`, so the one-argument form is right, like ten landed homes of the template.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. 

**Rows (68)**

0x00473496 and 0x00458017 are not edited: they are thin rows on the changed files of 0x0047318D and 0x00457F73, so the build compiled them again and proved them like the others.

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x0044C213 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C253 | (caller) | own name unchanged; new callee names: none | |
| 0x0044F78B | `CSmashableDef::ScalarDeletingDestructor(unsigned int)` | `CSmashableDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x0044F7C3 | `CActionUseDef::ScalarDeletingDestructor(unsigned int)` | `CActionUseDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x00453842 | `CSmashableDef_Copy(CSmashableDef *, void *, CSmashableDef const *)` | `CSmashableDef::Copy(CDefClassBase const *)` | Ego_r.pdb and FableWin.pdb |
| 0x004546AF | (caller) | own name unchanged; new callee names: none | |
| 0x004546D5 | `CAppearanceModifierDef_GetSizeofClass(CSpecialAbilitiesDrainLifeDef const *)` | `CAppearanceModifierDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x00454B5F | (caller) | own name unchanged; new callee names: none | |
| 0x00455F3C | (caller) | own name unchanged; new callee names: none | |
| 0x00455FA0 | `CPersistContext_TransferableSubComponent::vfunc_0(void)` | `CPersistContext_TransferableSubComponent<CTCNoiseDef>::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x00455FA8 | `CPersistContext_TransferableSubComponent::vfunc_1(void)` | `CPersistContext_TransferableSubComponent<CTCNoiseDef>::AreDefaultValsApplied(void)` | Ego_r.pdb and FableWin.pdb |
| 0x00455FB4 | `CPersistContext_TransferableSubComponent::vfunc_2(bool)` | `CPersistContext_TransferableSubComponent<CTCNoiseDef>::SetDefaulValsApplied(bool)` | Ego_r.pdb and FableWin.pdb |
| 0x004563FE | `CAppearanceModifierDef::CAppearanceModifierDef_scalar_deleting_destructor(unsigned int)` | `CAppearanceModifierDef::deleting destructor(unsigned int)` | Ego_r.pdb |
| 0x0045641A | (caller) | own name unchanged; new callee names: none | |
| 0x0045645D | `CSystemRegistry_dtor(CSystemRegistry *)` | `CSoundMap::~CSoundMap(void)` | FableWin.pdb |
| 0x0045647D | (caller) | own name unchanged; new callee names: none | |
| 0x00457F73 | (caller) | own name unchanged; new callee names: none | |
| 0x00459321 | `CThingBuildingDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CThingBuildingDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x0045CE06 | `CLandscapeBackgroundPatch_ScalarDeletingDestructor(void *, int, unsigned int)` | `CEntitySoundDef::deleting destructor(unsigned int)` | Ego_r.pdb and FableWin.pdb |
| 0x0045CE22 | `CAIStateGroup_HoverHornetQueen_dtor(CAIStateGroup_HoverHornetQueen *)` | `CEntitySoundDef::~CEntitySoundDef(void)` | Ego_r.pdb and FableWin.pdb |
| 0x0046A130 | (caller) | own name unchanged; new callee names: none | |
| 0x0046CDFC | (caller) | own name unchanged; new callee names: 0x00461F3B | |
| 0x0046F1B4 | (caller) | own name unchanged; new callee names: none | |
| 0x0046FECE | (caller) | own name unchanged; new callee names: none | |
| 0x00471832 | `CBase_00471865_Derived_00471832::operator=(CBase_00471865_Derived_00471832 const &)` | `CAnimationSet::operator=(CAnimationSet const &)` | Ego_r.pdb and FableWin.pdb |
| 0x0047318D | (caller) | own name unchanged; new callee names: none | |
| 0x0047367A | (caller) | own name unchanged; new callee names: 0x00461F3B | |
| 0x00477460 | (caller) | own name unchanged; new callee names: none | |
| 0x004784B3 | (caller) | own name unchanged; new callee names: none | |
| 0x00478706 | (caller) | own name unchanged; new callee names: none | |
| 0x004799A0 | (caller) | own name unchanged; new callee names: none | |
| 0x0047A3EA | (caller) | own name unchanged; new callee names: none | |
| 0x004DB771 | `Alloc_24ByteStruct(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<EQuestCardPrerequisite const, long>>::_Rb_tree_base<std::pair<EQuestCardPrerequisite const, long>>(std::allocator<std::pair<EQuestCardPrerequisite const, long>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004DB7BE | `Alloc_24ByteStruct_2(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<EClothingSuitPart const, long>>::_Rb_tree_base<std::pair<EClothingSuitPart const, long>>(std::allocator<std::pair<EClothingSuitPart const, long>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004DB8D7 | `Alloc_40ByteStruct(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<long const, CComboMultiplierData>>::_Rb_tree_base<std::pair<long const, CComboMultiplierData>>(std::allocator<std::pair<long const, CComboMultiplierData>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004DB8FB | `Alloc_32ByteStruct(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<EDamageAttribute const, CHeroStatIncreaseData>>::_Rb_tree_base<std::pair<EDamageAttribute const, CHeroStatIncreaseData>>(std::allocator<std::pair<EDamageAttribute const, CHeroStatIncreaseData>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004DD0EE | `ListNodeOwner_004dd0ee::CopyBackBufferToTexture_InitSurface1(unsigned long, unsigned long)` | `std::_Rb_tree<EQuestCardPrerequisite, std::pair<EQuestCardPrerequisite const, long>, std::_Select1st<std::pair<EQuestCardPrerequisite const, long>>, std::less<EQuestCardPrerequisite>>::_Rb_tree<EQuestCardPrerequisite, std::pair<EQuestCardPrerequisite const, long>, std::_Select1st<std::pair<EQuestCardPrerequisite const, long>>, std::less<EQuestCardPrerequisite>>(std::less<EQuestCardPrerequisite> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004DD12F | `ListNodeOwner_004dd12f::CopyBackBufferToTexture_InitSurface2(unsigned long, unsigned long)` | `std::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, long>, std::_Select1st<std::pair<EClothingSuitPart const, long>>, std::less<EClothingSuitPart>>::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, long>, std::_Select1st<std::pair<EClothingSuitPart const, long>>, std::less<EClothingSuitPart>>(std::less<EClothingSuitPart> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004DD233 | `ListNodeOwner_004dd233::TextureFormat_Handler_04(unsigned long, unsigned long)` | `std::_Rb_tree<long, std::pair<long const, CComboMultiplierData>, std::_Select1st<std::pair<long const, CComboMultiplierData>>, std::less<long>>::_Rb_tree<long, std::pair<long const, CComboMultiplierData>, std::_Select1st<std::pair<long const, CComboMultiplierData>>, std::less<long>>(std::less<long> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004DD25D | `ListNodeOwner_004dd25d::TextureFormat_Handler_05(unsigned long, unsigned long)` | `std::_Rb_tree<EDamageAttribute, std::pair<EDamageAttribute const, CHeroStatIncreaseData>, std::_Select1st<std::pair<EDamageAttribute const, CHeroStatIncreaseData>>, std::less<EDamageAttribute>>::_Rb_tree<EDamageAttribute, std::pair<EDamageAttribute const, CHeroStatIncreaseData>, std::_Select1st<std::pair<EDamageAttribute const, CHeroStatIncreaseData>>, std::less<EDamageAttribute>>(std::less<EDamageAttribute> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004DF7D3 | `std::map_T_004df7d3::map(void)` | `std::map<EQuestCardPrerequisite, long, std::less<EQuestCardPrerequisite>>::map<EQuestCardPrerequisite, long, std::less<EQuestCardPrerequisite>>(void)` | FableWin.pdb |
| 0x004DF7FF | `std::map_T_004df7ff::map(void)` | `std::map<EClothingSuitPart, long, std::less<EClothingSuitPart>>::map<EClothingSuitPart, long, std::less<EClothingSuitPart>>(void)` | FableWin.pdb |
| 0x004E00BC | (caller) | own name unchanged; new callee names: 0x004DF7D3 | |
| 0x004E0860 | (caller) | own name unchanged; new callee names: none | |
| 0x004E088A | `CExperienceDef_GetSizeofClass(void)` | `CExperienceDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004E0900 | (caller) | own name unchanged; new callee names: 0x004DF7FF | |
| 0x004E091A | `CHeroSuitDef_GetSizeofClass(void)` | `CHeroSuitDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004E1049 | (caller) | own name unchanged; new callee names: none | |
| 0x004E2349 | `CQuestCardDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CQuestCardDef::deleting destructor(unsigned int)` | Ego_r.pdb and FableWin.pdb |
| 0x004E2365 | (caller) | own name unchanged; new callee names: none | |
| 0x004E2612 | (caller) | own name unchanged; new callee names: none | |
| 0x004E27C4 | `CExperienceDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CExperienceDef::deleting destructor(unsigned int)` | Ego_r.pdb and FableWin.pdb |
| 0x004E27E0 | `CDefPointeeBase_Derived_004e27e0::~CDefPointeeBase_Derived_004e27e0(void)` | `CExperienceDef::~CExperienceDef(void)` | Ego_r.pdb and FableWin.pdb |
| 0x004E281F | `CHeroSuitDef_scalar_deleting_destructor(CHeroSuitDef *, int, unsigned char)` | `CHeroSuitDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004E2D54 | `CTavernGameDef::ScalarDeletingDestructor(unsigned int)` | `CTavernGameDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004E3D2E | `CWeaponDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CWeaponDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004E3D4A | (caller) | own name unchanged; new callee names: none | |
| 0x004E9627 | `CDateAndTime(CDateAndTime *)` | `CObjectAugmentationParticleSet::CObjectAugmentationParticleSet(void)` | FableWin.pdb |
| 0x004EA1F0 | (caller) | own name unchanged; new callee names: 0x005DD2E0 | |
| 0x004EB953 | `std::map_T_004eb953::map(void)` | `std::map<long, CComboMultiplierData, std::less<long>>::map<long, CComboMultiplierData, std::less<long>>(void)` | FableWin.pdb |
| 0x004EB971 | `std::map_T_004eb971::map(void)` | `std::map<EDamageAttribute, CHeroStatIncreaseData, std::less<EDamageAttribute>>::map<EDamageAttribute, CHeroStatIncreaseData, std::less<EDamageAttribute>>(void)` | FableWin.pdb |
| 0x004EB9E8 | (caller) | own name unchanged; new callee names: 0x004DF84E, 0x004EB953, 0x004EB971 | |
| 0x004EBA84 | `CAnimatingObjectDef_scalar_deleting_destructor(CAnimatingObjectDef *, int, unsigned char)` | `CAnimatingObjectDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004EBB00 | `CHeroExperienceDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CHeroExperienceDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004EBBF2 | `CAnimatingObjectDef::Copy(CDefClassBase const *)` | `CAnimatingObjectDef::Copy(CDefClassBase const *)` | Ego_r.pdb and FableWin.pdb |
| 0x006773F0 | `CActionUseDef_Transfer::Transfer(CPersistContext &)` | `CActionUseDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |

A name with "no PDB" is a function of STLport 4.6; the PDB builds use another STL. `DESCRIPTIVE.tsv` gives for each the element type and the caller that proves it.

**Own functions.** All 68 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at 3c01214f8c: pre-check PASS; step 4: 75 of 75 rows; step 4c: 178 references, 0 BAD; step 4d: 68 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 67 OK, 1 BETTER. Behaviour tests, `logs/kit_tests.log`: 68 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

The prediction had 44 lines and the pre-check counts 46; the file holds the 46 lines of the pre-check. The eight tree constructors of DESCRIPTIVE.tsv end as "descriptive", since their lines were added after the first pre-check.

**Open, as at HEAD.** The assignment of the vector in `CAnimationSet`, 0x00471865, keeps its landed name `CAnimationVector::operator=`: its own name goes with those of its callees 0x0047197A and 0x00471A4F. The constructor 0x004E7CC3 of `CTCInventoryClothing` still calls 0x004DF7FF by a stand-in name, as at HEAD; the row stands on the list of the CTC tables. 0x0045D2D1 still calls 0x0045645D (`CSoundMap::~CSoundMap`) by its stand-in name. The other definition classes with a missing or a second local model follow in later kits.

**Calls without a name for their home.** `usedcopies.py` prints 11 such lines, 13 at HEAD. Seven are names that this kit gives itself (homes 0x0045CE22, 0x004DD12F, 0x004E27E0). Four stay open: the copies of 0x004DD383 in 0x004E2612, 0x004E3D2E, 0x004E3D4A and 0x004E9627 call the tree base constructor for `EObjectAugmentationType` by its STLport name, and its home 0x004DBA62 still has the stand-in name `Alloc_24ByteStruct_7`.

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 2 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. None of them is used: no class table and no function of the same object refers to one.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??$Transfer@VCDefString@@@CPersistContext@@QAEXPBDAAVCDefString@@@Z` | 0x007E3AA0 | 1: 0x006773F0 | none |
| `??$Transfer@_N@CPersistContext@@QAEXPBDAA_N@Z` | 0x004107C0 | 1: 0x006773F0 | none |

## Landing

- Queue subject: `land: definition constructors with maps and typed members write whole class tables, 68 rows (C_DEFTAB_3G)`
- Body: `The constructors of these definition classes stand on the shared headers, and every class table they write has all 25 slots of Fable.exe. The functions in those tables that had landed as free functions with made-up names are members of the class again.`
