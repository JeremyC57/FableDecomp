# Landing c32v_r5 (2026-12-11): two rows from the Codex pass 32 return whose catalogued extent was too long

Agent C32V verified bucket A of the Codex pass 32 return (`pending/2026-12-11_codex_pass32_return/verify/ROWS_C32.tsv`); coordinator account A
landed this run with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates. Agent README: AGENT_README.md.

| address | row | length | grade |
|---|---|---|---|
| 0x0099E690 | GFCharStringToFloat | 344 -> 180 B | RELOCATION_MATCH |
| 0x006BB390 | CGameTimeManager::IsTimeBetween (was Game_IsTimeOfDayInRange) | 537 -> 265 B | RELOCATION_MATCH |

## The tails (BOUNDS.tsv)
Each row's old extent ran into the next function. The code after each row's `ret` and int3 padding is its own uncatalogued start, now in
`manifest/boundary-starts.tsv` and `manifest/functions.tsv` (`discovered boundary`, stand-in names; unlanded):
- 0x0099E750, 152 B: function_partition UNREFERENCED_INCOMPLETE_02.tsv (MISSING, no manifest row); manifest-gaps.tsv; BOUNDS_FIX.tsv
  already recorded 0x0099E690 OVERLONG -> 180 (section 5, 2026-10-31).
- 0x006BB4A0, 265 B: function_partition UNREFERENCED_INCOMPLETE_01.tsv (MISSING, no manifest row); manifest-gaps.tsv.

## Gates
- **Agent (evidence/GATES.txt):** own `// Flags:` only, strict headers + strict leaf and without strict; test PASS under the repo contract;
  purity genuine; pk_all 0 NEQ; no LNK2005 against the full landed definer set; tracker dry run 0 new splits.
- **Coordinator landing (logs/):** vland --land strict 2 of 2 on base flags; no CompilerFlags (none in `// Flags:`); objcheck9 0 bad;
  multi-target 20 -> 20; reloc_bindings unchanged.
- **Tracker:** 0 moves expected and 0 observed (both rows already read agree_pdb; the two new boundary starts move nothing). 0 new splits.
- Names: 0x006BB390 relabelled to CGameTimeManager::IsTimeBetween (MANIFEST_RELABEL.tsv; PDB name).

## Bookkeeping
The two rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
