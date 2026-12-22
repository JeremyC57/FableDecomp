# INVENTORYMAP_VEC: vector<CTCInventoryMap::CUIMiniMapMarker> and vector<CTCInventoryMap::CUIRegionInfo>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00613dd0 (speed): `std::__uninitialized_copy<CTCInventoryMap::CUIMiniMapMarker>`
- 00613e30 (speed): `std::__uninitialized_fill_n<CTCInventoryMap::CUIMiniMapMarker>`
- 00614970 (speed): `std::__copy_backward_ptrs<CTCInventoryMap::CUIRegionInfo>`; name right at HEAD
Sources: (1) _M_insert_overflow 006182f0 and _M_fill_insert 00618860 of vector<CUIMiniMapMarker>, _M_fill_insert 00618990 of vector<CUIRegionInfo>, all landed under full names; the classes are members of CTCInventoryMap in the PDB
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (4 rows; details in rows.tsv, spellings old -> new per row there)
- 00613dd0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00613e30: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00618860: DECLARATION ONLY: drop the bodies of __uninitialized_copy and __uninitialized_fill_n in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: the element copy constructor is only declared in this row (retail calls 00612980 for the local copy), so its helper copies call it, while the retail homes have it inlined. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 00618990: respell `__copy_backward_ptrs<T>` to the two-parameter template `__copy_backward_ptrs<_RandomAccessIter, _BidirectionalIter>`; body, `__fastcall` and noinline stay, so the copy keeps its code
## Settled: do not decide again
- Both marker homes change from a const or global-tag spelling to T* and std::__false_type: the two callers are growth functions, which pass T* (read).
- 006182f0 has the implicit copy constructor and the right spellings: compare only.
- 00612980 (copy constructor) has the self ??0CUIMiniMapMarker@@... without the outer class; the caller name ??0CUIMiniMapMarker@CTCInventoryMap@@QAE@ABV01@@Z is right. Respell it in its own kit (implicit copy constructor: four conditions).
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
