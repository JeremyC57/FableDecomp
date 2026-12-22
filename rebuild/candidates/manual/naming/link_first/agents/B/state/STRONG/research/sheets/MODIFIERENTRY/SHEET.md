# MODIFIERENTRY: std::vector<std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> >
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00709030 (speed): `std::__uninitialized_copy<std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry, std::allocator<CTCHeroAttachableAppearanceModifiers::CModifierEntry> >>` (const source range)
Sources: (1) operator= 00709660 of that vector; the element copies through 007081a0 / 00708830 family (vector<CModifierEntry> copy constructor)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (3 rows; details in rows.tsv, spellings old -> new per row there)
- 00709030: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00709660: respell the vector instances to the allocator form (`std::vector<std::vector<CModifierEntry> >` with a second template argument allocator) and the callee to the two-parameter `__uninitialized_copy` with a const source range
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 00706ec0
## Held, or also named in another sheet
- 00709660; HELD: claim B 2026-12-22: released by A on 2026-12-22 06:21 UTC: MODIFIERENTRY, VECOVF
## Order / land together
- Account A released 00709660 to B on 2026-12-22 06:21 UTC (COORDINATION_CLAIMS): both rows in one kit.
## Settled: do not decide again
- Const source range: the only caller is operator=.
- 00709090 (__copy), 007094d0 (_Destroy), 007092b0 (_M_allocate_and_copy) and 00709510 (_M_clear) are called by the same row under right or nearly right names while their rows have stand-ins; they are not in my list. Best done in one kit with 00709660.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
