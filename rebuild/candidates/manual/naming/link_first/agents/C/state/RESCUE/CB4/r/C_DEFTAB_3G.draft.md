# C_DEFTAB_3G: definition classes with maps, vectors and typed members: constructors with whole class tables, and the functions of those tables under their PDB names, 60 landed rows

Account C kit (builder CB4), built from the edits of orders 2 and 3 of the list of faulty class tables, group DEF. Built at BASESHA. Gated at GATEDSHA. Five shared headers get opt-in switches, off by default: engine/CActionUseDef.h and engine/CSmashableDef.h (`FABLE_RETAIL_<CLASS>_MEMBER_TYPES`), engine/CWeaponDef.h (`FABLE_RETAIL_CWEAPONDEF_RELOADSPEEDRANGE`), engine/CObjectAugmentationParticleSet.h (`FABLE_RETAIL_COBJECTAUGMENTATIONPARTICLESET_INLINE_CTOR`) and engine/CAnimationSet.h (`FABLE_RETAIL_CANIMATIONSET_CTOR_DECL`, `FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYOUT`, `FABLE_RETAIL_CANIMATIONSET_ASSIGN_DECL`).

**Problem.** The constructors of these definition classes were landed with small local classes and wrote a class table with one or two slots in place of 25. In many of the tables a function of the class itself also had a made-up name.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES

2. **0x004E9627 is `CObjectAugmentationParticleSet::CObjectAugmentationParticleSet()`** (FableWin.pdb 0x01BA52BF, one PDB), not `CDateAndTime`. The bytes set a float at +0x00 to 0 and the six words of the two arrays at +0x14 and +0x20, which are `PeriodSecs`, `StartPoint` and `EndPoint` of Ego_r.pdb. Its only caller, 0x004E9550, had the right name for it already. It is a thin row on the unit of 0x004E2612 (`CWeaponDef`), which expands the constructor (0x004E2628 to 0x004E2640) and leaves this copy (Option S). FableWin.pdb has the function in tc_register.obj, a file that only uses the class, so it is an inline function and pick-any (`HOME_CHANGE.tsv`).

3. **Members with their own type.** Where a constructor of Fable.exe sets a member through the constructor of the member's class, the store stands behind the store of the class table; with a plain `long` and an initialiser VC7.1 puts it before. The header switches named above give such members their type of Ego_r.pdb.

4. **Maps and vectors.** The constructors call the map constructors out of line, as Fable.exe does, and bind them by their STLport names; at HEAD some of them called stand-in classes (`CMember_004df7ff`, `CPrerequisiteMap`, `CMapLongDefString`, `CMapLongComboMultiplierData`, `CMapStatIncreasePerHitType`). The switches of stlport/fable_map.h and stlport/fable_containers.h which keep them out of line are used by other rows already.

5. **0x00471832 is `CAnimationSet::operator=`** (Ego_r.pdb, Ego_d.pdb, FableWin.pdb); it was landed as the assignment of a class made from its address. 0x004EBBF2 calls it, and so does the landed 0x004717C7, which had the right name for it. The old test checked a class of its own; the new one links the row and checks the call, each member and the bytes that stay.

6. **Four map constructors take their STLport names**, because constructors of this kit call them: 0x004DF7D3 (`CQuestCardDef::Prerequisites`), 0x004DF7FF (`std::map<EClothingSuitPart, long>`), 0x004EB953 and 0x004EB971 (`CHeroExperienceDef`). They had names made from their addresses. Their units have the form of the landed 0x00453554. The tree constructors and tree base constructors behind them come with them, for the same reason: 0x004DD0EE, 0x004DD12F, 0x004DD233, 0x004DD25D and 0x004DB771, 0x004DB7BE, 0x004DB8D7, 0x004DB8FB.

7. **0x0047367A `CPersistContext::Transfer<CAnimationSet>`** had a class of its own whose destructor it bound to 0x00461F3B. That address is the destructor of the vector inside `CAnimationSet::Anims` (its landed name); `~CAnimationSet` is a jump to it in Fable.exe (0x0046A12B). On engine/CAnimationSet.h the row calls the vector destructor by its name, and the copies of `~CAnimationSet` in 0x0046A130 and 0x004EA1F0 have no wrong home any more.

8. **Homes of the slots 0, 18, 19 and 20** take the PDB names of the table's class. The deleting destructors are thin rows on the constructor's unit (Option S, owner ruling of 2026-11-24).

9. **Three compiler-generated destructors change from a strong function to a pick-any copy** (HOME_CHANGE.tsv): 0x0045CE22 `CEntitySoundDef::~CEntitySoundDef`, landed with the name of a `CAIStateGroup_HoverHornetQueen`; 0x004E27E0 `CExperienceDef::~CExperienceDef`, landed as `CDefPointeeBase_Derived_004e27e0`; and 0x0045645D `CSoundMap::~CSoundMap`, landed as `CSystemRegistry_dtor`. The class records of Ego_r.pdb and FableWin.pdb flag all three as compiler-generated, and none stores a class table of its own (EXTRA_RULES, 2026-12-19). The name of 0x0045645D stands in FableWin.pdb only (one PDB). They are thin rows on the constructor units 0x0045647D and 0x004E0860, which write them beside the class table.

10. **Four more compiler-generated functions become pick-any** (`HOME_CHANGE.tsv`), because objects of this kit hold a copy of them: the destructors 0x0045641A `~CAppearanceModifierDef`, 0x004E2365 `~CQuestCardDef` and 0x004E3D4A `~CWeaponDef`, each called by its deleting destructor only, and the constructor 0x0046FECE `CAppearanceModifierGraphics`, called by 0x0046FE40 only. Ego_r.pdb and FableWin.pdb flag all four as compiler-generated. They keep their names and are thin rows. No landed object outside the kit holds a copy of one.

11. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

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

12. **35 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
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

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB. All new names are, apart from deleting destructors, which the compiler writes, and `??$Transfer@VCAnimationSet@@@CPersistContext@@QAEXAAVCAnimationSet@@@Z`. Both PDBs know this template only with the member name in front (`QAEXPBDAAV...`, Ego_r.pdb 0x0047F5DE, FableWin.pdb 0x01998A2D). Retail passes one argument and ends in `ret 4`, so the one-argument form is right, like ten landed homes of the template.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. 

**Rows (60)**


**Own functions.** All 60 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** The assignment of the vector in `CAnimationSet`, 0x00471865, keeps its landed name `CAnimationVector::operator=`: its own name goes with those of its callees 0x0047197A and 0x00471A4F. The constructor 0x004E7CC3 of `CTCInventoryClothing` still calls 0x004DF7FF by a stand-in name, as at HEAD; the row stands on the list of the CTC tables. 0x0045D2D1 still calls 0x0045645D (`CSoundMap::~CSoundMap`) by its stand-in name. The other definition classes with a missing or a second local model follow in later kits.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: definition constructors with maps and typed members write whole class tables, 60 rows (C_DEFTAB_3G)`
- Body: `The constructors of these definition classes stand on the shared headers, and every class table they write has all 25 slots of Fable.exe. The functions in those tables that had landed as free functions with made-up names are members of the class again.`
