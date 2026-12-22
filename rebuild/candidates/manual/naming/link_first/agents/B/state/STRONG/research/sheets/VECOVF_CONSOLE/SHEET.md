# VECOVF_CONSOLE: vector<EGenericVarType> growth (home 009EF900, right at HEAD)
Nothing was compiled. 7 rows edited: 009EBB30 009EBB80 009EBC00 009EBCB0 009EBD90 009ED190 00B31700.
## Names
- 009EBD90 = `CConsoleCommandParameters::AddParameterType(const EGenericVarType&)`. Ego_r.pdb 00B3E830 and FableWin.pdb 030A88E0, in both directly after the four constructors, as in retail (read). HEAD has the stand-in PushBack_dword_009ebd90.
- 00B31700 (CEngineCamera ctor) binds it as CLongArray::push_back. Its "long array of eight 3s" is a CConsoleCommandParameters with eight GENERIC_VAR_FLOAT (3 in engine/CGenericVar.h) (value read; type inferred from the callee).
- The home's tag is __false_type: an enum is not POD for STLport. The four constructors say __true_type.
## Steps
1. The four constructors: change the tag, or port to the shared vector. Compare the overflow copy each emits with 009EF900.
2. 009EBD90, then 00B31700 in the same kit (it loses its only spelling of the callee).
3. 009ED190 has the right name but a copy that differs; port it, or give the local overflow the STLport body.
## Recipe
As in sheet VECOVF_POD, steps 1 to 4 (remove the local vector, growth stub and tag; shared header; `_OVERFLOW_OUTOFLINE`, or `_OVERFLOW_DECL_ONLY` if the bytes hold, which needs no compare). The per-row form is in rows.tsv.
Only one class body for CConsoleCommandParameters per TU: engine/CConsoleCommandBase.h line 16 has one behind FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29. The local classes may stay.

STATUS: READY TO TRY (compile the 7 rows; copies against 009EF900)
