# Landing c32x_s1d (2026-12-12): 0x00A12D20 CPhysicsMeshObject::GetNavigationLineList from the Codex pass 32 return (test ported)

Agent C32X (slice S1B, run s1d); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper
gates, on top of `batches/2026-12-12_landing_c32x_s1e` (same commit), whose respell of 0x00BDB750 it needs. Codex's source; test ported.
Agent README: AGENT_README.md.

| address | row | grade (strict + plain) |
|---|---|---|
| 0x00A12D20 | CPhysicsMeshObject::GetNavigationLineList (Ego_r + FableWin) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS (336 cases; the fixture supplies the landed
  0x00A73D70 GetNavigationLines body); purity genuine; pk replay with s1e landed: OK, 3 EQ (evidence/POSTPK_S1E_S1D.txt); before s1e the
  `__uninitialized_copy<C2DLineF*>` copy read EQ_AMBIG against 0x00BDB750's wrong name (R524-1). Gained holds 0; table sim 1 add, 0 misses.
- **Coordinator landing (logs/):** vland --land 1 win; objcheck 0 bad; multi-target 20 -> 20; the one table `add` was already present
  (MISS dup add, GetNavigationLines, from S1A k1).
- **Tracker:** exactly the 0 expected moves (0x00A12D20 had no status move; its callee respells landed with S1A).

## Debt
None.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
