# B_RESIZE_2: eight vector resize members take their real names, and their callers stop holding other copies of them

Account B link-first kit (B7), from sheet HDR_VECRESIZE. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_RESIZE_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at aa04e88a36. Gated at 138d4f382e.

**Problem.** These functions stand on names of made-up local classes (`CArrayElem`, `CArrayPair`, `CArray<SElement48>`, `CMapInfoVector`). Their callers bind the real names, or other made-up ones. Several callers also hold an unused copy of the function that differs from the retail body.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00476123 | `CArrayElem::resize` | `vector<CQuickAccessItemButtonGuiDef>::resize(n, x)` | caller 0x00476024 |
| 0x00476212 | `vector<CQuickAccessItemButtonGuiDef>::_M_fill_insert` without allocator argument | the same with it | callee 0x004763AF is landed with it |
| 0x00477DEA | `CArrayPair::push_back` | `vector<CEngineLocalDetailObjectDef>::resize(n, x)` | caller 0x00477CD2 |
| 0x00478BE4 | `CArrayElem::resize` | `vector<CAbilityTrackLevelDef>::resize(n, x)` | caller 0x00478AE5 |
| 0x004ED07D | `CArrayElem::resize` | `vector<CShopItemDef>::resize(n, x)` | caller 0x004ED04D |
| 0x004EDA6C | `CArray<SElement48>::resize` | `vector<CPrizeScoreDef>::resize(n, x)` | caller 0x004EDA32 |
| 0x004F9D32 | `CArrayElem::resize` | `vector<CCardPositionsDef>::resize(n, x)` | caller 0x004F9C07 |
| 0x00A97A50 | `vector<C3DTriangle2>::resize` without allocator argument | the same with it | caller 0x00A90900 |
| 0x0051BE20 | `CMapInfoVector::resize` | `vector<CMapInfo>::resize(n)` | Ego_r.pdb and FableWin.pdb; caller 0x00507650 |
| 0x004FDE50 | `CMapInfo::CMapInfo`, local class | the same from the shared class | Ego_r.pdb and FableWin.pdb |

Both PDBs list the one-argument resize of all eight element types, so the vectors are real; the overload with a value has no PDB entry.

**Callers edited, names kept.**
- 0x00476024 0x00477CD2 0x00478AE5 0x004ECF6E 0x004ED04D 0x004ED953 0x004EDA32 0x004F9C07: one existing opt-in, `FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY`, so they call the home and hold no copy of it (theirs had other bytes, being made in a speed unit).
- 0x00507C30: `FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL`, same reason. 0x00507650: the constructor's body is visible, so its copy of `resize(n)` is the retail one (147 bytes, 100 at HEAD). It calls `resize(n, x)` at its home 0x0051B770.
- 0x005022F0 0x00502460 0x00506F30: the map array is the shared `std::vector<CMapInfo>`; each had its own vector model with its own name for 0x0051BE20. 0x005022F0 also calls the range destroy 0x00515250 through the shared header, under the name that 0x00519800 binds already.
- 0x00ABD280: ported whole from file-local models to the shared headers. The bodies of resize 0x00A97A50, `_M_fill_insert` 0x00A96F00 and `_M_insert_overflow` 0x00A71550 have to be visible, or the frame grows by four bytes; its copies of all three are IDENTICAL to their homes. The row takes the compiler flag /GS (CATALOG_EDITS.tsv). Evidence from retail:
  - 0x00ABBE90 `C3DMeshFileTrianglesChunk::GetChunkInfo`, a member of the same class, reads the security cookie (0x00ABBE96) and is landed with /GS. In FableWin.pdb the two members stand next to each other (0x033DC4C0, 0x033DC5F0), so they come from one source file.
  - So do its neighbours of the same chunk family: 0x00ABA390 `C3DMeshFileSubMeshChunk`, 0x00ABADD0 `C3DMeshFileBoneChunk`, 0x00ABAE50 `C3DMeshFileGroupChunk`, 0x00ABBD70 `C3DMeshFileVerticesChunk`, each `GetChunkInfo`, all landed with /GS. 0x00ABD280 stands behind them.
  - The home 0x00A96F00 of the copy that needs the flag has the cookie too (0x00A96F03) and is landed with /GS.
  - 0x00ABD280 itself has no local buffer, so it shows no cookie; its own code is the same with and without the flag. No funclet or include row uses its file.

**Form.** The resize members are explicit instantiations of the shared header's body, with existing opt-ins that keep the callees out of line.

0x00476212 keeps its local vector of HEAD; the template only gets the allocator argument, as the landed sister rows 0x00477E8E 0x00478C79 0x004ED161 have it, and `_M_insert_overflow` is protected as in its home.

**Headers.** engine/C3DTriangle2.h, one add-only opt-in, off by default: `FABLE_RETAIL_C3DTRIANGLE2_DEFAULT_CTOR`, the empty default constructor (FableWin.pdb 0x02E67070, one PDB). engine/CMapInfo.h, two add-only opt-ins, off by default, no layout change: `FABLE_RETAIL_CMAPINFO_CLEAR_CTOR` (the constructor's body and the declaration of `Clear`) and `FABLE_RETAIL_CMAPINFO_VECTOR_RESIZE_VALUE_DECL` (`vector<CMapInfo>::resize(n, x)` 0x0051B770 declared only: 0x00507650 calls the home and holds no copy of it; its other vectors need the shared bodies). The existing opt-in `FABLE_RETAIL_CMAPINFO_LOADBINARY` declares that constructor without a body, so its declaration now stands in an `#ifndef FABLE_RETAIL_CMAPINFO_CLEAR_CTOR`: 0x00507650 defines both. No landed row defines the new macros, so every other includer reads the same tokens as before (header equivalence step of the gate).

**Copies.** `logs/ALLCOPIES.txt`: the copies of the kit's homes are identical. These copies of other homes differ from the retail body; HEAD's objects of the same rows hold the same ones:
- 0x0046EF6B `??_G of CQuickAccessItemButtonGuiDef`, 31 bytes, in 0x00476024
- 0x00477943 `??_G of CEngineLocalDetailObjectDef`, 31 bytes, in 0x00477CD2
- 0x00478855 `??_G of CAbilityTrackLevelDef`, 31 bytes, in 0x00478AE5
- 0x0042D9A0 `??_G of CDefPointeeBase`, 37 bytes, in 0x004ECF6E 0x004ED04D 0x004ED953 0x004EDA32
- 0x004360F0 `??_G of CTBaseSingleton<CEngineManager>`, 30 bytes, in 0x00507650 0x00507C30
- 0x00519B80 `CRegion::operator=`, 217 bytes, in 0x00507650
- 0x0051CF10 `vector<CRegion>::_M_insert_overflow`, 283 bytes, in 0x00507650 0x00507C30
- 0x0051D0A0 `vector<CRegion>::_M_fill_insert`, 295 bytes, in 0x00507650
- 0x0099A300 `~CAFile`, 5 bytes, in 0x00507650
- 0x004046B0 `~list<CStringParserCommentBoundaries>`, 5 bytes, in 0x00507C30
- 0x00405C10 `operator new(unsigned, void*)`, 8 bytes, in 0x00476212
- 0x00410F30 `vector<char>(n)`, 88 bytes, in 0x00507C30
- 0x00485FF3 `vector<long>::push_back`, 50 bytes, in 0x00507C30

The copy of 0x0051B770 has no address at HEAD, because no table line bound its real name; the kit adds that line.

Step 6b compares 21 landed copies outside the kit: 21 are IDENTICAL to their homes.

**Home changes, strong -> pick-any (rule 3).** Homes: 0x00476123, 0x00477DEA, 0x00478BE4, 0x004ED07D, 0x004F9D32, 0x004FDE50, 0x0051BE20 (7).
Every landed copy of these names outside the kit is identical to its home. 0x004EDA6C, 0x00A97A50 and 0x00476212 are pick-any at HEAD already.

**Names.** DESCRIPTIVE.tsv: the seven value overloads and 0x00476212 (one source: callers and callees).

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**Left out.**
- 0x00515250 (range destroy of the map info) and 0x0050F910 `~CMapInfo` with 0x00519CD0 0x00506940 0x0051A350. All three PDBs flag the destructor compiler-generated, but the class has no vftable, and the byte twin 0x00513F60 has no reference, so the fourth condition of EXTRA_RULES 2026-12-19 cannot be shown.
- 0x00475E92 `vector<C2DVector>::resize(n, x)`: 0x00AE7B10, a speed unit, holds a 66-byte copy; the home has 62 bytes.
- 0x00B2EC80 `vector<CGraphicFrame>(n)`: 0x00B2D330 holds a 115-byte copy; the home has 93 bytes.

**EXPECTED_MOVES (23).**
- split_unknown to agree_descriptive: 0x00476123, 0x00476212, 0x00477DEA, 0x00478BE4, 0x004ED07D, 0x004EDA6C, 0x004F9D32, 0x00A97A50.
- split_unknown to agree_std: 0x0047616E, 0x004763AF, 0x00477E36, 0x00477E8E, 0x00478C2D, 0x00478C79, 0x004ED0C6, 0x004ED161, 0x004EDAB7, 0x004EDB3E, 0x004F9D7B, 0x004F9DF8, 0x0051B770, 0x00A96F00.
- split_fixable to agree_pdb: 0x0051BE20.
Nothing gets worse.

**Tests.** Unchanged. `logs/kit_tests.log` comes from kit_tests.py with one patch: it reads the catalog as the landing writes it, HEAD plus this kit's CATALOG_EDITS.tsv, and puts it beside the staged sources. 0x00ABD280 needs it: its /GS flag stands in CATALOG_EDITS.tsv.

## Landing

- Queue subject: land: B_RESIZE_2, eight vector resize members take their real names, 24 rows
- Body: 24 rows, two add-only opt-ins in engine/CMapInfo.h and one in engine/C3DTriangle2.h, compiler flag /GS for 0x00ABD280, no order with other kits.
