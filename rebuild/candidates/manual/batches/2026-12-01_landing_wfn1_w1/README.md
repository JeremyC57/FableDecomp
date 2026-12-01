# wfn1 landing (2026-12-01): naming workflow, four screened pools of one-binder closures

Hand-back: `pending/2026-12-01_wfn1_handback/` (P1-P4: porter folders, verifier findings excluded). Run dirs: this one and
`2026-12-01_landing_wfn1_{w2,w3,w4}`. agree_pdb 32,738 -> 32,762, agree_std 5,342 -> 5,343 (25 expected moves, exactly).

## Batches
- **W1 (8 rows):** 0x0047EEE4, 0x00497F80, 0x004C7CA0, 0x004D4C88, 0x004DA4FA, 0x004FD020, 0x005063D0, 0x00520C80. 11 moves. 0x004DA4FA
  (RN-W1A-1, RHP23-2 extended to an implicit std copy ctor) and 0x0047EEE4 (RN-W1A-2) carry DEBT lines (P1/DEBT.tsv).
- **W2 (5 rows):** 0x006116E0, 0x005B5CF8 (+ 0x005B62FE, 0x005BC6B3), 0x0055C600. 3 moves.
- **W3 (10 rows):** 0x00614700, 0x00655C86, 0x00687C80, 0x00687DB0, 0x0068E4D0, 0x0068F9D0, 0x00692920, 0x006A4B80, 0x006E0DB0 (+ co-binder
  0x006E1620). 10 moves.
- **W4 (4 rows):** 0x00707930 (+ 0x00707970, 0x00707AD0; a narrowing of 0x007070D0), 0x00730070. 1 move.

## Pulled before landing (13 rows; HOLDS.tsv, routes in HEADER_QUEUE)
0x005299C0 unit (4 rows, RWN1B-1), 0x0055C5B0 and 0x0052C8B0 (RP-9), 0x00675BE0 (NF559-1), 0x006BAA40 (RN-W3-1), 0x00714730 + 0x00715710
(NF559-1), 0x006E0FA0, 0x00703590, 0x00751BC0 (R522-7 / R521-1: re-port onto the existing headers).

## Coordinator checks
- Each pool passed an adversarial verifier; its blocks were applied as pulls, with each pulled row's TABLE, HAND, EXPECTED and T3 close
  removed or flipped by hand (EXPECTED rebuilt from the witness of each closing table line).
- Every EXPECTED `from` status re-checked against the current base (lwh2); `apply_table --dry` per batch after the pulls: misses 0,
  multi-target 21; every new table spelling grepped in the PDB sets; no row is account B's (UNMATCHED / claims).
- T3 matched by tag + column-2 content (line numbers had moved twice): 13 closed (`naming/T3_CLOSED_WFN1.tsv`), 48 pulled and restored.
- W3's head/payload.json lacked co-binder 0x006E1620 (the first run stopped at `pre`, nothing landed); replaced by the fresh HEAD payload,
  equal on every shared entry.
- land_all: pre x4, lander 8+5+10+4 landed / 0 held, multi-target 21 -> 21, tracker exactly 25 moves, pk (gained copies leafref n / reach n;
  one reach-only NEQ also NEQ at HEAD, debt), witness clean. Three derived slot adds were not applied: other_spelling, non-PDB `?v00` /
  `??_E` on a target whose self lacks the spelling (NF530-7, slot rule).
