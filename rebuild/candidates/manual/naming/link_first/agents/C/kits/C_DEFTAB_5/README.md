# C_DEFTAB_5: definition classes: the unit of Alloc writes the constructor, the deleting destructor and the whole class table, 28 landed rows

Account C kit (builder CB4), built from the edits of orders 2 and 3 of the list of faulty class tables, group DEF. Built at 6efdb3cd16. Gated at b7c697be8c. Eight shared headers get opt-in switches (`FABLE_RETAIL_<CLASS>_ALLOC`, `_DEF_OVERRIDES`, `FABLE_RETAIL_CENGINEDEF_CLASS`), off by default: engine/CBuyHouseDef.h, engine/CCameraCollisionDef.h, engine/CConfigOptionsDefaultsDef.h, engine/CContextSensitiveItemDef.h, engine/CEngineDef.h, engine/COccupiableDef.h, engine/CStockItemDef.h and engine/CVillageMemberDef.h. engine/CDragonActionHoverDef.h is new.

**Problem.** `Alloc` and the constructor of these definition classes were landed with small local classes and wrote a class table with one slot in place of 25. Most of the `Alloc` functions and some functions of the class table also had made-up names.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01230BA0 `CDefPointeeBase` | 10 | 1 slot | right | 0x00433F90 0x00434240 0x004343F0 0x00434660 0x0044C368 0x0044C5E9 0x0044F969 0x0044F98D 0x0044FEC7 0x0044FEEB 0x004D324B 0x004D40FE 0x004D4E66 0x004D6239 0x004D7A0F 0x004D7B5B 0x004D7B7F 0x004D8482 0x004D84A6 0x004D88FC 0x004D8920 0x004D9465 0x004D9489 0x004DA7AD 0x004DA7D1 |
| 0x01230BCC `CDefClassBase` | 25 | 1 slot | right | 0x00433F90 0x00434240 0x004343F0 0x00434660 |
| 0x01230CBC `CParentDefClassBase` | 25 | 1 slot | right | 0x00433F90 0x00434240 0x004343F0 0x00434660 |
| 0x0123118C `CEngineDef` | 25 | 1 slot | right | 0x00433F90 0x004343F0 |
| 0x0123125C `CConfigOptionsDefaultsDef` | 25 | 1 slot | right | 0x00434240 0x00434660 |
| 0x0123227C `CContextSensitiveItemDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C368 0x0044F969 0x0044F98D |
| 0x01232814 `CDragonActionHoverDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C5E9 0x0044FEC7 0x0044FEEB |
| 0x0123A61C `CBuyHouseDef` | 25 | 1 slot, 1 unnamed | right | 0x004D324B 0x004D7B5B 0x004D7B7F |
| 0x0123B74C `CStockItemDef` | 25 | 1 slot, 1 unnamed | right | 0x004D40FE 0x004D8482 0x004D84A6 |
| 0x0123C514 `COccupiableDef` | 25 | 1 slot, 1 unnamed | right | 0x004D4E66 0x004D88FC 0x004D8920 |
| 0x0123DFBC `CCameraCollisionDef` | 25 | 1 slot, 1 unnamed | right | 0x004D6239 0x004D9465 0x004D9489 |
| 0x0123E854 `CVillageMemberDef` | 25 | 1 slot, 1 unnamed | right | 0x004D7A0F 0x004DA7AD 0x004DA7D1 |

2. **Constructor and deleting destructor are thin rows on the unit of `Alloc`** (Option S, owner ruling of 2026-11-24): they have no code of their own. Both PDBs mark the default constructor of each class as compiler-generated in the type records (rule R1, owner, 2026-12-06).

3. **0x0045406A and 0x004E0D33** (`Copy`, slot 19) and **0x004D4110** (`GetSizeofClass`, slot 20) were free functions; they are members of the class of their table again.

4. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x00433F90 | 0x004343F0 |
| 0x00434240 | 0x00434660 |
| 0x0044C368 | 0x0044F969 |
| 0x0044C5E9 | 0x0044FEC7 |
| 0x0044F98D | 0x0044F969 |
| 0x0044FEEB | 0x0044FEC7 |
| 0x004D324B | 0x004D7B5B |
| 0x004D40FE | 0x004D8482 |
| 0x004D4E66 | 0x004D88FC |
| 0x004D6239 | 0x004D9465 |
| 0x004D7A0F | 0x004DA7AD |
| 0x004D7B7F | 0x004D7B5B |
| 0x004D84A6 | 0x004D8482 |
| 0x004D8920 | 0x004D88FC |
| 0x004D9489 | 0x004D9465 |
| 0x004DA7D1 | 0x004DA7AD |

5. **12 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CDragonActionHoverDef.h | 2: 0x0044FEC7 0x0045406A |
| engine/CDefString.h, engine/CEngineDef.h, engine/CVectorMap.h, fable_string.h | 1: 0x004343F0 |
| engine/CConfigOptionsDefaultsDef.h, engine/CDefString.h, engine/CVectorMap.h, fable_string.h | 1: 0x00434660 |
| engine/CContextSensitiveItemDef.h | 1: 0x0044F969 |
| engine/CStockItemDef.h, fable_string.h | 1: 0x004D4110 |
| engine/CBuyHouseDef.h | 1: 0x004D7B5B |
| engine/CStockItemDef.h | 1: 0x004D8482 |
| engine/COccupiableDef.h | 1: 0x004D88FC |
| engine/CCameraCollisionDef.h | 1: 0x004D9465 |
| engine/CVillageMemberDef.h | 1: 0x004DA7AD |
| fable_string.h | 1: 0x004E0D33 |

6. **Two thin rows outside the list come along unedited:** 0x004340B0 (deleting destructor of `CEngineDef`) includes the file of 0x00433F90, and 0x00434340 (deleting destructor of `CConfigOptionsDefaultsDef`) includes the file of 0x00434240. Both files are thin rows themselves now, so the text of the two rows reaches 0x004343F0 and 0x00434660. Their files stay as they are, their objects were built and compared again: byte-equal, 25 right slots. The kit has 30 rows with them, 28 of them edited.

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB. All new names are.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. `Alloc` returns `CDefClassBase*` in both PDBs, not a pointer to the class itself; the rows whose landed name said otherwise take the PDB form.

**Rows (28)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x00433F90 | (caller) | own name unchanged; new callee names: none | |
| 0x00434240 | (caller) | own name unchanged; new callee names: none | |
| 0x004343F0 | (caller) | own name unchanged; new callee names: none | |
| 0x00434660 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C368 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C5E9 | (caller) | own name unchanged; new callee names: none | |
| 0x0044F969 | `CContextSensitiveItemDef_Alloc(void)` | `CContextSensitiveItemDef::Alloc(void)` | Ego_r.pdb and FableWin.pdb |
| 0x0044F98D | `CContextSensitiveItemDef::ScalarDeletingDestructor(unsigned int)` | `CContextSensitiveItemDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x0044FEC7 | (caller) | own name unchanged; new callee names: none | |
| 0x0044FEEB | `CDragonActionHoverDef::ScalarDeletingDestructor(unsigned int)` | `CDragonActionHoverDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x0045406A | `CDragonActionHoverDef_Copy(CDragonActionHoverDef *, void *, CDragonActionHoverDef const *)` | `CDragonActionHoverDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x004D324B | (caller) | own name unchanged; new callee names: none | |
| 0x004D40FE | (caller) | own name unchanged; new callee names: none | |
| 0x004D4110 | `CStockItemDef_GetSizeofClass(void)` | `CStockItemDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004D4E66 | (caller) | own name unchanged; new callee names: none | |
| 0x004D6239 | (caller) | own name unchanged; new callee names: none | |
| 0x004D7A0F | (caller) | own name unchanged; new callee names: none | |
| 0x004D7B5B | `Create_CBuyHouseDef(void)` | `CBuyHouseDef::Alloc(void)` | Ego_r.pdb and FableWin.pdb |
| 0x004D7B7F | `CBuyHouseDef_scalar_deleting_destructor(CBuyHouseDef *, int, unsigned int)` | `CBuyHouseDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004D8482 | `CStockItemDef_Alloc(void)` | `CStockItemDef::Alloc(void)` | Ego_r.pdb and FableWin.pdb |
| 0x004D84A6 | `CStockItemDef_scalar_deleting_destructor(CStockItemDef *, int, unsigned int)` | `CStockItemDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004D88FC | `COccupiableDef_Alloc(void)` | `COccupiableDef::Alloc(void)` | Ego_r.pdb and FableWin.pdb |
| 0x004D8920 | `COccupiableDef_scalar_deleting_destructor(COccupiableDef *, int, unsigned int)` | `COccupiableDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004D9465 | `CCameraCollisionDef_Alloc(void)` | `CCameraCollisionDef::Alloc(void)` | Ego_r.pdb and FableWin.pdb |
| 0x004D9489 | `CCameraCollisionDef_scalar_deleting_destructor(CCameraCollisionDef *, int, unsigned int)` | `CCameraCollisionDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004DA7AD | `Create_CVillageMemberDef(void)` | `CVillageMemberDef::Alloc(void)` | Ego_r.pdb and FableWin.pdb |
| 0x004DA7D1 | `CVillageMemberDef_scalar_deleting_destructor(CVillageMemberDef *, int, unsigned int)` | `CVillageMemberDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004E0D33 | `COccupiableDef_Copy(COccupiableDef *, int, COccupiableDef const *)` | `COccupiableDef::Copy(CDefClassBase const *)` | FableWin.pdb |

**Own functions.** All 30 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at b6a246d80a: pre-check PASS; step 4: 32 of 32 rows; step 4c: 72 references, 0 BAD; step 4d: 30 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 30 OK. Behaviour tests, `logs/kit_tests.log`: 30 rows, 0 not PASS.

**Selection (step 7d).** Seven homes, 0x0044F98D, 0x0044FEEB, 0x004D7B7F, 0x004D84A6, 0x004D8920, 0x004D9489 and 0x004DA7D1, all of them deleting destructors, go from strong to pick-any; the language asks this of a deleting destructor, so they need no line in `HOME_CHANGE.tsv`. No other home changes.

**Used copies that differ, and callees without a home:** none in the 30 objects (step 5; NONAME lines: none).

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

No line had to be corrected.

**Open, as at HEAD.** The definition classes without a shared header follow later.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: definition classes: Alloc, constructor and whole class table from one unit, with the PDB names, 28 rows (C_DEFTAB_5)`
- Body: `Alloc of these definition classes stands on the shared header now. Its unit also writes the default constructor, the deleting destructor and the class table with all 25 slots of Fable.exe, and the functions concerned have the names of the PDBs.`
