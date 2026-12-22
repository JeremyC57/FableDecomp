# DANGERSTATUS: std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00748a40 (speed): `std::__uninitialized_copy<std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus>>`; name right at HEAD
- 00748aa0 (speed): `std::__uninitialized_fill_n<std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus>>`; name right at HEAD
- 00748af0 (speed): `std::__copy<std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus>>`
Sources: (1) _M_insert_overflow 00749420 and erase 00749280 of the vector of that pair, landed under full names; push_back 00749620 is ported with the real headers already
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (1 rows; details in rows.tsv, spellings old -> new per row there)
- 00748af0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00749420: no edit here: ported in sheet HDR_OVERFLOW_1 (shared header body); its callee names then are the two homes above
## Held, or also named in another sheet
- 00749420; also in sheets HDR_OVERFLOW_1:home
## Order / land together
- 00749420 stands in HDR_OVERFLOW_1. Land that sheet first or together: until then 00748a40 and 00748aa0 are reached under single-parameter names through reloc_bindings.
## Settled: do not decide again
- Only 00748af0 (`__copy` for erase, non-const range) needs a new self: 00749280 spells it right already.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
