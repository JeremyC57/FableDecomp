# BODYPARTMESH_VEC: std::vector<CRandomAppearanceMorph::CBodyPartMesh> and the vector of its CArray
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00674fa0 (speed): `std::__uninitialized_copy<CRandomAppearanceMorph::CBodyPartMesh>` (const source range)
- 006758b0 (speed): `std::vector::_M_allocate_and_copy<CArray<CRandomAppearanceMorph::CBodyPartMesh>>`
Sources: (1) copy constructor 00675230, operator= 006755e0 and operator= 00675980 of these vectors, landed under full names, call the homes by these spellings
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (3 rows; details in rows.tsv, spellings old -> new per row there)
- 00674fa0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006758b0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 00675980
## Order / land together
- 006755e0 and 00675980 stand in A_INFLIGHT. HDR_RANGE lists 00675980 as binder of 00675850.
## Settled: do not decide again
- Both homes have a const source range: copy constructor and operator= only.
- 006758b0 becomes the protected member template (IAE). Its caller 00675980 calls the plain member form today: respell to the member template, a job for whoever holds 00675980.
- The element copy calls 00673e10, the copy constructor of vector<pair<unsigned long, CTextureMorph> >: the drafts must reach it out of line (FABLE_RETAIL_STLP_VECTOR family); if the header class expands it, keep the element model of the present row in the class name CRandomAppearanceMorph::CBodyPartMesh.
- 00675230 and 006755e0 need no edit for 00674fa0; only the copy in 006755e0 is compared (compare.tsv).
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY for 00674fa0 (if the copy in 006755e0 differs, its declaration edit waits for account A); 006758b0 with 00675980 WAITS for account A
