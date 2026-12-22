# ABILITY

## Names
- 005f9495 / 005f9633 vector<EHeroAbility>::_M_insert_overflow / _M_fill_insert, 005f79bd / 005f8220 / 005f82fb std::__uninitialized_copy / uninitialized_fill_n / __copy_backward_ptrs over EHeroAbility*: STLport 4.6 + the landed callers 005f9bcd, 005f9df8, 005f8ec0, which already bind these names (005f82fb: no landed caller, element type from its neighbours). New home sources are B4's (p9_b4/k10/src).

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 005f79bd: new self, explicit instantiation (B4)
- 005f8220: new self, explicit instantiation (B4)
- 005f82fb: new self, explicit instantiation (B4)
- 005f9495: new self, explicit instantiation (B4)
- 005f9633: new self, explicit instantiation (B4)
- 005f1b10: only two opt-ins added at the top
- 005f519f: the same two opt-ins
- 005f6e40: the same two opt-ins, and #pragma optimize("y", on) as the last line of the file

## Header edits (from SR14/recipes/headers.patch; take only these files)
- none

## Settled, do not decide again
- WHY THE THREE COPIES DIFFER (read from B4's objects against retail bytes): retail calls __uninitialized_copy and EXPANDS the fill loop in 005f9495. At HEAD the three rows call both (184 / 184 / 179 v 180 bytes); B4's trial also kept both out of line (175 / 175 / 170). The home itself is graded with FABLE_STLP_OUTOFLINE_UNINIT_COPY + FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE; the callers need that pair, not _OUTOFLINE_UNINIT_FILL_N.
- 005f6e40 is 5 bytes shorter again because it compiles with optimize("y", off). The home and 005f9df8, 005f7f4c, 005f79bd have retail bytes without that setting. Template instances take the setting that holds at the end of the file, so the last-line pragma should repair them; landed 0053b91e ends the same way. Expected with it (inferred): 005f9495 180, 005f79bd 31 (34 in B4's trial), and the copies of 005f9df8 (64 bytes) and 005f7f4c (64 v 61), which differ at HEAD, become equal.
- Proof that one unit can hold all copies equal: landed 005eeff2, same class, flag /Gr: its copies of 005f9495, 005f79bd, 005f8220 and 005f9bcd equal retail byte for byte (read from its object). If the opt-ins fail, /Gr on the three rows is the second thing to try.
- Not made worse, left as they are: 005f519f's copy of 0059400c and 005f6e40's copies of 00433530, 0043336a, 0044bff0, 00440990 already differ at HEAD. The end pragma changes 005f6e40's copies again: compare them.
- The five homes left B_STRONG_11 and are not in B_STRONG_13 (read, rowsS13.txt).

STATUS: READY TO TRY (compile 005f1b10, 005f519f, 005f6e40 from recipes; the five homes are graded by B4)
