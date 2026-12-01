# wfr3 landing (2026-12-01): closure pool C01, 12 binder rows, 19 naming moves

Closure pools (owner order: fast naming-queue progress): each closes split targets whose own row already carries the PDB / std name by
respelling the landed binder rows that still call them under stand-in names. Pools: `pending/2026-12-01_wfr3_handback/POOLS/`.

- Rows: 0x0048D680 0x004DA525 0x004E40C3 0x005BC237 0x00723240 0x0076C710 0x0076C6D0 0x00B98560 0x00D7C6D0 0x00D84B20 0x0086D4A0
  0x0086D4E0, ported onto the STLport containers header and the engine headers (deque / vector / map destructors, push_back,
  __uninitialized_fill_n / __uninitialized_copy).
- Moves: 12 to agree_pdb, 7 to agree_std (agree_pdb 32,837 -> 32,849, agree_std 5,346 -> 5,353); 0 new splits. 15 table lines
  replaced or deleted after a full census; 6 catalog relabels.
- Gates: land_all pre / land / relabel / tracker (exactly the 19 expected moves) / pk / witness OK; verifier: one block.
- Pulled by the coordinator: 0x009E7BD0 (HOLDS line 133 names the row for its own ??_G route; the callee respell is sound but the
  hold must be discharged first), with its table replace and the 0x006FCF10 move.
- Debt / follow-ups: 0x004E40C3 stays split until binder 0x004E6D8A respells; header-lane items in the hand-back FOLLOWUPS.tsv.
