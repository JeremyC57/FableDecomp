# BODYPARTMESH

## Names
- 0086e3b0 / 0086e5c0 vector<CRandomAppearanceMorph::CBodyPartMesh>::_M_insert_overflow / _M_fill_insert, 0086e4b0 vector<CVectorMap<unsigned long, CTextureMorph>>::_M_fill_insert, 0086d870 std::__uninitialized_copy: STLport 4.6 + Ego_r types; the landed callers 0086e880, 0086e9f0, 0086ea80, 0086bfb0 already bind these names.

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 0086d530: name right; explicit instantiation (B4)
- 0086d870: new self (B4)
- 0086d8c0: name right; explicit instantiation (B4)
- 0086e3b0: new self (B4)
- 0086e4b0: new self (B4)
- 0086e5c0: new self (B4)
- 006755a0: two opt-ins at the top: FABLE_STLP_OUTOFLINE_UNINIT_COPY, FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
- 0086bfb0: the same two and FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD, _COPY_BACKWARD_NOINLINE, _FILL_NOINLINE
- 0086e880: the row-local std model with a stand-in _M_insert_overflow goes; explicit instantiation of push_back from the shared header
- 0086ea80: the row-local std model with stand-in erase and _M_fill_insert goes; explicit instantiation of resize(n) from the shared header

## Header edits (from SR14/recipes/headers.patch; take only these files)
- none

## Settled, do not decide again
- 006755a0 is settled: with the two opt-ins it is RELOCATION_MATCH (B4), and its copies of 0086e3b0, 0086d870, 0086d8c0, 0086e880, 0086e9f0, 0086e150 equal retail byte for byte (read from B4's object p9_b4/t11/006755a0_ool).
- 0086e880: that same object holds push_back equal to retail, calling 0086e3b0. So the shared body is right; the recipe adds only FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE to keep the call.
- 0086bfb0: with the two opt-ins the grade holds and the copies of 0086e3b0 and 0086cc50 are equal; _M_fill_insert differs (348 v 333), and so does its copy of 0086cd70 (289 bytes). Retail 0086e5c0 calls __copy_backward 0086d5e0 and fill 0086d9d0, both fastcall; the plain header calls the cdecl wrappers. The home is graded with the three extra opt-ins, so the caller needs them too; 0086cd70 calls the same kind of helpers (0086a4a0, 0086a3f0), so its copy should become equal as well (inferred).
- 0086ea80: its stand-ins are small bodies under the real names. The recipe takes the home's opt-ins and FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_NOINLINE: erase stays visible but called. A declaration only (_ERASE_RANGE_OUTOFLINE) costs 13 bytes, the row's own note says. FABLE_RETAIL_CVECTORMAP_CTOR gives the zeroing constructor. FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL of the home is left out: retail erase 0086e0b0 expands the destroy loop.
- New pick-any copies whose homes keep an old name and so cannot clash: 0086d5e0, 0086d5a0. The homes 0086d9d0, 0086d980, 0086d570, 0086a4a0 have the right name already: if one is strong, gate 6b needs the same explicit instantiation there. The copies of the first three in B4's home objects equal retail.

STATUS: READY TO TRY (compile 0086bfb0, 0086e880, 0086ea80 from recipes; 006755a0 and the six homes are graded by B4)
