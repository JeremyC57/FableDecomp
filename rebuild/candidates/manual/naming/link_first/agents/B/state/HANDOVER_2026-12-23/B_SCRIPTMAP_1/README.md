# B_SCRIPTMAP_1: the two maps of CScriptBase get their real container and names

Account B link-first kit (B7, two rows by B6). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_SCRIPTMAP_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at the commit in `logs/GATED_AT.txt`.

**Problem.** `CScriptBase::OnScriptedEntityActivated` 0x00CB8960 had local models of both maps and held strong stand-in bodies of two functions it calls: `CEntityScriptMap::LowerBound` (19 bytes; retail 0x00CB9840, 89 bytes) and `_M_insert_overflow` (53 bytes; retail 0x00CBC850, 230 bytes). In a link its own code would have called these bodies and not retail's. The maps' own functions had stand-in or propagated names, twice `CTCVillage::OnInitialActivate`.

**Rows (11).** Both maps are members of CScriptBase: `EntityScripts`, map A, `CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >`, and `EntityScriptBindings`, map B, `CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<...> >`.

| Row | HEAD's name | Name now | Basis |
|---|---|---|---|
| 0x00CB8960 | `CScriptBase::OnScriptedEntityActivated` | the same | Ego_r.pdb, FableWin.pdb |
| 0x00CB8930 | `CScriptBase::PostAddScriptedEntities` | the same | Ego_r.pdb, FableWin.pdb |
| 0x00CBD5D0 | `CEntryScriptVectorMap::InsertEntry` | A `::Insert` | FableWin.pdb, this instance (0x0358EBC0) |
| 0x00CBDFD0 | `CVectorMap_T_16_00cbdfd0::Sort` | A `::Sort` | FableWin.pdb, this instance (0x03590940) |
| 0x00CBE010 | `CTCVillage_OnInitialActivate` | A `::Update` | FableWin.pdb, this instance (0x0358EA20) |
| 0x00CBDFF0 | `CVectorMap_T_12_00cbdff0::Sort` | B `::Sort` | FableWin.pdb, this instance (0x03591300) |
| 0x00CBE030 | `OnInitialActivate(CTCVillage*)` | B `::Update` | FableWin.pdb, this instance (0x0358EF80) |
| 0x00CBA190 | `LowerBound` over a stand-in value type | B `::LowerBound`, non-const | FableWin.pdb, this instance (0x035913A0); iterator type below |
| 0x00CBA1F0 | the same name, also non-const | B `::LowerBound`, const | Ego_r.pdb (0x00C9AFA0) and FableWin.pdb (0x03591630); iterator type below |
| 0x00CBDEF0 | `Sort_SElement16_00cbdef0` | `std::sort` over A's pairs | shared template, no PDB name for this spelling |
| 0x00CBDF70 | `std::sort` over B's pairs | the same | shared template, no PDB name for this spelling |

No name of one map is taken over from the other: FableWin.pdb has Sort and Update of both instances and Insert of A.
Iterators: the PDBs are of builds whose vector iterators are classes; retail's STLport has plain pointers. So `LowerBound` returns `pair<...>*` here, and `sort` takes it, as in all landed rows of these templates.

**Which map a row belongs to.** Sort, Update and Insert have no caller in Fable.exe (E8, E9 and stored addresses counted): retail expands them. The element type follows from what they call. `std::sort` 0x00CBDEF0 is called by 0x00CB8960 for EntityScripts, and its helpers 0x00CBD700, 0x00CBCF20 and 0x00CBB270 are landed as this instance; `std::sort` 0x00CBDF70 is called by 0x00CB8930 for EntityScriptBindings; Insert calls 0x00CBC850, landed as the growth of A's vector.

**Old names.** No landed row binds 0x00CBE010, 0x00CBE030, 0x00CBDFD0, 0x00CBDFF0 or 0x00CBD5D0 under any name. The private names for the two sorts (`CGuiVarTransferBool_sink`, `Sub_notify`, `SetGuiBoolValue`, `InnerActivate_00cbdf70`, `sort` of a local pair) were bound only by rows of this kit. The name `CTCVillage::OnInitialActivate` on other addresses is not touched.

**Change.** All rows use `engine/CScriptBase.h`, `engine/CVectorMap.h` and `stlport/fable_containers.h`; the local container models are gone. 0x00CB8960 calls `CSpawnedFuncBase::SetFuncAsPaused` 0x00F359F0 under its landed name (HEAD: `CActiveEntityScriptBase::SetKillRequested`).

**Header (add-only).** `engine/CEntityScriptBindingBase.h`: opt-in FABLE_RETAIL_CENTITYSCRIPTBINDINGBASE_PUBLIC_CREATE, off by default, leaves out the line `protected:` before `CreateActiveEntityScript`. The type records of all three PDBs give this member of the base class public access, and CScriptBase calls it through the base. Only 0x00CB8960 sets it.

**Copies.** From one.py's lines of all 11 rows: no copy differs from its home. The copies of Sort, Update and Insert in 0x00CB8960, 0x00CB8930, 0x00CBE010 and 0x00CBE030 are IDENTICAL to the new homes (comdat_cmp.py). In 0x00CB8960 the copies of LowerBound (both maps), `_M_insert_overflow`, its three helpers, the pair's copy constructor and placement new are equal to retail. `logs/ALLCOPIES.txt`. __OUTSIDE__

**Home changes, strong -> pick-any (rule 3).** Template instances. Homes: 0x00CBD5D0, 0x00CBDEF0, 0x00CBDFD0, 0x00CBDFF0, 0x00CBE010, 0x00CBE030 (6).

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** The tests of 0x00CBA190 and 0x00CBA1F0 are B6's. The other nine are new and link the row's object; before, each tested a copy of the function in the test itself.
- 0x00CB8960: new script (order of the calls, key order of the map, reference counts), script that stays alive, known script that starts again, known script that is only resumed.
- Sort and Update: range handed to the sort, Dirty cleared after it and not before, neighbours untouched, not dirty, empty map.
- `std::sort`: depth limit and ranges for 1, 3, 16, 17, 20 and 33 entries and none.
- Insert: growth 1, 2, 4, then in place; contents and reference counts. PostAddScriptedEntities: nothing else in the object is written.

**Left.** 0x00CBD5D0 and the other members without a caller are the compiler's own copies; nothing calls them in retail either.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. 

## Landing

- Queue subject: land: B_SCRIPTMAP_1, the maps of active entity scripts and entity script bindings get their real container and names, 11 rows
- Body: 11 rows, one add-only opt-in in engine/CEntityScriptBindingBase.h. 0x00CB8960 no longer defines stand-in bodies of LowerBound and _M_insert_overflow that its own code would call. After B_FASTCOMPARE_1 (three of its rows).
