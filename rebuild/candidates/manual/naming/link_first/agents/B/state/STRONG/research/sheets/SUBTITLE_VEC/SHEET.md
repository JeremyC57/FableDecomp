# SUBTITLE_VEC: std::vector<CSubtitleRenderer::CEmbeddedGraphic> and <CEmbeddedHighlight> erase helpers
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 004936ba (size): `std::__copy<CSubtitleRenderer::CEmbeddedGraphic>`
- 00440ba0 (speed): `std::__destroy_aux<CSubtitleRenderer::CEmbeddedHighlight>`
- 004939aa (size): `std::__copy_ptrs<CSubtitleRenderer::CEmbeddedGraphic>`
Sources: (1) erase 00493e2c and erase 004940ac of these vectors, landed under full names, call 004936ba and 00440ba0 by exactly these spellings; both classes in engine/CSubtitleRenderer.h
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (4 rows; details in rows.tsv, spellings old -> new per row there)
- 004936ba: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00440ba0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 004939aa: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 004940e3: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
## Held, or also named in another sheet
- 004940e3; HELD: A_INFLIGHT
## Order / land together
- 004940e3 stands in A_INFLIGHT. The homes can land before it.
## Settled: do not decide again
- 004936ba is size mode with an implicit element assignment of four dwords; T* source, because erase passes T*.
- 004939aa: forwarder (`ret 8`): passes first, last and result on and adds a random_access tag and a null distance (read): it is __copy_ptrs. No landed row calls it; its draft needs FABLE_RETAIL_STLP_COPY_NOINLINE too and `optimize("y", off)`. If it does not match, only respell its callee to the home name.
- 00440ba0 is speed mode while erase 004940ac is size mode: 004940ac must only declare __destroy_aux (compare.tsv says whether it emits one).
- 004940e3 is _M_clear of vector<CEmbeddedHighlight>: 004941f2 calls it under that name.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY for 004936ba, 00440ba0, 004939aa; 004940e3 WAITS for account A
