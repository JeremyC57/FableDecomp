# Landing c32x_w1n (2026-12-11): 0x008F12D0 CTCTavernGameCardBase ProcessInput from the Codex pass 32 return

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place unit
`batches/2026-12-11_landing_c32x_w1` (owner 0x008F0B20 GetCardDef now emits a pick-any copy, so this row's row-local inline copy no longer
collides: LNK2005 cleared) in the same working tree; both go in one commit. Codex's source is unchanged; Codex's test is unchanged except its pass
line, respelt to the lowercase address the verifier's pattern reads. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x008F12D0 | ProcessInput (Ego_r + FableWin) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS (includes-row); purity genuine; pk_all 8 EQ,
  48 NOADDR, 0 NEQ; objcheck9 0 bad; full-definer /FORCE link 1 duplicate at HEAD (GetCardDef), 0 with w1.
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
- **Tracker:** 0 moves (the address already reads agree_pdb as a table target), 0 new splits.

## Table
No change.

## Debt
- **Test models the out-of-line callees** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
