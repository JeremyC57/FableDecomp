# THINGPTR_COPY: std::__copy over CIntelligentPointer<CThing>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 004aa610 (speed): `std::__copy<CIntelligentPointer<CThing>>`
Sources: (1) erase 004ac0f0 of vector<CIntelligentPointer<CThing> >, landed under its full name; engine/CIntelligentPointer.h (operator= in FableWin)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (9 rows; details in rows.tsv, spellings old -> new per row there)
- 004aa610: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0061a2c0: respell the global-namespace __copy(CThingPointer*, ...) to the std:: template __copy<CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, int> with std::random_access_iterator_tag; it is a declaration already
- 0077d400: same respell as 0061a2c0
- 004a3740: its copy of __copy copies PData member by member (35 v 60 bytes, measured): first try `#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN` before engine/CIntelligentPointer.h, which gives the class the real operator= (GetPItem, SetPItem); if the leaf of the row moves, DECLARATION ONLY: drop the bodies of __copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 00622a00: its copy of __copy copies PData member by member (35 v 60 bytes, measured): first try `#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN` before engine/CIntelligentPointer.h, which gives the class the real operator= (GetPItem, SetPItem); if the leaf of the row moves, DECLARATION ONLY: drop the bodies of __copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 0077d5b0: its copy of __copy copies PData member by member (35 v 60 bytes, measured): first try `#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN` before engine/CIntelligentPointer.h, which gives the class the real operator= (GetPItem, SetPItem); if the leaf of the row moves, DECLARATION ONLY: drop the bodies of __copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 0095ab50: its copy of __copy copies PData member by member (35 v 60 bytes, measured): first try `#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN` before engine/CIntelligentPointer.h, which gives the class the real operator= (GetPItem, SetPItem); if the leaf of the row moves, DECLARATION ONLY: drop the bodies of __copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 004ac0f0: same class without the assignment opt-in, so its copy very likely differs too (inferred from the source, not measured): same edit
- 007f8860: same class without the assignment opt-in, so its copy very likely differs too (inferred from the source, not measured): same edit
## Copies measured at HEAD
- 004aa610: copy in 004a3740 DIFFERENT (35 v 60 bytes)
- 004aa610: copy in 00622a00 DIFFERENT (35 v 60 bytes)
- 004aa610: copy in 0077d5b0 DIFFERENT (35 v 60 bytes)
- 004aa610: copy in 0095ab50 DIFFERENT (35 v 60 bytes)
## Held, or also named in another sheet
- 004a3740; HELD: claim B 2026-12-22: strong-copy kits, builder B7, wave 1 (homes and callers; pla; also in sheets GETSUBDEF_CENTITYSOUNDDEF:binder GUILDSEAL:caller HDR_SEARCH:binder HDR_SEARCH:definer HDR_STRINGEQ:binder PLACEMENT_1:definer SCANINCL:definer THINGSEARCH_LISTS:follow/binder/definer UNIT_0066bc10:binder
- 00622a00; also in sheets PLACEMENT_1:definer PLACEMENT_2:definer TREE_ITER_NE:definer
- 0077d5b0; also in sheets PLACEMENT_1:definer SCANINCL:definer
## Settled: do not decide again
- The home calls 00a01b50 (GetPItem) and 00a01b90 (SetPItem) per element (read): this is operator= inlined, not a copy of the member.
- The draft of the home needs FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN: add it to the defines (the _ASSIGN_DIRECT variant is the nested alternative).
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
