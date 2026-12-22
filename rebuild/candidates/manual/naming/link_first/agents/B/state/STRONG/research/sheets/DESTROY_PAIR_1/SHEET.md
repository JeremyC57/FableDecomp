# DESTROY_PAIR_1: range destroy of three pair vectors
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00440bd0 (speed): `std::__destroy_aux<std::pair<C3DVector, CCharString>>`
- 004dbe8e (size): `std::__destroy_aux<std::pair<CCharString, CTCBase::CRegisteredTCInfo>>`
- 004e1c5c (size): `std::__destroy_aux<std::pair<NHitLocations::CHitLocation, long>>`
Sources: (1) erase 00656837, erase 004e1b5d and _M_insert_overflow 00818ca0 of the vectors, landed under full names, call the homes by these spellings
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (10 rows; details in rows.tsv, spellings old -> new per row there)
- 00440bd0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 004dbe8e: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 004e1c5c: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006568cf: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- 004e1bfb: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- 004e6dd2: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- 00656837: DECLARATION ONLY: drop the bodies of __destroy_aux in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: the home is speed mode, this caller size mode. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 00818ca0: DECLARATION ONLY: drop the bodies of __destroy_aux in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: the home is size mode, this caller speed mode. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 00656d5e: respell the callee _M_clear from public to protected (QAE to IAE)
- 004e3526: respell the callee _M_clear from public to protected (QAE to IAE)
## Held, or also named in another sheet
- 006568cf; HELD: A_INFLIGHT
- 004e1bfb; HELD: A_INFLIGHT
## Order / land together
- 006568cf and 004e1bfb stand in A_INFLIGHT: leave these two ports and the two QAE-to-IAE respells out until A is done; the homes can land.
## Settled: do not decide again
- 004e7e7f (CTCHitLocations) already calls 004e6dd2 as ~vector<pair<CHitLocation, long> >.
- 004e1b5d is size mode like the home 004dbe8e: compare only.
- The PDB container name is used; the old element names (AnimPair, pair_ulong_anim) are stand-ins.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY for the three homes, 00656837, 00818ca0 and 004e6dd2; 006568cf, 004e1bfb, 00656d5e, 004e3526 WAIT for account A
