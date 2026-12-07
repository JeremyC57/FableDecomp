# BEH55 run uWR: CDiskFileWin32::Write 0x0099AA90 on engine/CDiskFileWin32.h (1 row; lands after uGP)

- Port + respell: the self was the made-up row-local `?Write@CDiskFileWriter@@QAEXPBXJPAVCASuspendableProcess@@@Z` on the generated (non-retail)
  layout with row-local exception classes. Now the member at the PDB spelling `?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z` (Ego_r +
  FableWin; already bound here, witness 0x00A382E0; slot 4 of ??_7CDiskFileWin32@@6B@), exceptions on engine/CBBBFileException.h, the form of the
  landed sibling Read 0x0099A960 (both call 0x0099EBF0 / 0x0099EC30 / 0x0099E4C0 / 0x0099EAE0 / _CxxThrowException 0x00BFEB84). The hard-disk
  error callback 0x013BCA00 keeps its landed spelling `?DebugMessage@@3P6IXPBD@ZA` through engine/CAFile.h (FABLE_RETAIL_CAFILE_ERRORCALLBACK +
  _SETCALLBACKS, existing opt-ins); Ego_d's `?m_harddiskErrorCallback@CAFile@@0P6IXPBD@ZA` is the queued one-PDB lead (CAFile.h comment).
- HEADERS/ is uGP's overlay (CDiskFileWin32.h), unchanged: land uGP first. The row needs nothing from it beyond the retail class.

## Gates
- Grade strict headers + strict leaf: RELOCATION_MATCH + PASS (first compile). pk_all: EQ 1, NEQ 0.
- vtgate2 (VTG_EXTRA): GATE2 OK on the row; on the 16 landed objects referencing the Write slot spelling, HEAD and new read the same (slot 4 OK in
  both; `evidence/vtgate2_write_referencers_head_vs_new.txt`).
- Retail callers of 0x0099AA90: 13 E8 sites (0x0049FEDE 0x004FBF1C 0x0055D00E 0x0055D02B 0x00561D42 0x00562572 0x006F93EF 0x009B0A75 0x009E935B
  0x009F4860 0x009F487D 0x00A3836D 0x00B2CA0D) + vftable slot 4 (0x0122D07C). The callers bind `?Write@CDiskFileWin32@@UAE...` (16 objects) or
  the made-up non-virtual `?Write@CDiskFileWin32@@QAE...` (0x00B2C8E0's local model, its own line, untouched); none names the CDiskFileWriter self
  and no object defines the PDB spelling (census, `evidence/census_scan.tsv`).
- Witness (witsim, EXTRA 0099ac90): 4 of 4 lines reproduced incl. the rewitnessed one; 0 of 2 rows miss a pair.
- Tracker: no move (the PDB line was already bound; the self respell is a naming fix).

## Table
- HAND_TABLE_CHANGES.tsv (apply after the land, the uER precedent): rewitness `??0CStringFileArgument@@QAE@ABU0@@Z` -> 0099ec30 from 0099aa90 to
  0099ac90. The made-up row-local copy-ctor spelling is no longer referenced by 0x0099AA90 (it calls the bound `??0CCharString@@QAE@ABV0@@Z`), but
  the landed MovePosition 0x0099AC90 still references it (`evidence/census_write_definers_scan.tsv`), so it is not deleted. witsim with 0099ac90 as
  an extra row reproduces it (4 of 4 lines).
- Write definers: the only other row sources defining `CDiskFileWin32::Write(` are 0x0099AC90 and 0x009F4AD0; compiled at HEAD, neither defines
  `?Write@CDiskFileWin32@@UAE...` (no R52-1 collision with the respelt owner). The census of the 155 rows outside uGP's 96 finds no definer either.
- T3_PULL.tsv: nf283's 0x0099AA90 line (this port). nf283's 0x0099A960 line stays (its 0x00B2C8E0 binder is still a local model).
- land_check pre: stock stops at "no BEH55 claim line" (rerun after the table change); the evidence copy with the T3 line pulled passes pre.
- The HEAD test is kept: it is self-contained (its own copy of the class and a `CDiskFileWriter`), so it does not link the row; a linking test in
  the 0x0099A960 form is a follow-up.
