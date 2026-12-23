# C_SETNONCACHED_1: 0x009D5230 is CBankFileAsync::SetNonCached

Account C kit (builder CB2). 13 rows, 6 shared headers, 8 names. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at fb66d91585. It builds on C_COMP_1 (virtual functions of CEngineSurfaceCompositionManager), which has landed.

## 1. What changes, and why

**The name.** 0x009D5230 is an empty function (`ret 4`, 3 bytes) that every caller calls on a CBankFileAsync with one bool. Its name is ?SetNonCached@CBankFileAsync@@QAEX_N@Z:

- Ego_r.pdb has it at 0x00B292A0 and FableWin.pdb at 0x02FF6990, both from lib_bank_file_async.obj. Ego_d.pdb has the same name in the same object (`egod_carved_functions.tsv`).
- In retail it stands between CBankFileAsync::OpenFileReadWrite (0x009D5200) and CBankFileAsync::SetEnableFailureHandling (0x009D5240), in the code of that object.
- It is called right after the constructor of CBankFileAsync (0x009D5F80) on the same object in 0x00A27030, 0x00A42B80, 0x00B3ECC0 and 0x00B423F0, and on a CGraphicDataBank, whose first base is CBankFileAsync, in 0x009FD4E0 and 0x00B2CB40. These six rows are all its callers.

**The old stand-ins.** The row itself was the method M of a made-up class C009d5230. The callers used three other names: SetIsStaticMap, a made-up method of CBankFile (0x00A27030, 0x00A42B80, 0x00B2CB40, 0x00B3ECC0) or of CBankFileAsync (0x00B423F0), and NotifyInitialised, a made-up method of CGraphicDataBank (0x009FD4E0). None of them is in a PDB. Home and all callers change together.

The catalog and the function manifest called the address Nop_ret4_009d5230 of the module _global. CATALOG_EDITS.tsv, LABELS.tsv and MANIFEST_RELABEL.tsv correct that.

**The class tables of the same rows.** Four of the callers are constructors that store a class table with one made-up entry. They now have retail's virtual functions:

| Row | Class | Table | Slots |
|---|---|---|---|
| 0x00A27030 | CMeshDataBank | 0x0129CE94 | 22 |
| 0x00A42B80 | CLipSyncDataBank | 0x0129D3D4 | 20 |
| 0x00B3ECC0, 0x00B423F0 | CStaticMapBankFile | 0x012A1EE4 | 20 |
| 0x00B423F0 | CEngineWorldMap | 0x012A1F50 | 13 |

0x00B2CB40 names retail's functions in slots 2, 3 and 11 of CEngineSurfaceCompositionManager's component table (0x012A1200) and in slot 1 of CVertexShader (0x0129B3D0), 0x009FD4E0 has the destructor in the table of CSurface (0x0122F84C). All rows take CBankFileAsync from the shared header now, and 0x00B423F0 takes CStaticMapBankFile, CArray and C2DBoxI from theirs. 0x00A27030 and 0x00B423F0 complete the classes that they already describe (CMeshDataBank; CEngineWorldMap and its base CEngineComponent); no class model is new.

CEngineComponent in 0x00B423F0 had one made-up virtual function and has its 13 now, because CEngineWorldMap's table takes the slots that it does not override from this base. The class stays in the row in this kit, as it was at HEAD. The shared engine/CEngineComponent.h (switch FABLE_RETAIL_CENGINECOMPONENT) describes the same 13 functions; with it the constructor has the same code, so the row can move to the header in a later kit.

**Names.**

| Row | Name now | PDBs | Was |
|---|---|---|---|
| 0x009D5230 | CBankFileAsync::SetNonCached | Ego_r, FableWin, Ego_d | C009d5230::M |
| 0x00A42790 | CLipSyncDataBank::GetDataFormatVersion, slot 8 | Ego_r, FableWin | a free function |
| 0x00A42940 | CLipSyncDataBank::PrepareDataForInclusion, slot 16 | Ego_r, FableWin | a free function |
| 0x00A24410 | CMeshDataBank::PrepareDataForInclusion, slot 16 | Ego_r, FableWin | a method of a made-up class CMeshDataBank_Methods |
| 0x00B423F0 | CEngineWorldMap constructor, parameter CEngineInit | Ego_r, FableWin | parameter CEngineWorldMapSettings (made up) |
| 0x00B2B820 | CEngineSurfaceCompositionManager::FrameEnd, slot 2 of 0x012A1200 | Ego_r, FableWin | a member of a made-up class |
| 0x00B43320 | CStaticMapBankFile, scalar deleting destructor | one: Ego_d (FableWin has the vector form) | ScalarDeletingDestructor |
| 0x00B44440 | CEngineWorldMap, scalar deleting destructor | Ego_r, FableWin | ScalarDeletingDestructor |

0x00A42B80 and 0x00B3ECC0 keep their names; the name of 0x00B3ECC0, ??0CStaticMapBankFile@@QAE@XZ, is in one PDB (FableWin).

**Rows that only include another row.** 0x00B3ECC0, 0x00B43320 and 0x00B44440 include 0x00B423F0, the constructor of CEngineWorldMap. Ego_d and FableWin have the constructor of CStaticMapBankFile (0x00B3ECC0) in the same object, engine_world_map.obj, and retail has it expanded in 0x00B423F0. That row had it as an inline function, so its object held a second copy, which the row 0x00B3ECC0 does not allow; the link would stop. It is an ordinary function of the unit now. The compiler still expands it, and no selection changes.

The two deleting destructors: each address stands in slot 0 of its class's table and nowhere else in Fable.exe. The calls were compared with Fable.exe: 0x00B43320 calls ~CBankFileAsync 0x009D6490 (CStaticMapBankFile has no destructor of its own, both PDBs mark it compiler-made), 0x00B44440 calls ~CEngineWorldMap 0x00B42E70; both call operator delete 0x00BFE9BC.

**COMDAT selection.** 0x00B43320 and 0x00B44440 turn pick-any, as every deleting destructor that the compiler makes itself.

**0x00B2B820** is in this kit because the table that 0x00B2CB40 stores has it in slot 2. It is a member of the shared class now, and ten small classes of its own are gone.

**0x00A24410** is in this kit because the table that 0x00A27030 stores has it in slot 16.

**Shared headers.** Six additions, off by default: CMeshDataBank's virtual functions in engine/CMeshDataBank.h; FrameEnd in engine/CTextureManager.h (0x00A698B0, Ego_r and FableWin); Sizeof in engine/CGraphicFrame.h (CGraphicFrame::Sizeof is in one PDB, FableWin, and retail has it inline in 0x00B2B820; it calls CGraphicFrameData::Sizeof 0x009FCBF0, which is in Ego_r and FableWin); SetNonCached in engine/CBankFileAsync.h, the constructor in engine/CStaticMapBankFile.h, and in engine/CGraphicDataBank.h the real first base CBankFileAsync for the form that the surface composition rows use.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 13.
- Every table was compared slot by slot with Fable.exe (`vtgate2.py`): 10 wrong slots in these rows' objects before, none with a wrong function now. Every slot names retail's function. One name has no home yet: slot 16 of CStaticMapBankFile's table (0x012A1EE4) is CBankFile::PrepareDataForInclusion, whose row 0x009CC9F0 still has a stand-in name. It gets the PDB name in C_BANK_1, which waits for 0x00415C10 in account B's kit B_CALLERNAMES_5. VT_ACCEPT.tsv has the line for the four rows with this table, 0x00B3ECC0, 0x00B423F0, 0x00B43320 and 0x00B44440. The recorded results are in logs/vt_<address>.expected. Before the kit, that table had one made-up entry.
- engine/CMeshDataBank.h: 570 rows include it, directly or through another header (`logs/MESHDATABANK_INCLUDERS.txt`). The text that the compiler sees is the same as before in all of them. 0x00A24410 is the only row that switches the addition on.
- Every new or changed copy of a function that has a landed row was compared with Fable.exe; none differs.

**Copies that differ from retail before and after.** None in the rows of the kit.

**Outside copies.** One landed object outside the kit holds a function that the kit names; the copy is identical to its home (gate step 6b, `OUTSIDE_COPIES.txt` is empty).

## 3. Checks

- Build: 13 rows proven, 0 lines left. Behaviour tests: 13 PASS (`logs/kit_tests.log`). The tests of 0x00B2CB40, 0x00B3ECC0 and 0x00B423F0 use the new name in their own small models.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`), call targets and row data against Fable.exe: passed.
- Full gate: `logs/land_check.log`.

**Other rows and headers.** No row uses FABLE_RETAIL_CBANKFILE_SETISSTATICMAP of engine/CBankFile.h any more; the header is account B's, who can delete the opt-in and the comment that no PDB name exists.

**Changed `// Leaf:` comments.** 0x009D5230, 0x00B423F0 and 0x00A42B80 now hold the full name; 0x00A42790, 0x00A42940, 0x00A24410, 0x00B2B820, 0x00B3ECC0, 0x00B43320 and 0x00B44440 get the line.

## Landing

- Queue subject: land: 0x009D5230 is CBankFileAsync::SetNonCached
- Body: The empty function 0x009D5230 and its six callers used four made-up names. The PDBs call it CBankFileAsync::SetNonCached. The constructors among the callers now also store retail's class tables, and six more functions of these classes get their PDB names. CEngineSurfaceCompositionManager::FrameEnd gets its name too, because a class table of these rows holds it. The additions to six shared headers are off by default.
