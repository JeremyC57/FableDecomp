# DESTROY_PAIR_1: range destroy of three pair vectors
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00440bd0 (speed): `std::__destroy_aux<std::pair<C3DVector, CCharString>>`
- 004dbe8e (size): `std::__destroy_aux<std::pair<CCharString, CTCBase::CRegisteredTCInfo>>`
- 004e1c5c (size): `std::__destroy_aux<std::pair<NHitLocations::CHitLocation, long>>`
Sources: (1) erase 00656837, erase 004e1b5d and _M_insert_overflow 00818ca0 of the vectors, landed under full names, call the homes by these spellings
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (3 rows; 00656837 and 00818ca0 are optional; details in rows.tsv, spellings old -> new per row there)
- 00440bd0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 004dbe8e: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 004e1c5c: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00656837: DECLARATION ONLY: drop the bodies of __destroy_aux in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: the home is speed mode, this caller size mode. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 00818ca0: DECLARATION ONLY: drop the bodies of __destroy_aux in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: the home is size mode, this caller speed mode. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
## Settled: do not decide again
- 004e7e7f (CTCHitLocations) already calls 004e6dd2 as ~vector<pair<CHitLocation, long> >.
- 004e1b5d is size mode like the home 004dbe8e: compare only.
- The PDB container name is used; the old element names (AnimPair, pair_ulong_anim) are stand-ins.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

## Check against the present HEAD (SR26)
- Taken out, they are built elsewhere: 006568cf 004e1bfb 00656d5e 004e3526 (VECCLEAR_1) and 004e6dd2 (VECCLEAR_2). They bind the homes under private names until then: the alias table resolves them, so the order does not matter.
- 00656837 and 00818ca0 are optional now: they emit their own copies, which no longer block the link.
- 004e1b5d changed since (a pragma line went, b336fc28c0): compare only, no effect here. No row is held.

STATUS: READY TO TRY (the three homes; the two optional rows only if they come out in one try)
CHECKED AT 5af3fec296
