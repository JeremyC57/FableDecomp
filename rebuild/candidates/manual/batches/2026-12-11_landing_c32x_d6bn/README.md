# Landing c32x_d6bn (2026-12-11): 0x00A571A0 C2DLineF::GetPointOnLine from the Codex pass 32 return (Option S thin row)

Agent C32X (unit REGATE:D6, 2 of 6); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper
gates, after the in-place owner unit `batches/2026-12-11_landing_c32x_d6b` in the same working tree; both go in one commit. Codex's option-s
source, test and catalog entry are used unchanged. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x00A571A0 | C2DLineF::GetPointOnLine (`?GetPointOnLine@C2DLineF@@QBEMABVC2DVector@@AAV2@MPAV2@PA_N@Z`, Ego_r + FableWin) | RELOCATION_MATCH |

The row is an Option S thin row: its own `// Leaf:` and an `#include` of the owner 0x00A57140 source, which now holds both lib_line.obj bodies in
address order (d6b).

## Gates
- **Agent (evidence/):** graded in a sandbox carrying d6b's owner (tools/mkrun_sbx.sh): strict (headers + leaf) and plain on the row's own
  `// Flags:`; test PASS (links-row); purity genuine; pk_all 1 EQ, 11 NOADDR, 0 NEQ, gained-copy check 0 holds; objcheck9 0 bad;
  s_unit_check `OK owner 00a57140 ... members 00a571a0`. Link `own_dups=2` against the owner object: the two strong definitions of the same TU
  (the Option S thin-row case, as 0x009C7900 / 0x00838740); both COMDATs sha1-identical across the thin row, sandbox owner and d6b owner objects.
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
- **Tracker:** 0 moves (already agree_pdb through the table), 0 new splits.

## Table
No change.

## Debt
None.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
