# WOUNDENTRY: std::vector<std::pair<EBodyLocation, CWoundMorphs::CEntry> >
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 007586e0 (speed): `std::__uninitialized_copy<std::pair<EBodyLocation, CWoundMorphs::CEntry>>`; name right at HEAD
- 00758720 (speed): `std::__uninitialized_fill_n<std::pair<EBodyLocation, CWoundMorphs::CEntry>>`; name right at HEAD
- 007587e0 (speed): `std::uninitialized_fill_n<std::pair<EBodyLocation, CWoundMorphs::CEntry>>`; name right at HEAD
- 007587a0 (speed): `std::__copy_backward_ptrs<std::pair<EBodyLocation, CWoundMorphs::CEntry>>`; name right at HEAD
- 00673760 (speed): `std::__copy_ptrs<std::pair<EBodyLocation, CWoundMorphs::CEntry>>` (const source range)
- 00758220 (speed): `std::fill<std::pair<EBodyLocation, CWoundMorphs::CEntry>>`
Sources: (1) _M_insert_overflow 00759190, _M_fill_insert 00759290 and operator= 00674520 of that vector; CWoundMorphs::CEntry is in engine/CWoundMorphs.h (PDB)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (8 rows; details in rows.tsv, spellings old -> new per row there)
- 007586e0: name right at HEAD; port the body to the shared header only if the kit wants one body (draft in src/), else no edit
- 007587a0: name right at HEAD; port the body to the shared header only if the kit wants one body (draft in src/), else no edit
- 00673760: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00758220: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00759190: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- 00759290: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 007577f0 00759570
## Other callees the ported rows call under a name their row does not carry (not homes of my list)
- 00759290 -> 00759190: caller says `?_M_insert_overflow@?$vector@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@@std@@QAEXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@2@ABU32@`, self is `?_M_insert_overflow@?$vector@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@V?$allocator@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@@2`
  Bind them by the new spelling in reloc_bindings.tsv (as the row does today); respell the row itself in its own kit. The name must be the one given here.
## Held, or also named in another sheet
- 00758220; HELD: A_INFLIGHT
- 00759290; HELD: A_INFLIGHT
## Order / land together
- SR20 has left 00759190 and 00759290 to this sheet. A holds 00759290 and 00758220 (fill): the other rows can land first; the reloc_bindings lines that only 00759290 uses then stay.
## Settled: do not decide again
- 007587a0 is __copy_backward_ptrs: it ends with `ret 8` (result and tag), not `ret 0Ch` (read), and 00759290 calls it so.
- 00673760 (__copy_ptrs, const source) has the right caller spelling in 00674520 already: only the home is respelt.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (007586e0, 007587a0, 00673760, 00759190 and its callers); 00759290 and 00758220 WAIT for account A
