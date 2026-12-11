# Landing c32x_u1n (2026-12-11): 0x007DB5C0 CTCTavernGameCardBlackjack::Split from the Codex pass 32 return

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, on top of the in-place
unit `batches/2026-12-11_landing_c32x_u1` (which clears its hold TRK:007dcb10, landed in the previous commit). Codex's source and test are used
unchanged (byte-identical to the return; bucket-A includes-row test). Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x007DB5C0 | CTCTavernGameCardBlackjack::Split (Ego_r + FableWin) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS; purity genuine; pk_all 11 EQ, 68 NOADDR,
  0 NEQ; objcheck9 0 bad with u1's selfs and the tables; full-definer /FORCE link 0 duplicates, also with u1's four new objects.
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
- **Tracker:** 0 moves (0x007DB5C0 already agree_pdb; 0x007DCB10 stays agree_std with u1 landed), 0 new splits.

## Table
Three adds, witness 0x007DB5C0: u1's `vector<vector<CCard*> >::insert` spelling at 0x007DCB10, `vector<long>::insert` at 0x007DC750, and
`CTCTavernGameCardBlackjack::ReorderCards` at 0x007DA810.

## Debt
None.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
