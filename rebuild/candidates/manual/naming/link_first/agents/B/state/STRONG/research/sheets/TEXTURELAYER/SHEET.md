# TEXTURELAYER: std::pair<long, CTCHeroMorph::CTextureLayer>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00720270 (speed): `std::__uninitialized_copy<std::pair<long, CTCHeroMorph::CTextureLayer>>`
- 00720310 (speed): `std::__uninitialized_fill_n<std::pair<long, CTCHeroMorph::CTextureLayer>>`
Sources: (1) _M_insert_overflow 00721060 of the vector of that pair, landed under its full name; CTextureLayer is a member class of CTCHeroMorph (PDB)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (3 rows; details in rows.tsv, spellings old -> new per row there)
- 00720270: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00720310: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00721060: DECLARATION ONLY: drop the bodies of __uninitialized_copy and __uninitialized_fill_n in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: its copies differ from the homes (60 v 151 and 56 v 144 bytes, measured), because its element model has the CCompositeBlendDesc copy constructor 005ba48a out of line, while the homes have the copy inlined. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
## Copies measured at HEAD
- 00720270: copy in 00721060 DIFFERENT (60 v 151 bytes)
- 00720310: copy in 00721060 DIFFERENT (56 v 144 bytes)
## Held, or also named in another sheet
- 00721060; HELD: claim B 2026-12-22: strong-copy kits, builder B6, wave 2 (homes and callers; pla; also in sheets CTCHEROMORPH:binder CTCHEROMORPH:home
## Order / land together
- 00721060 is a home of LANE_B6 and stands in sheet CTCHEROMORPH without an edit: this sheet edits it, so tell the agent that holds LANE_B6 / CTCHEROMORPH.
## Settled: do not decide again
- 00721060 has the right names but unequal copies: the declaration is needed in the same kit. sr/SR7/try/00721060.cpp has exact helper copies, but on the stand-in FableTextureLayerRecord, which ruling 3 does not allow; use it only as a hint for the homes.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
