# Pass 33 rows, kit g08: 0x00D767F0, held only for the NullString split, on top of g07 (2026-12-14)

Staged and gated; nothing landed. Base: HEAD b42f9c1fcd **with g07 applied** (land g07 0dfadfe31e first). Gated by `land_check.sh` on a
clean worktree at that HEAD with g07 applied (log `logs/land_check.log`). No script from the Codex package was run.

The row binds the protected `?NullString@CScriptThing@@1VCCharString@@A`. Before g07 that moved 0x0143E8EC agree_unverified ->
split_fixable, the row's only blocker (`../RECONCILE.tsv`). With g07's respell it enters with no tracker move. It is a new function
start (Codex BUCKETS A_BYTES_TEST, not in UNMATCHED_ROWS / UNMATCHED_NOW): `apply_new_rows.py` adds its manifest line and `BOUNDS.tsv`
its boundary start (2884 B).

## Rows
| Row | Catalog name | Leaf | Codex source | Bucket / extent | Grade (strict) | Flags |
|---|---|---|---|---|---|---|
| 0x00D767F0 | `NScript::CQ_HangingTreeGoodScript::DoConversations` | `?DoConversations@CQ_HangingTreeGoodScript@NScript@@QAEXXZ` | `rows/00d767f0/00d767f0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 1 / 1 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 13, NOADDR 22, **NEQ 0** |
| vtgate2 | 1 object, GATE2 OK |
| Real VC7.1 link | 1 row object + 13 definers v the definers alone: 0 v 0 lines, **0 new LNK2005 symbols** |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` (empty); no address gains a spelling |
| Table | 1 add, 0 misses; bounds 1 |
| Booking | UNMATCHED_ROWS -0, UNMATCHED_NOW -0 (the row is in neither), RESERVED marked 1 |

Last line of a passing run: `P33_G08_GATES_PASS`.
