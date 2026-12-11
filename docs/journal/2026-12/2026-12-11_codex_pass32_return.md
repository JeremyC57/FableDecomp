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

## Agent C32W (bucket A rows C32V held)
Ruling R-LNK2005-HEADER: fifteen in-place owner units (h1..h15) move 36 landed strong definers onto their header inlines in the nf86 /
nf88 pick-any form, so the held Codex rows' own pick-any copies no longer collide in the full-definer link. 21 rows that were HEADER_POLICY
under strict at HEAD now pass strict. Landed in four groups with `session_kit/run_template.sh` (land_check pre / land / post):

| group | units | notes |
|---|---|---|
| C32WH1 | h1 h2 h4 h5 h7 h8 | h8: one stand-in witness line (CBasicStringChar::Append) dropped, unreproducible after the port |
| C32WH2 | h9 h10 h11 h13 | |
| C32WH3 | h12 | baked 0x0099A410 replaced by Codex's genuine row; table rewritten (`remove` is not an apply_table action); PassPattern set between pre and land; one NF532-4 identity waiver |
| C32WH4 | h3 h6 h14 h15 | one RN564-2 debt line unchanged from HEAD (??_GCScriptThing) |

New Codex rows, R56-2 route: c32w_c1 (10; three offset-relocation adds dropped, the base binding covers them), c32w_c2 (6), c32w_c3
(0x00766DD0, the test switch taken out of the row and a test that links the row object). Every record: tracker exactly the expected moves,
multi-target lines 20 -> 20.

Bucket A: 44 landed, 60 open (`c32w/AGENT_HELD.tsv`); buckets B / C / D 0 landed. Rulings: R-TUMATE keep, R-VT-SLOTDEBT slot-owner unit, R-VT-NORTTI vtnortti.py,
R-PK-GSELF-2 0x007FF2F0 through as debt (`c32w/README.md`).

## Next
One agent at a time: C32X on the 60 open bucket A rows (CScriptThing slot-owner unit, tracker units, pk_all, 0x00D67890 by vtnortti,
0x008F12D0's opt-in + 0x008F0B20 port, the 0x00A868C0 caller unit, tests, bounds, naming), then buckets B, C and D, then the rows that do
not byte-match.
