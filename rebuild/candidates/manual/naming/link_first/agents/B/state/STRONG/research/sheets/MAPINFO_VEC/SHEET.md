# MAPINFO_VEC: std::__destroy_aux<CMapInfo*>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00515250 (speed): `std::__destroy_aux<CMapInfo>`
Sources: (1) four landed vector<CMapInfo> rows (00519800, 00519a50, 00519cd0, 0051b770) call it by this name; engine/CMapInfo.h
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (6 rows; details in rows.tsv, spellings old -> new per row there)
- 00515250: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00506940: respell DestroyMapInfoRange(CMapInfo*, CMapInfo*, const SAllocTag&) to std::__destroy_aux<CMapInfo*> with std::__false_type, declared only
- 005022f0: respell DestroyRange to std::__destroy_aux<CMapInfo*> with std::__false_type, declared only (a second edit beside the resize respell of HDR_VECRESIZE)
- 0051a350: move __false_type into namespace std: the callee is then `ABU__false_type@0@` as in the other rows
- 0051b560: respell DestroyRange to std::__destroy_aux<CMapInfo*>; declare reserve and _M_range_insert as members of std::vector<CMapInfo> under the names of the landed rows 00519800 and 00519cd0 (CArray<T> derives from the vector)
- 00519800: respell std::vector<CMapInfo> with its allocator argument
## Held, or also named in another sheet
- 005022f0; also in sheets HDR_VECRESIZE:binder
## Order / land together
- 005022f0 also stands in HDR_VECRESIZE: whoever builds second keeps the other change; best in one kit.
## Settled: do not decide again
- 005150e0 (__copy) is bound under two spellings, T* source (0051a350, 0051b770) and const T* source (005190b0, 00519cd0): one address with two proven names, folded in retail. Held by A; not changed here.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
