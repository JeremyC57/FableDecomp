# Landing c32x_w2n (2026-12-11): 0x008F18C0 CTCTavernGameCardBase UpdateHighlightedCard from the Codex pass 32 return (test ported)

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, on top of the in-place
unit `batches/2026-12-11_landing_c32x_w1` (landed in the previous commit; it clears the GetCardDef LNK2005). Codex's source is used unchanged.
Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x008F18C0 | UpdateHighlightedCard (Ego_r + FableWin) | RELOCATION_MATCH |

## Test port
Codex's test included `respell/004bffc0/004bffc0.cpp`, a file only in Codex's tree, so it did not compile in the verifier. The port links the row
object and replaces that include with a model of ClearHighlighted 0x004BFFC0 that forwards to the test's ClearMeshEffect model (retail 0x004BFFC0
is one jmp to 0x004BFE20); the pass line is respelt to the lowercase address. 5544 cases PASS.

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS (links-row); purity genuine; pk_all 6 EQ,
  43 NOADDR, 0 NEQ; objcheck9 0 bad; full-definer /FORCE link 1 duplicate at HEAD (GetCardDef), 0 with w1.
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
- **Tracker:** exactly the 1 expected move (0x008F18C0 `-` -> agree_pdb), 0 new splits.

## Table
No change.

## Debt
- **Test models the out-of-line callees** (ClearMeshEffect, ClearHighlighted; R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).
- **Open item:** the landed row 0x004BFFC0 still has self `_Forward`; its PDB name `?ClearHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z`
  (Ego_r + FableWin) is already bound there. Queued as unit RESPELL:004bffc0, with the namespace-less ClearMeshEffect line at 0x004BFFC0.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
