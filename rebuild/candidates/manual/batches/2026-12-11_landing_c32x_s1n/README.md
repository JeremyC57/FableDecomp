# Landing c32x_s1n (2026-12-11): 0x007C81F0 CTCHitOnCollision::OnCollision from the Codex pass 32 return

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place units
`batches/2026-12-11_landing_c32x_p1` and `batches/2026-12-11_landing_c32x_s1` in the same working tree; all three go in one commit. Codex's source
is used unchanged. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x007C81F0 | CTCHitOnCollision::OnCollision (Ego_r + FableWin) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS (8192 cases, links-row); purity genuine;
  pk_all 6 EQ, 55 NOADDR, 0 NEQ (the row's own `__find` COMDAT reads EQ at 0x007C8130 once bound, PK_FIND_COMDAT.txt); full-definer /FORCE
  link 0 duplicates, also with s1's new 0x007C8130 object; objcheck9 0 bad.
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
- **Tracker:** no move of its own on top of s1 (0x007C8130 stays agree_std), 0 new splits.
- **BOUNDS:** 0x007C84F0, 18 B, a tail start (the STLport `find` forwarder shape, unreferenced; instantiation not proven).

## Table
Two adds, witness 0x007C81F0: s1's `std::__find<CThingGameObject**, CThingGameObject*>` spelling at 0x007C8130 and
`vector<CThingGameObject*>::push_back` at 0x0078915C.

## Debt
- **Test models the row's callees** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5), as for 0x007AA880.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
