# COMBATRING: std::vector<CDefendingCombatantInfo::CCombatRing>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 006f40a0 (speed): `std::__uninitialized_copy<CDefendingCombatantInfo::CCombatRing>`; name right at HEAD
- 006f44e0 (speed): `std::__destroy_aux<CDefendingCombatantInfo::CCombatRing>`
Sources: (1) _M_insert_overflow 006f4750 (vector of CCombatRing) and ~CDefendingCombatantInfo 006f48a0, whose member is that vector (PDB)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (4 rows; details in rows.tsv, spellings old -> new per row there)
- 006f44e0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006f4750: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- 006f48a0: respell the callee `DestroyRange(CCombatRing*, CCombatRing*, const SNonscalarPtrIteratorTag&)` to `std::__destroy_aux<CDefendingCombatantInfo::CCombatRing*>` with `const std::__false_type&` (declared `__fastcall`, no body); nothing else changes
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 006f4930
## Other callees the ported rows call under a name their row does not carry (not homes of my list)
- 006f4750 -> 006f40f0: caller says `??$__uninitialized_fill_n@VCCombatRing@CDefendingCombatantInfo@@@std@@YIPAVCCombatRing@CDefendingCombatantInfo@@PAV12@IABV12@ABU__false_type@0@@Z`, self is `??$__uninitialized_fill_n@PAVCCombatRing@CDefendingCombatantInfo@@IV12@@std@@YIPAVCCombatRing@CDefendingCombatantInfo@@PAV12@IABV12@ABU__false_type@0@`
- 006f4750 -> 006f20a0: caller says `??0CProngVector@CDefendingCombatantInfo@@QAE@ABV01@@Z`, self is `??0?$vector@UCProng@@@std@@QAE@ABU01@@Z`
  Bind them by the new spelling in reloc_bindings.tsv (as the row does today); respell the row itself in its own kit. The name must be the one given here.
## Held, or also named in another sheet
- 006f40a0; also in sheets PRONG:binder
- 006f4750; also in sheets PRONG:follow/binder
## Order / land together
- After or together with sheet PRONG: 006f20a0 is spelled there, and PRONG names 006f4750 and 006f40a0 as rows it does not edit.
## Settled: do not decide again
- The element copy goes through vector<CProng> copy constructor 006f20a0 (out of line): its self is ??0?$vector@UCProng@@@std@@..., without class and allocator. Sheet PRONG settles 006f20a0; use the name given there.
- 006f40f0 (__uninitialized_fill_n) and 006f40a0 are right already.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
