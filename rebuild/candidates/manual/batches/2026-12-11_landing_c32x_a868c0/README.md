# Landing c32x_a868c0 (2026-12-11): 0x00A868C0 CIPhysicsFacesSegmentBase::Calculate from the Codex pass 32 return

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place
unit `batches/2026-12-11_landing_c32x_a868` in the same working tree, and both go in one commit. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x00A868C0 | CIPhysicsFacesSegmentBase::Calculate (`/d2inlT52`) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS (the test includes the row); purity genuine;
  pk_all 4 EQ, 0 NEQ; full-definer /FORCE link 0 duplicates; objcheck9 0 bad.
- **Coordinator landing (logs/):** vland --land strict 1 of 1 (no swept tag); objcheck 0 bad; catalog CompilerFlags `/O2 /Oy /W3 /d2inlT52`
  equal to `// Flags:`; manifest line OK; multi-target 20 -> 20.
- **Tracker:** 0 moves against a base taken after unit a868 landed (EXPECTED_MOVES.tsv; the agent's split_fixable -> agree_pdb for
  0x00A868C0 is the move unit a868 made: EXPECTED_MOVES.agent.tsv). 0 new splits.

## Table, bounds
- `?CalculateDividingPlane@CIPhysicsFacesSegmentBase@@KI?AVCPlane@@...` 0x00A86110 (witness 0x00A868C0; written by vland).
- BOUNDS 0x00A86B10 (28 B): the row ends at 0x00A86B09 (`ret 14h`, int3 padding), and 0x00A86B10 starts the next function. Codex's name for it
  (`??0CPhysicsFacesSegmentLeaf@@QAE@ABV?$CArray@G@@@Z`, in the Ego_r and FableWin name sets) is left for that address's own row.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
