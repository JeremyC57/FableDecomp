# LIGHTNINGBRANCH: std::vector<CCountedPointer<CTCLightningNode::CLightningBranch> >
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 004dfc27 (size): `std::__destroy_aux<CCountedPointer<CTCLightningNode::CLightningBranch>>`
Sources: (1) _M_insert_overflow 007f47f0 of this vector, landed under its full name; member LightningBranches of CTCLightningNode
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (4 rows; details in rows.tsv, spellings old -> new per row there)
- 004dfc27: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 004e40a0: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- 007f47f0: DECLARATION ONLY: drop the bodies of __destroy_aux in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: the home is size mode, this caller speed mode. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 004e769f: replace CLightningBranchVector by std::vector<CCountedPointer<CTCLightningNode::CLightningBranch> >, destructor declared only (FABLE_RETAIL_STLP_VECTOR family) so that it calls 004e40a0 by the new name
## Held, or also named in another sheet
- 004e40a0; HELD: A_INFLIGHT
- 007f47f0; also in sheets HDR_COUNTED:definer
## Order / land together
- 004e40a0 stands in A_INFLIGHT; 007f47f0 also stands in HDR_COUNTED. The home and 007f47f0 can go first, 004e40a0 and 004e769f together later.
## Settled: do not decide again
- The element is CCountedPointer, 8 bytes; the old body named a pair with CAnimationEntry, a stand-in.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY for 004dfc27 and 007f47f0; 004e40a0 and 004e769f WAIT for account A
