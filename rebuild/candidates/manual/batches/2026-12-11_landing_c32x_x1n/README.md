# Landing c32x_x1n (2026-12-11): 0x0054E6F0 NUISystem::CViewport::Draw from the Codex pass 32 return (test ported)

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place
owner unit `batches/2026-12-11_landing_c32x_x1` (same working tree and commit), which makes its shared inline emit a pick-any copy so this row no longer collides (LNK2005
cleared). Codex's source is used unchanged. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x0054E6F0 | NUISystem::CViewport::Draw (Ego_r + FableWin) | RELOCATION_MATCH |

## Test port
Codex's linker symbol aliases are replaced with plain static definitions plus models of SetIsUsingRelativeCoords (0x004299A8) and
CManager::GetInstance (0x0041E5F2); Draw is called directly. All 4,096 Codex scenarios PASS. Codex's three header patches are already in the base header.

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS; purity genuine; pk_all 7 EQ, 18 NOADDR, 0 NEQ;
  objcheck9 0 bad; full-definer /FORCE link 1 duplicate at HEAD, 0 with x1.
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
- **Tracker:** 0 moves (the address already reads agree_pdb), 0 new splits.

## Table
No change.

## Debt
- **Test models the out-of-line callees** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
