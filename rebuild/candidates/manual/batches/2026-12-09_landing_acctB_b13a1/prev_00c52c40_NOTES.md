- run15 after 10 grades: best DIFFER(75v75) 2 hunks (case-5 model in ecx, retail eax); case order, block-local, else-chain, !Model, fastcall C function (C++ and /TC) all inert.
# run 15 (B12B) summary, 15 grades (count_grades), parked (not converging)
- Best: v/a0.cpp (= differ draft) DIFFER(75v75), 2 hunks: retail loads the case-5 Model into eax (`mov eax,[ecx+0Ch] ; cmp eax,2 ...
  cmp eax,4`), ours into ecx; case 6 uses ecx in both.
- Inert (still the same 2 hunks): case-source order 6,5,4 / 5,6,4 / 4,6,5 (b1-b3); block-local model in case 5 (a1); !Model in case 6
  (a3); unsigned casts in case 5 (d2); switch on a family local (e3); fastcall C-linkage free function, as C++ and with /TC (c1 x2).
- Worse: case-5 if/else-if/else with its own return (a2, 3 hunks); function-level const model local (d1, 72v75); outer if/else-if on
  Family (e1, 78v75); flat && conditions (e2, 88v75).
- Diagnostic d3 (case-5 first test against 0): still ecx in both arms, so the 0-test is not what picks ecx; VC7.1 just reuses the dead
  `this` register. Retail's eax in arm 5 suggests ecx (this) was still live there in the original (a later use of `this` on that path
  that was optimised away after allocation), or the LTCG backend (libpk is LTCG-built, EXTRA_RULES chunk 433) allocated differently.
- Next experiments: a case-5 arm that touches another member after the tests on a path that folds away late; an LTCG grade
  (ltcg_grade.py, outside fg) to test the LTCG-allocation hypothesis.
