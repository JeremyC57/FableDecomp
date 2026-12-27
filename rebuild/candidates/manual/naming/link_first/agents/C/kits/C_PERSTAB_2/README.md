# C_PERSTAB_2: the two vector tables of the inventory map have the names of the PDBs, 9 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

9 rows. 9 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_PERSTAB_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00614620 | `void GFSerialiseVectorBinaryOut<CUIMiniMapMarker>(CDataOutputStreamWriter &, std::vecto...` | `void GFSerialiseVectorBinaryOut<CTCInventoryMap::CUIMiniMapMarker>(CDataOutputStream &, std::vector<CTCInventoryMap::CUIMiniMapMarker> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00614700 | `void GFSerialiseVectorBinaryOut<CTCInventoryMap::CUIRegionInfo>(CDataOutputStreamWriter...` | `void GFSerialiseVectorBinaryOut<CTCInventoryMap::CUIRegionInfo>(CDataOutputStream &, std::vector<CTCInventoryMap::CUIRegionInfo> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00614AF0 | `void CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferBinaryIn(CMemoryDataInp...` | `void CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferBinaryIn(CMemoryDataInputStream &, CTCInventoryMap::CUIMiniMapMarker &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00619050 | `void CRetailVector_elem28::resize(unsigned long, SElement28 const &)` | `void std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(unsigned int, CTCInventoryMap::CUIMiniMapMarker const &)` | STLport 4.6 (`const T&`); the class from Ego_r.pdb, FableWin.pdb and the RTTI of 0x01257164 |
| 0x00619220 | `void CRetailVectorSPersistRecord1C::resize(unsigned int)` | `void std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006193B0 | `void CPersistContext_TransferableVector::Resize(long)` | `void CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::Resize(long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006194A0 | `void GFSerialiseVectorBinaryIn<CUIMiniMapMarker>(CMemoryDataInputStreamReader &, std::v...` | `void GFSerialiseVectorBinaryIn<CTCInventoryMap::CUIMiniMapMarker>(CMemoryDataInputStream &, std::vector<CTCInventoryMap::CUIMiniMapMarker> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00619710 | `void CPersistContext::Transfer<CUIMiniMapMarker>(char const *, vector<CUIMiniMapMarker> &)` | `void CPersistContext::TransferVector<CTCInventoryMap::CUIMiniMapMarker>(char const *, std::vector<CTCInventoryMap::CUIMiniMapMarker> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006197D0 | `void CPersistContext::Transfer<CUIRegionInfo>(char const *, vector<CUIRegionInfo> &)` | `void CPersistContext::TransferVector<CTCInventoryMap::CUIRegionInfo>(char const *, std::vector<CTCInventoryMap::CUIRegionInfo> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00616D50 | `CTCInventoryMap::CUIMiniMapMarker * std::vector<CTCInventoryMap::CUIMiniMapMarker>::erase(CTCInventoryMap::CUIMiniMap...` | 0x00619050, 0x00619710 |
| 0x00616DA0 | `CTCInventoryMap::CUIRegionInfo * std::vector<CTCInventoryMap::CUIRegionInfo>::erase(CTCInventoryMap::CUIRegionInfo *,...` | 0x006197D0 |
| 0x00618860 | `void std::vector<CTCInventoryMap::CUIMiniMapMarker>::_M_fill_insert(CTCInventoryMap::CUIMiniMapMarker *, unsigned int...` | 0x00619050 |
| 0x00619560 | `void GFSerialiseVectorBinaryIn<CTCInventoryMap::CUIRegionInfo>(CMemoryDataInputStream &, std::vector<CTCInventoryMap:...` | 0x006197D0 |
| 0x01257164 | `const CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::`vftable'` | 0x00619710 |
| 0x01257178 | `const CPersistContext_TransferableVector<CTCInventoryMap::CUIRegionInfo>::`vftable'` | 0x006197D0 |

**Not a plain rename.** `CPersistContext::TransferVector` for `CTCInventoryMap::CUIMiniMapMarker` and `::CUIRegionInfo` had local copies of the element types outside their class and a table of one slot. The functions behind the slots and beside them stood under made-up element types (`SPersistRecord1C`, `CRetailVector_elem28`) or local stream classes. A call through a missing slot would read the bytes behind the table. The kit has 9 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122DEE8 | `CPersistContext_TransferableVectorGenericType` | 4 | 1 | 1 | 4 | 0 | 0x00619710 0x006197D0 |
| 0x01257164 | `?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@` | 4 | - | - | 4 | 0 | 0x00619710 |
| 0x01257178 | `?$CPersistContext_TransferableVector@VCUIRegionInfo@CTCInventoryMap@@` | 4 | - | - | 4 | 0 | 0x006197D0 |

**Renamed homes.** 9 homes change their name. 8 of the new names are in the PDBs. Not in this spelling in a PDB: 0x00619050; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x00614620 | `??$GFSerialiseVectorBinaryOut@UCUIMiniMapMarker@@@@YIXAAUCDataOutputStreamWriter@@AAV?$vector@UCUIMiniMapMarker@@@std@@@Z` | `??$GFSerialiseVectorBinaryOut@VCUIMiniMapMarker@CTCInventoryMap@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z` |
| 0x00614700 | `??$GFSerialiseVectorBinaryOut@VCUIRegionInfo@CTCInventoryMap@@@@YIXAAUCDataOutputStreamWriter@@AAV?$vector@VCUIRegionInfo@CTCInventoryMap@@@std@@@Z` | `??$GFSerialiseVectorBinaryOut@VCUIRegionInfo@CTCInventoryMap@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCUIRegionInfo@CTCInventoryMap@@V?$allocator@VCUIRegionInfo@CTCInventoryMap@@@std@@@std@@@Z` |
| 0x00614AF0 | `?TransferBinaryIn@?$CPersistTraits@VCUIMiniMapMarker@CTCInventoryMap@@@@QAEXPAVCMemoryDataInputStream@@PAVCUIMiniMapMarker@CTCInventoryMap@@@Z` | `?TransferBinaryIn@?$CPersistTraits@VCUIMiniMapMarker@CTCInventoryMap@@@@QAEXAAVCMemoryDataInputStream@@AAVCUIMiniMapMarker@CTCInventoryMap@@@Z` |
| 0x00619050 | `?resize@CRetailVector_elem28@@QAEXKABUSElement28@@@Z` | `?resize@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@QAEXIABVCUIMiniMapMarker@CTCInventoryMap@@@Z` |
| 0x00619220 | `?resize@CRetailVectorSPersistRecord1C@@QAEXI@Z` | `?resize@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@QAEXI@Z` |
| 0x006193B0 | `?Resize@CPersistContext_TransferableVector@@UAEXJ@Z` | `?Resize@?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@EAEXJ@Z` |
| 0x006194A0 | `??$GFSerialiseVectorBinaryIn@UCUIMiniMapMarker@@@@YIXAAUCMemoryDataInputStreamReader@@AAV?$vector@UCUIMiniMapMarker@@@std@@@Z` | `??$GFSerialiseVectorBinaryIn@VCUIMiniMapMarker@CTCInventoryMap@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z` |
| 0x00619710 | `??$Transfer@UCUIMiniMapMarker@@@CPersistContext@@QAEXPBDAAU?$vector@UCUIMiniMapMarker@@@@@Z` | `??$TransferVector@VCUIMiniMapMarker@CTCInventoryMap@@@CPersistContext@@QAEXPBDAAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z` |
| 0x006197D0 | `??$Transfer@UCUIRegionInfo@@@CPersistContext@@QAEXPBDAAU?$vector@UCUIRegionInfo@@@@@Z` | `??$TransferVector@VCUIRegionInfo@CTCInventoryMap@@@CPersistContext@@QAEXPBDAAV?$vector@VCUIRegionInfo@CTCInventoryMap@@V?$allocator@VCUIRegionInfo@CTCInventoryMap@@@std@@@std@@@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00614620 | C2DVector CCharString CDataOutputStream CDataOutputStreamWriter CPersistTraits CUIMiniMapMarker vector | none |
| 0x00614700 | CDataOutputStream CDataOutputStreamWriter CPersistTraits CTCInventoryMap CUIRegionInfo vector | none |
| 0x00614AF0 | C2DVector CCharString CDataInputStream CMemoryDataInputStream CMemoryDataInputStreamReader CTCInventoryMap CUIMiniMapMarker | none |
| 0x00619050 | CRetailVector_elem28 SElement28 | none |
| 0x00619220 | CCharString CRetailVectorSPersistRecord1C SPersistRecord1C | none |
| 0x006193B0 | CCharString CPersistContext_TransferableVector CRetailVectorSPersistRecord1C SPersistRecord1C | none |
| 0x006194A0 | C2DVector CCharString CDataInputStream CMemoryDataInputStreamReader CPersistTraits CUIMiniMapMarker vector | none |
| 0x00619710 | CPersistContext CPersistContext_TransferableVector CPersistContext_TransferableVectorGenericType vector | none |
| 0x006197D0 | CPersistContext CPersistContext_TransferableVector CPersistContext_TransferableVectorGenericType vector | none |

**The class tables.** 0x01257164 and 0x01257178 carry type descriptors in Fable.exe: `.?AV?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@` and `...@VCUIRegionInfo@CTCInventoryMap@@@@`. Slots: `Size`, `Resize`, `TransferOut`, `TransferIn`. Their base `CPersistContext_TransferableVectorGenericType` (0x0122DEE8) has the same four slots, all pure in Fable.exe; at HEAD it had one.

**`vector<CTCInventoryMap::CUIMiniMapMarker>::resize`.** Two forms, 0x00619220 with one argument and 0x00619050 with two. The element follows from slot 1 of 0x01257164 (0x006193B0), which calls 0x00619050 with a default marker, and from 0x006194A0, which fills the vector `MiniMapMarkers`. In both PDBs the two-argument form takes the value by value; Fable.exe passes its address, as STLport 4.6 declares it (`const T&`), and the landed twin 0x006190C0 for `CUIRegionInfo` has the same form.

**Binary readers and writers.** 0x006194A0, 0x00614620, 0x00614700 and 0x00614AF0 stand on the shared headers of the streams, the traits and `CTCInventoryMap`; the local reader and writer classes are gone. Every name is the full name of the PDBs, with `class` types and references.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** 0x006193B0, 0x00619220 and 0x00619050 have new head comments: the old ones gave the element as a record without a name and took the catalog label for its twin. In the other rows the line on the local model is replaced by one on the shared headers. In 0x00614AF0 the callee `ReadString` has its real parameter type.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00619710, 0x006197D0.
- Slot names against the homes: all 16 slots of the 3 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 9 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

Nothing of this kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 9.
- Behaviour tests (`logs/kit_tests.log`): 9 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 9 rows pass, 0 stop.
- Call targets (step 4c): C_PERSTAB_2: 70 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PERSTAB_2: 9 rows read, 17 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 9 row objects, 0 clashes; 9 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PERSTAB_2 renamed homes 9 call sites 9 groups to look at 0
- Local classes (`local_models.py`): 9 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 63 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 3 homes, 0x00619050, 0x00619220, 0x006193B0, go from strong to pick-any: 3 members of class templates (0x00619050, 0x00619220, 0x006193B0).
- Full gate, all steps, on this stage: GATES_PASS on 6be889de71 (`logs/land_check.log`).

## Landing

- Queue subject: land: the two vector tables of the inventory map have the names of the PDBs, 9 rows
- Body: CPersistContext::TransferVector for the mini-map markers and the region infos of CTCInventoryMap writes a small class with a table of four functions. Both tables, the resize functions behind them and the binary readers and writers now have the class names of the PDBs.
