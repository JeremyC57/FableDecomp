# Kit P1_DECL_F_3: 3 rows stop defining their own strong copy of a function another row defines (declaration edit, 19 copies, 0 tracker moves)

Gated at 627fbf6284: `KIT_P1_DECL_F_3_GATES_PASS`, 48 s (`logs/gate_P1_DECL_F_3.log`). Built by pipeline5 `pl_decl.sh` (respell_batch `build --decl`). Owner rule: EXTRA_RULES "2026-12-18 owner decisions: strong local copies" rule 1; rules (c) / (d) per row in DECL.tsv. Gate step 6b: owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0

Rows proven: 3; lines left: 5 (LEFT.tsv); predicted moves: 0; tracker check: matches (0 moves).

**Declaration edits (owner 2026-12-18, strong local copies rule 1).** 19 copy rows delete their own strong copy and use the shared declaration; each leaf is byte- and relocation-identical (LEAFEQ.tsv), the symbol is no longer defined in the row object.

strong duplicates cleared: 19 (symbols): every copy of the symbol outside its home leaves, and the HEAD scan finds no other definer.

**Addresses taken.** None claimed (no rename, no move). Copy rows: 0069e2e0 00c67c00 00c68a50. No producer owns them (plan6/queue, plan5/assign; reserved.py) and none is in hp_samples/active.txt.

## Landing
- Queue subject: `land: 3 rows drop their own strong copy of a function another row defines and use its declaration, leaves unchanged, 19 strong duplicates cleared, 0 tracker moves (pipeline kit P1_DECL_F_3)`
- Body: `Declaration edit (owner 2026-12-18, strong local copies rule 1): each row's leaf is byte- and relocation-identical (gate 7d, LEAFEQ.tsv); the copied function is no longer defined in the row object (gate 6b owner link clean).`
