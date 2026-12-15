# tools02b: respell_batch handles HAND self lines and target-less HAND lines, and the tools02 test runs after apply

A small follow-up to tools02. It covers:
- G2 findings S2_04-1, S2_04-2 and S2_05-3 (the same gap as S2_03-1);
- the three post-apply artifacts the coordinator recorded in `tools02/logs/APPLIED_TEST.md`.

It is patches only; nothing changes until the coordinator applies them. Both are unified diffs against origin/FullDecomp at a9f7f88dde (K02 landed),
where `git apply --check -p1` is clean. `naming_batch/respell_batch.py` is unchanged since tools02 (6908de24e9).

| file | what |
|---|---|
| `patches/01_respell_batch_hand_self.patch` | `naming_batch/respell_batch.py` build and assemble (below) |
| `patches/02_test_tools02_after_apply.patch` | `pending/2026-12-15_plan3/tools02/test_tools02.sh` and `test_g2g6.sh` run correctly once tools02 is applied |
| `test_tools02b.sh WT [OUT]` | replays the S2_04 and S2_05 cases with the tools02 tool (the bug must show) and with patch 01 (it must not); prints `TEST_TOOLS02B_OK` |
| `logs/` | `test_tools02b.log`; `test_tools02_g2.log` (the tools02 `g2` part with patch 01); `test_tools02_after_apply.log` (the `lf` and `ns` parts with patch 02, at origin) |

## Patch 01: respell_batch.py
**The bug.** `build --hand` mapped every HAND line as a callee, with `self='n'` and the line's own target column.

S2_04's binder 0x008853A0 respells its own self through a HAND line, plus the inline constructor `??0C3DVector_008853a0@@QAE@MMM@Z`
(a pick-any COMDAT, target `-`). The tools02 tool did four things wrong:
- OWNERS.tsv kept the old leaf.
- SELF_SYMBOLS.tsv and RENAMED.tsv had no self.
- TABLE_CHANGES.tsv got `add ??0C3DVector@@QAE@MMM@Z -`.
- RENAME.tsv said "the call / reference to 0x-".

S2_05's 0x008AD050 had the same table adds with target `-`, for four of its own pick-any inlines (the callback `operator()` and the local
CList begin / end). In both kits the build also predicted no move for selves the tracker then moved:
- 0x008853A0 agree_unverified -> agree_pdb;
- S2_05's 0x008954A0, 0x008A37B0 and 0x008A5FF0 rtti_identified -> agree_pdb.

Each agent fixed its kit by hand.

**A HAND line whose old symbol is the owner's census self at HEAD is the self respell.**
- It is mapped with `self='y'` and target = the owner, whatever its target column says.
- The `// Leaf:` normalisation sees it.
- OWNERS, SELF_SYMBOLS, RENAMED and LEAFEQ follow, as for a kit-line self.
- Its table add (P, owner) stays, as for kit-line selves (K02, S2_04, S2_05).

**A HAND line with no address target is map-only.**
- It is used in the rename map for objeq_rename.
- It is skipped by the second-target check.
- It writes no table line and no `done` entry.
- RENAME.tsv calls it "a definition inside the object with no retail target (HAND, map only)".
- No rename with a non-address target ever reaches TABLE_CHANGES.

**The move prediction counts the respelt spelling.**
- After the kit, a target's names are `(names - gone) | {P of every rename at that target}`.
- It is predicted agree_pdb when that set is exactly {P} and P is a PDB name, or is the target's RTTI name.
- The tools02 rule, `names - gone == {P}`, missed every target whose new spelling was not yet among its names, which is every self respell.
- P falls back to the single respelt spelling at the target when no kit line names it.

## Patch 02: the tools02 test after apply (`tools02/logs/APPLIED_TEST.md`)
- **lf.** If patch 01 reverse-applies cleanly (`git apply --reverse --check`), origin already carries it; the test notes that and uses it as it is.
- **lf, line 108.** A kit `land_check.sh` that is `cmp`-equal to the stub or to the shared gate is not a fork. That covers the stub kits (S2_03 / S2_04 / o07 / K02 ...) and the gate's own copy in `tools02/new/`. Every other file must still be in LEGACY_FORKS.
- **ns.** If patch 02 is already applied, the baseline tracker run is taken with it reversed, so the test still measures the ??_7 shift instead of 0 moves.

## Test results (`logs/`)
| case | commit | tools02 tool | patched tool |
|---|---|---|---|
| S2_04: 0x008853A0 HAND self + HAND constructor `-` | aa9d38b800 (S2_04's landing parent) | bug shown: old leaf, no SELF_SYMBOLS / RENAMED, `add ... -`, 2 tracker mismatches | 11 checks hold; tracker matches 2 moves; OWNERS / SELF_SYMBOLS / RENAMED / TABLE_CHANGES / EXPECTED_MOVES / LEAFEQ equal the hand-fixed S2_04 kit |
| S2_05: 0x008AD050 kit self + 4 HAND inlines `-`; 0x008A37B0 kit-line rtti_identified self | e5983ed918 (S2_05's gate commit) | bug shown: a table line with target `-`, inline lines not map-only, no 0x008A37B0 move predicted, 2 tracker mismatches | 6 checks hold; tracker matches 2 moves; the six kit files equal the hand-fixed S2_05 kit for both addresses |

0x008A37B0 stands in for 0x008954A0, which S2_05 also fixed by hand: 0x008954A0's source at e5983ed918 has no entry in the shared census cache
(the S2_05 agent's census run is not in `$S/census/cache`), so prep leaves it.

Regression: the tools02 `g2` part passes with patch 01 (`TEST_TOOLS02_OK`, `logs/test_tools02_g2.log`):
- the n06 replay gives the same 36 owners, table deletes and 30 moves;
- its kit passes the shared gate;
- the two planted negatives revert their rows.
The `lf` and `ns` parts with patch 02, run at origin a9f7f88dde (tools02 applied), give `TEST_TOOLS02_OK` (`logs/test_tools02_after_apply.log`):
- both patches are noted as already applied;
- the 102 kit `land_check.sh` files are 6 stubs, copies of the gate, or listed forks;
- the ??_7 shift is still measured: 210 moves, agree_std 5598 -> 5399.

## Use
The coordinator applies both patches. My S1 kits, and later S2 kits, then build with the patched tool and need no hand fix for HAND self or
inline lines.
