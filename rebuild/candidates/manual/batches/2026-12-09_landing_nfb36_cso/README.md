# Landing nfb36_cso (2026-12-09, account A, agent NFB36): the CSalOutput destructor pair

Five rows, bytes unchanged. 0x00C56E60 goes from the stand-in `??1T@@QAE@XZ` to `??1CSalOutput@@UAE@XZ` in the pick-any reference form
(the 0x00C3C830 precedent). 0x00C572D0 goes from the free stand-in `?CLandscapeBackgroundPatch_vector_deleting_destructor@@...` to
`??_GCSalOutput@@UAEPAXI@Z`, as a thin row on the 0x00C572F0 constructor unit. 0x00C572F0 and 0x00C5ED90 take the opt-in macro only (self and
leaf bytes unchanged); 0x00C573C0 is unchanged and regraded because it includes 0x00C572F0.
- Header: engine/CSalOutputKS.h (account B's header; B stopped 2026-12-09, so it is no longer reserved) gets one add-only, default-off
  guard, `FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY`, around `inline CSalOutput::~CSalOutput(){}` (the KSPIN_DTOR_DECL_ONLY pattern):
  with it the TUs that emit ??_GCSalOutput emit retail's 30-byte call form. ppid over a full copy of the old include tree (PPID.txt).
- Names: 00c56e60 one-source:gamecoda-sdk (SalOutputDs.obj, 7 bytes, byte-identical); 00c572d0 slot-position (the SDK copy is 31 bytes).
  Two new descriptive_names lines, none removed. Catalog Module: 00c56e60 _global -> CSalOutput, 00c572d0 CVtable_012b8dd0 -> CSalOutput
  (via relabel; no flag change).
- Table: 1 add (`??1CSalOutput@@UAE@XZ` at 00c56e60, witness 00c572d0).
- T3: both nf404 lines rewritten (T3_REWRITE.tsv): 0x00C56E60 and the `??1T = ??1CSalOutput` pair leave them; 0x00C5D570 / 0x00C5D5B0 stay.
- Tracker: 00c56e60 and 00c572d0 standin -> agree_descriptive.
