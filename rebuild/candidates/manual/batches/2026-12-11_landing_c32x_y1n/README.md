# Landing c32x_y1n (2026-12-11): 0x0053E9A0 NUISystem::CScrollingViewport::ProcessEvent from the Codex pass 32 return (test ported)

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place
owner unit `batches/2026-12-11_landing_c32x_y1` (landed in the previous commit), which makes its shared inline emit a pick-any copy so this row no longer collides (LNK2005
cleared). Codex's source is used unchanged. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x0053E9A0 | NUISystem::CScrollingViewport::ProcessEvent (Ego_r + FableWin) | RELOCATION_MATCH |

## Test port
Codex's linker aliases are replaced with models of GetInstance and GetUIScale (0x0041CF47; the model keeps Codex's screen set-up rule, so the
scaled cases stay); ProcessEvent is called directly. The one sub-check that ran the real CMouseCursor rows is dropped (those rows are not linked
here); the remaining 6,272 cases PASS.

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS; purity genuine; pk_all 1 EQ, 15 NOADDR, 0 NEQ;
  objcheck9 0 bad; full-definer /FORCE link 1 duplicate at HEAD, 0 with y1.
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
- **Tracker:** 0 moves (the address already reads agree_pdb), 0 new splits.

## Table
No change.

## Debt
- **Test models the out-of-line callees** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
