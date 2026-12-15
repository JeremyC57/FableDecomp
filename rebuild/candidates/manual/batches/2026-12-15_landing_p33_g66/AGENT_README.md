# Pass 33 kit g66: row 0x00C61D10 CAmbientEvent::Trigger (after rename kit g65) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 8638cc3c39 + g65 (local simulation commit). Land g65 first. Gated by
`land_check.sh` on a clean worktree (log `logs/land_check.log`). The row comes from the Codex package
`2026-12-14_codex_pass33_return/rows/00c61d10`, read as data. No script from the package was run.

## Row
| Address | Leaf | Flags | Grade |
|---|---|---|---|
| 0x00C61D10 | `?Trigger@CAmbientEvent@@QAEXPAVCAmbientEmitter@@@Z` | base (`/O2 /Oy /W3`, as the source `// Flags:` line) | RELOCATION_MATCH, test PASS |

581 bytes, then 11 bytes of `int3` padding up to 0x00C61F60 CPKVoiceHandle::UpdateScaledParameter.

The row calls 0x00C383D0 as `CAmbientDef::ApplyTo`, the g65 spelling. At HEAD that call split the target against its stand-in self.

## Table
Four adds, witness 0x00C61D10. Each matches the target's landed leaf:
- 0x00C46DA0 `SPosition2D::Add`;
- 0x00C61C60 `CPKArray::GetCount`;
- 0x00C61C00 `CPKArray::GetRandom`;
- 0x00C36C70 `CAmbientScene::Lookup`.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 0, NOADDR 1, NEQ 0 |
| vtgate2 | no vftable |
| Real VC7.1 link | the row object (no landed definer of its external symbols): 0 LNK2005 |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` |
| Booking | UNMATCHED_ROWS / UNMATCHED_NOW lines dropped, pass 32 RESERVED note marked landed |

Last line of a passing run: `P33_G66_GATES_PASS`.
