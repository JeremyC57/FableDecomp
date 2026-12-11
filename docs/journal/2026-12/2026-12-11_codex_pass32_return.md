# 2026-12-11: Codex pass 32 return, verification and first landings (Account A)

Codex handed back pass 32 ("it did as much as it could"). The return was treated as untrusted data: none of its scripts were run, and every
claim was regraded on repo tools before anything landed.

## Headers
- Codex's common header patch replayed onto HEAD (433 records, 204 files) plus 14 new headers without a create record; three more
  asserts pinned with `pin_asserts.py`.
- Input-equivalence over every landed row: 0 of 58,410 differ; planted-token control 40 of 40 caught.
- Landed as `batches/2026-12-11_landing_c32_headers` (217 headers). `C3DBoundingBoxOBBSSE.h` is held out: it carries `__asm` and no row
  that needs it has passed the ASM_RULES path.

## Row grades (repo tools, `pending/2026-12-11_codex_pass32_return/verify/`)
Second run, after fixing three harness defects of the first (`/Oy-` injected into `/Os` rows, placeholder names, strict leaf off):
188 of 210 rows byte-match (MATCH or RELOCATION_MATCH on their own `// Flags:`, strict headers + strict leaf); 104 of those also pass a
repo-contract test (bucket A). Bucket B (62) has tests that work only under Codex's link setup; bucket C (22) has no test; bucket D (22) is
held by a gate (14 source fails, 2 leaf mismatches, 3 byte differences, 1 purity, 1 portability, 1 relocation identity).

## Agent C32V (bucket A)
All remaining gates per row: pk_all, LNK2005 in the /FORCE link with the full landed definer set, objcheck9 / vtgate2, tracker dry run,
ownership. Result: 26 ready in four runs, 1 ready but waiting on a caller unit (0x00A868C0, T3 nf298), 77 held (25 LNK2005, 23 tracker
units, 9 pk_all, 5 test, 4 strong extra, 4 naming, 3 Codex holds, 2 bounds, 2 asm). Notes and rulings:
`pending/2026-12-11_codex_pass32_return/c32v/`.

## Landings
`session_kit/batch_template.sh` wrapped with the gates it lacks: stop unless every row wins, no swept flag or pragma tag, catalog
CompilerFlags equal to the row's `// Flags:`, one functions.tsv line per row, the tracker post step against EXPECTED_MOVES, relabels
(manifest, boundary-starts), BOUNDS starts and descriptive lines.

| record | rows | notes |
|---|---|---|
| c32v_r1 | 9 | small template instantiations and two console handlers; 4 std `leaf:` objcheck lines (R-STDLEAF) |
| c32v_r3 | 6 | 610 to 1447 B; one table add |
| c32v_r5 | 2 | GFCharStringToFloat 344 -> 180 B, CGameTimeManager::IsTimeBetween 537 -> 265 B; tails 0x0099E750 / 0x006BB4A0 catalogued |
| c32v_r2 | 9 | 8 table adds; 0x0062D190 new start; 0x00C6E050 SDK descriptive name; one anonymous-namespace hash corrected to the exe's |

Every record: 0 new splits, multi-target lines 20 -> 20. Four rows rest on a model-only or body-copy test (R-HOSTMODEL, the 2026-11-20
precedent) and carry that as debt in their records.

## Next
One agent at a time: the LNK2005 header-port unit (moves the landed strong definers onto their headers; 25 held rows then need the full
link check), then the 0x00A868C0 caller unit, then buckets B, C and D.
