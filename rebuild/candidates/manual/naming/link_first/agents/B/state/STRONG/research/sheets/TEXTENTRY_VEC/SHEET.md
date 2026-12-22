# TEXTENTRY_VEC: std::vector<NGameText::CDataBankTextEntry> growth
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 009ca4c0 (speed): `std::__uninitialized_copy<NGameText::CDataBankTextEntry>`
- 009ca500 (speed): `std::__uninitialized_fill_n<NGameText::CDataBankTextEntry>`
Sources: (1) reserve 009cb1f0 and _M_insert_overflow 009cb4e0, landed under full names; engine/NGameText_CDataBank.h
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (3 rows; details in rows.tsv, spellings old -> new per row there)
- 009ca4c0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 009ca500: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 009cb1f0: DECLARATION ONLY: drop the bodies of __uninitialized_copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: its copy is 52 v 51 bytes (measured). R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
## Copies measured at HEAD
- 009ca4c0: copy in 009c8c00 SAME (51 v 51 bytes)
- 009ca4c0: copy in 009cb1f0 DIFFERENT (52 v 51 bytes)
## Held, or also named in another sheet
- 009ca500; HELD: A_INFLIGHT
## Settled: do not decide again
- 009c8c00 emits an equal copy (measured).
- The element base CDataBankEntry must be empty or absent for the copy: the callers model the class with PText and NarratorIndex only, 8 bytes. If the header class does not give 51 bytes, use the caller model verbatim.
- 009ca500 has a stand-in element (SCountedPointerLong); 009cb4e0 calls it under the right name.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY for 009ca4c0 and 009cb1f0; 009ca500 (sibling) WAITS for account A, its callers already use the new name
