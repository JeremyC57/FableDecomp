# SCRIPTTHING_VEC: std::vector<CScriptThing> growth
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 008ac140 (speed): `std::__uninitialized_copy<CScriptThing>`
- 008ac180 (speed): `std::__uninitialized_fill_n<CScriptThing>`
Sources: (1) reserve 008acd30 and _M_insert_overflow 008ad5f0 of vector<CScriptThing>, landed under full names; engine/CScriptThing.h
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (4 rows; details in rows.tsv, spellings old -> new per row there)
- 008ac140: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 008ac180: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 008acd30: (1) reserve copies from T*: `(const_pointer)` casts at the __uninitialized_copy call go, so the callee is __uninitialized_copy<CScriptThing*, CScriptThing*>; (2) DECLARATION ONLY: drop the bodies of __uninitialized_copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: its copy calls the element constructor (46 v 58 bytes, measured), the home has it inlined. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 008ad5f0: the same two changes for its two __uninitialized_copy calls; __uninitialized_fill_n is spelled right, make it a declaration too if its copy is not equal to the new 008ac180
## Copies measured at HEAD
- 008ac140: copy in 008acd30 DIFFERENT (46 v 58 bytes)
## Held, or also named in another sheet
- 008ac180; HELD: A_INFLIGHT
## Order / land together
- The two callers and the home must change together: today they agree on nothing.
## Settled: do not decide again
- STLport 4.6 reserve and _M_insert_overflow pass _M_start / _M_finish as T*; only copy constructor and operator= pass const T*. The const spelling in both callers is a slip.
- CScriptThing copy: the home has the implicit copy inlined (FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY); 008ac120 is a landed row built with the same opt-ins.
- _M_clear 008aca50 has the self ??1CRetailVector_poly0xc@@: not in my list, both callers spell it right already.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY for 008ac140, 008acd30, 008ad5f0; 008ac180 (sibling) WAITS for account A, its callers already use the new name
