# N4_TOOLS3b: step 6b lists pre-existing outside copies of a new self, and stops on a copy the kit changes

Tools kit (PLAN4 wave 1, agent B, item B1). It replaces patch 02 of `pending/2026-12-15_plan3/N4_TOOLS3` (committed 28c9df40d3).
**That original patch 02 is superseded and is not to be applied.** Patch 01 of N4_TOOLS3 is already applied (620c90ea47) and is a
precondition here (`orphan_check.py --symbols`). The coordinator applies this patch to the shared checkout. Tracker moves: **0** (tools kit).

It implements the advisor ruling "Pre-existing outside copies of a new self" (EXTRA_RULES, 2026-12-16, N4_TOOLS3 patch 02; amends
S2_CST-2 for these copies).

| Patch | File | Applies at |
|---|---|---|
| `patches/01_strongdef_newself_definers.patch` | `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/strongdef_check.py` | `git apply --check` clean at d3c02f31c8 (the tip when this kit was made) |

The patch was rebuilt as the brief asks: `git diff --no-index` of the tip's `strongdef_check.py` against the lane file
`$S/tools3/b2/strongdef_check.py`, then the paths set to `a/` and `b/`. The rebuilt patch is content-identical to the one saved at the
pause (only the `index` line's hash width differs). The saved patch was written after b2's last edit, so it already held the
`STRONGDEF_HEAD_COMPILE_ALL` switch and the TOOL ERROR message; the pause note was cautious there. The tip's `coordinator/kit/` differs
from the overlay used by the replays (`$S/tools3/pk3b`) only in `strongdef_check.py`, so the replays ran the tip's gate plus this patch.

## What it changes (step 6b, new-self check)

Before: N4_TOOLS3 patch 01 lets 6b find every landed object outside the kit that defines a new self (the definer census,
`orphan_check.py --symbols`). Under S2_CST-2 a DIFFERENT pick-any copy in such an object stops the kit, even when the kit never touched
that object (the N1_E1B case: six `??_GCCreatureAction_*` copies that predate the kit).

After, for a copy that **only the definer census finds** (not a census caller, a reloc_bindings row at the address, an uncached name
match or a kit row; those keep S2_CST-2 unchanged):
- a strong definition still stops (CLASH);
- a DIFFERENT copy that is referenced from code in its own object still stops;
- otherwise the object's HEAD copy is compiled from a temporary copy of HEAD's text (`OUT/head_tree`: HEAD's `rebuild/include` and
  HEAD's text of the object's source, through `FABLE_HDR_OVERLAY`; the gated tree is never touched) and compared with
  `comdat_cmp --norm-anon`:
  - IDENTICAL to its own HEAD copy: **listed** in `OUTSIDE_COPIES.txt` ("pre-existing, listed"), with any `??_E` weak-alias reach
    noted on the line;
  - not IDENTICAL: **stop**, "the kit changes an outside copy";
  - the HEAD compile fails: **stop**, with its own message `TOOL ERROR: ... did not compile from HEAD's text ... this is the check
    failing, not the kit`.
- Shortcut: when the kit stages no header and the object's include closure (at HEAD and in the tree) holds no kit FILES path, the copy is
  HEAD's by construction and is listed without compiling. `STRONGDEF_HEAD_COMPILE_ALL=1` turns the shortcut off (used by the tests).
- `STRONGDEF_NO_DEFINERS=1` still turns the definer census off.

Every listed copy belongs on the N4_AUDIT2 census table plus a T3 line if the table lacks it (the ruling); the gate only lists it.

## Results

### Fast test at the tip: `test_n4_tools3b.sh WT [OUT]` (`logs/test_n4_tools3b.log`): N4_TOOLS3B_TEST_PASS

Run at d3c02f31c8 in a clean worktree. The script applies the patch, runs strongdef_check standalone with `--selves`, reverses the patch
and restores any fixture edit (worktree clean afterwards).

| # | Check | Result |
|---|---|---|
| 1 | N1_MZB's self `??1CAIStateGroup_MazeBase@@UAE@XZ`: 11 IDENTICAL copies (the 8 Maze parents among them), none listed, exit 0 | PASS |
| 2 | 0x008BDF40's `??_GCCreatureAction_CastWillGhostSwordSpell@@UAEPAXI@Z`: the pre-existing DIFFERENT copy in 0x008BBF90 is listed (reached by alias), exit 0 | PASS |
| 3 | **Synthetic stop fixture** (labelled synthetic as ruled): a staged replace of 0x008BBF90's source with a `#pragma optimize("s", on)` first line, so the outside copy changes; CLASH "the kit changes an outside copy", HEAD side compiled in `OUT/.../head_tree`, tree untouched by the check | PASS |
| 4 | Control: `STRONGDEF_NO_DEFINERS=1` never reads 0x008BBF90 | PASS |

### N1_MZB at `067595242a^` (d3339aea0c), the full gate with this patch (`logs/gate_MZB_clean.log`): KIT_N1_MZB_GATES_PASS

Run alone at the pause round. 6b: 11 landed objects outside the kit define the new self; all 11 are identical pick-any copies; 0 listed.
48 s.

### N1_E1B at `924edfe0e1^` (f9639fdf2a), two replays run one at a time (`logs/replay_*`)

`$S/tools3/N4_TOOLS3/replay/replay_gate.sh WT $S/tools3/pk3b OUTROOT NAME 924edfe0e1^ N1_E1B` (the script committed in
`N4_TOOLS3/replay/`), in agent B's own worktree, with nothing else of agent B running. The coordinator was told before the first and
after the second (ruling R9). The earlier N1_E1B run (pause round) overlapped another gate and is void; its output was discarded.

| Replay | Window (UTC) | Verdict | 6b | STRONGDEF lines | Outside copies |
|---|---|---|---|---|---|
| default | 11:24-11:35, 681 s | KIT_N1_E1B_GATES_PASS | 171 s | 55 HEAD, 4 SAME, 6 OUTSIDE | 6 listed by the include-closure shortcut, each alias-reached |
| `STRONGDEF_HEAD_COMPILE_ALL=1` | 11:36-11:48, 719 s | KIT_N1_E1B_GATES_PASS | 173 s | 55 HEAD, 4 SAME, 6 OUTSIDE | all 6 compiled from `OUT/head_tree` (`sd_head/`), comdat_cmp IDENTICAL to their own HEAD copies, listed |

The six listed copies (comdat_cmp DIFFERENT from the home in both runs):

| New self (home) | Outside object | Symbol |
|---|---|---|
| 0x0084ABE0 | 0x00923BE0, 0x0094B6D0, 0x00968100, 0x0096D500 | `??_GCCreatureAction_PutDownThingAtTable@@UAEPAXI@Z` |
| 0x008BDF40 | 0x008BBF90 | `??_GCCreatureAction_CastWillGhostSwordSpell@@UAEPAXI@Z` |
| 0x008BE150 | 0x008BD040 | `??_GCCreatureAction_TeleportIn@@UAEPAXI@Z` |

Each is reached through its object's `??_E` weak alias from `.rdata` (the vftable slot). They go to N4_AUDIT2's table grouped by cause:
4 wrong base in PutDownThingAtTable, 2 with an out-of-line own destructor (N4 pause note).

### Logged real-route case: the N1_TCP0 shape (`logs/n1_tcp0_shape_*`)

The real route to "the kit changes an outside copy" was tried on the N1_TCP0 shape: a same-path replace of parent 0x009041A0 (an owner)
whose non-owner thin row 0x00593666 emits a pick-any copy of 0x004D6915's self `??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z`.
Result (fixture at 2d5796ece0, `--selves`, 143 outside definers): 29 SAME, 114 OUTSIDE listed, exit 0. The parent reads as a kit
object (SAME, comdat_cmp IDENTICAL), and the thin row 0x00593666 never appears: a thin row is not a 6b candidate (its object is the
parent's TU). So that shape cannot reach the stop; the stop path is proven by the synthetic fixture (test 3) only. The control run (no
change) is `n1_tcp0_shape_control.log`.

## Effect on agent kits

Once applied, a self-respell kit no longer needs the hand definer check (`orphan_check.py --symbols`, then comdat_cmp) that the briefs ask
for until N4_TOOLS3b is applied.

## Files

- `patches/01_strongdef_newself_definers.patch`: the patch.
- `test_n4_tools3b.sh`: the fast test (needs `$S`, a clean worktree at the tip with N4_TOOLS3 patch 01 applied).
- `logs/test_n4_tools3b.log`, `logs/gate_MZB_clean.log`, `logs/replay_E1B_default*.{log,txt}`, `logs/replay_E1B_compileall*.{log,txt}`,
  `logs/replay_E1B_compileall_COMDAT_CMP_head.txt`, `logs/n1_tcp0_shape_*`.
- No RENAME map, rows, tables or T3 lines.
