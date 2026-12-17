# P5C_MT_1: 0x01383C98 is the block-local static `mult_to_stay_off_table` in DealCard (agent C, PLAN5 round 2)

The kit moves `static float mult_to_stay_off_table = 2.0f;` from file scope into the `else` block of
`CTCTavernGameCardBlackjack::DealCard` (row 0x007DAEF0), where FableWin.pdb records it. The datum 0x01383C98 then binds the
compiler's local-static spelling `?mult_to_stay_off_table@?BG@??DealCard@CTCTavernGameCardBlackjack@@QAEXXZ@4MA`.

**Evidence (DECISIONS.tsv, basis empty: a PDB name).**
- FableWin.pdb lists `mult_to_stay_off_table` as an S_LDATA32 float inside an S_BLOCK32 of DealCard (`fablewin:S_BLOCK32 in DealCard`).
  Ego_r lists it at function scope. The coordinator ruled (2026-12-17) that TLC follows FableWin: one PDB, used as proven.
- The local-static tracker rule (a4d1e08a26, `rebuild/oracles/local_statics.tsv`) reads the spelling as the PDB name.
- The scope number `?BG@` comes from compiling the real row (a mock gave `?O@`), not from a guess.
- Retail initialises the datum as plain .data (2.0f), so the block-local static needs no guard and the function body is unchanged.

**Built with:** `respell_batch.py prep` / `build` at 7bfbbe6f27 (lane edit `mt/edit.patch`). 1 row proven by objeq_rename / leafeq
(the leaf `?DealCard@CTCTavernGameCardBlackjack@@QAEXXZ` is unchanged; RENAME.tsv / LEAFEQ.tsv).
- **TABLE_CHANGES:** delete `_mult_to_stay_off_table` -> 0x01383C98, add the local-static spelling (witness 0x007DAEF0).
- **DESCRIPTIVE:** the style line `_mult_to_stay_off_table` at 0x01383C98 is deleted (the address now has a PDB name).
- **Tracker moves: 1.** 0x01383C98 agree_descriptive -> agree_pdb. Under the five-move floor; allowed because it closes a coordinator ruling.

## Gate

Gated at 7bfbbe6f27 (first gate): **KIT_P5C_MT_1_GATES_PASS**. The log is `logs/land_check.log`.

| Step | Result |
|---|---|
| 1 | include_gate: 1 changed path, 0 includer lines |
| 3 | 2 table lines (1 delete, 1 add); multi-target 44 -> 44; 1 descriptive line; 0 descriptive lines left on an old spelling |
| 3d / 3b | 0 symbols lose their last address; residual binders 0 |
| 4 | regrade **1 / 1** MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 5 | pk_all EQ 5, NOADDR 25, NEQ 0 gained |
| 6 / 6b | vtgate2: 0 objects with a vftable; strong-definition 0 clashes, 0 HEAD debt; 0 new selves |
| 7d | LEAFEQ PASS (904 bytes, 28 relocations) |
| 7b | owner link: LNK2005 / LNK1169 lines 0 on both sides, 0 gained |
| 8 | moves **1**, expected 1; 0 addresses gain a spelling outside EXPECTED_MOVES |

## Known

- decisions_check: `FAIL LANE 01383c98 assigned to TRUTH, decision from C`. The record is the TRUTH lane's X6 multi-target line
  (3 targets for `_mult_to_stay_off_table`); the coordinator assigned this ruling to lane C (brief, round 2 item 1).
- The two other `mult_to_stay_off_table` records (0x01383C94, 0x0138927C) moved to agree_pdb with P5C_TOOLS_FS2 / FS3; this kit does not touch them.
- Neither the row nor the address is in RESERVED.tsv or SHARED_ROWS.tsv.

## Landing block

- Queue subject: `land: P5C_MT_1, mult_to_stay_off_table at 0x01383C98 becomes DealCard's block-local static (FableWin), 1 tracker move`
- Body: `Coordinator ruling (follow FableWin, one PDB): the static moves into the else block of CTCTavernGameCardBlackjack::DealCard (0x007DAEF0) and binds ?mult_to_stay_off_table@?BG@??DealCard@CTCTavernGameCardBlackjack@@QAEXXZ@4MA; the style descriptive line is deleted. objeq_rename / leafeq. Gated: 1 move = expected.`
