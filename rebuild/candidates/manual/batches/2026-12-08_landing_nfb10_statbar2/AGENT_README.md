# statbar2 (NFB10) -- B's B12B note on 0x00645CE9 NPlayerGui::CStatBar::DrawStatBox: the optimize("y", off) pragma removed

Serves B's note (brief item 3): A's landed 0x00645CE9 sets `#pragma optimize("y", off)`, which B says the TU's biased frame contradicts
(same TU as B's 0x00645853, NOTES_00645853.md). No B address touched (0x00645853 read only; UNMATCHED_ROWS: 0 hits for 0x00645CE9).

**Recheck.** Retail 0x00645CE9 opens `push ebp / mov ebp,esp / sub esp,48h` and ends with `leave` (unbiased frame); B's 0x00645853 uses a
biased `lea ebp,[esp-58h]` frame under `optimize("s", on)` alone. The plain form (the row's head `#pragma optimize("s", on)` only, the
"y" pragma deleted) gives the same bytes: VC7.1 chooses the unbiased frame itself. cl /E shows no other optimize pragma in the TU (no
included block resets optimize), so the 2026-12-08 re-issue ruling does not apply. The source change is that one line plus comment lines
(the "frame-pointer size TU" wording replaced; a `// Pragma` line).

| address | self | HEAD | new |
|---|---|---|---|
| 0x00645CE9 | ?DrawStatBox@CStatBar@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@JJJABVCWideString@@E_N4@Z (unchanged) | RELOCATION_MATCH strict + non-strict | RELOCATION_MATCH strict + non-strict |

pk_all 11 NOADDR (same as HEAD), relsym 0, ppcheck same, vtgate2 / vtmi OK, purity genuine / genuine. One WARN RELOC_NAME
(?g_pGameUI@@3PAUCGameUI@@A -> 0x013B8790 labelled CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass) is HEAD's too. No table, self or
label change; no tracker move. Landing: independent.

land_check: pre stops at the claim (NFB10 active); lcrest stops at its holds stage on the open claim line NFB10 (the coordinator's
claim names 0x00645CE9), so its later stages did not run. Checked by hand instead: orig/ (row + test) equals the main checkout's files;
RESULTS.tsv has one header and one line; HEAD and new grades RELOCATION_MATCH strict + non-strict; pk_all 11 NOADDR on both objects.
