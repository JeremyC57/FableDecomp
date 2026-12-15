# Pass 33 kit g64: row 0x0078891D CTCMeleeTrap::PerformPossibleTrapDamage (after rename kits g62 and g63) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 47427fd739 + g62 + g63 (local simulation commits). Land g62, then g63,
then this kit. Gated by `land_check.sh` on a clean worktree (log `logs/land_check.log`). The row comes from the Codex package
`2026-12-14_codex_pass33_return/rows/0078891d`, read as data. No script from the package was run.

## Row
| Address | Leaf (Ego_r / FableWin) | Flags | Grade |
|---|---|---|---|
| 0x0078891D | `?PerformPossibleTrapDamage@CTCMeleeTrap@@AAEXMM@Z` | `/Gr /Os` (catalog flags; tc_trap.obj size build) | RELOCATION_MATCH, test PASS |

466 bytes. The next function starts at 0x00788AEF, so there is no gap.

## Earlier tries (coordinator item 2: "retry with its catalog flags")
- With `/Gr /Os`, the row itself grades on HEAD. Two callee selves split its relocation pairs: 0x0078971D and 0x007898CC were stand-ins.
- Try 1, the Codex respell units as given: 0x0078971D gained a NEQ copy of 0x00788FFC `vector<CThingGameObject*>::_M_insert_overflow`
  (137 v 137 bytes). The 0x007898CC test failed only on the catalog PassPattern.
- Try 2: `FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY` in 0x0078971D, with the growth body supplied by its test. This gives 0 gained NEQ
  (kit g62).
- The transform copies 0x007896AF / 0x007896E6 also needed their selves respelt (kit g63) so that the row's calls do not split them.

## Table
Six adds, witness 0x0078891D: 0x0078971D, 0x007896AF, 0x007896E6, 0x007898CC, 0x0076EA60 GetAllTrailsLastWeaponTrailPoints and
0x00788617 ProcessPossibleStrike. Anonymous-namespace symbols are added in the self spelling recorded by g62 / g63. The tracker merges `?A0x`
build tags.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | RELOCATION_MATCH, test PASS (a RELOC_NAME warning on 0x0078971D: `label_agrees` cannot parse that template label, the old label too) |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 20, NOADDR 129, NEQ 0 |
| vtgate2 | no vftable |
| Real VC7.1 link | row + 16 landed definers v definers alone: 0 LNK2005 either side |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` (0x0078891D was already agree_pdb through its caller) |
| Booking | UNMATCHED_ROWS / UNMATCHED_NOW lines dropped, pass 32 RESERVED note marked landed |

Last line of a passing run: `P33_G64_GATES_PASS`.
