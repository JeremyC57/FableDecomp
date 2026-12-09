# 0x00C52C40 CCpuInfo::GetCyrixModelName -- MATCHED (B13A run 1, 2026-12-09): RELOCATION_MATCH, strict vland PASS (21 grades cumulative)
## Lessons that applied
1. The landed AMD sibling 0x00C52BB0 fixed the same symptom (family-5 Model temp in ecx, retail eax) with a fitted, behaviour-neutral
   closing test in the arm (`// Inferred:`), by c2 priority.
2. c2prio.py (tools/decomp_pipeline/linux_lane/lane_tools/c2probe) reads c2's colouring without grading: use it to size a device.
3. One dead test is not enough here (prio 12 -> 16 vs this 18); c1 folds `!= 2 && != 4` after the == tests before c2 sees it.
## What made it match (symptom -> source form)
- Symptom: case-5 `mov ecx,[ecx+0Ch]` (ours) vs `mov eax,[ecx+0Ch]` (retail). c2prio: the case-5 Model temp prio 12, `this` 18, so
  `this` colours first and the temp reuses ecx. Form: `if (Model < 2 || Model > 4) return "<unknown>";` closing the family-5 arm
  (two extra Model references survive to c2: prio 24 > this 20 -> eax; the compares are removed later: no bytes). Marked `// Inferred:`.
- Hand-back: 00c52c40.cpp (= v/p1.cpp + comment lines), 00c52c40_test.cpp (vt PASS), payload.json + oracle.tsv (module CCpuInfo,
  method GetCyrixModelName = the spelling reloc_bindings already binds from DetectCpu 0x00C52E40), strict vland RELOCATION_MATCH PASS,
  no WARN / RELOC_. Pick-any: the object defines no COMDAT bound to another address (both checkers: empty).
- Doubts: (1) the Inferred fitted test is a tie-breaker the brief lists among forms "not yours to land" unless evidenced; its evidence is
  the bytes + the landed same-family sibling's identical device (0x00C52BB0); the coordinator should report it in the batch README per
  EXTRA_RULES 2026-11-19 ("fitted tie-breakers ... remain // Inferred: ... reported in the batch README"). (2) The manifest label
  CEngineInternalPrimitiveParticleGroup::GetRenderLayerMask (functions.tsv) is a propagated wrong label; the name is descriptive
  (descriptive_names.tsv line needed, basis: sibling style, as 0x00C52BB0's line). (3) Local CCpuInfo model: no shared header exists
  (the landed siblings use the same local model).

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
