# COMBATACTION_VEC: std::vector<CCombatAction> assignment
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 008b2580 (speed): `std::__uninitialized_copy<CCombatAction>` (const source range)
- 008b2140 (speed): `std::__copy<CCombatAction>` (const source range)
Sources: (1) operator= 008b3180 of vector<CCombatAction>, landed under its full name; engine/CCombatAction.h (one CCountedPointer<CCombatActionBase> member)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (3 rows; details in rows.tsv, spellings old -> new per row there)
- 008b2580: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 008b2140: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 008b3180: DECLARATION ONLY: drop the bodies of __uninitialized_copy and __copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: the element copy constructor is only declared in this row, retail homes have the counted-pointer copy inlined (read). R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
## Settled: do not decide again
- Both have a const source range, because operator= is the only caller. 008b2140 is __copy (`ret 0Ch`).
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
