# Pass 33 kit g53: 0x008E52F0 respelt to its PDB name, its body on a shared header (rename kit, ahead of row kit g54) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp f9cada1fd9. Gated by `land_check.sh` on a clean worktree at that HEAD (log
`logs/land_check.log`). In-place rename kit: no new row; one landed row changes (OWNERS.tsv) and one header is added. No script from the
Codex package was run.

## Why
NAME_FIXES 0x008E52F0: the landed self `?CalculateNoStepsForStepBasedMovement@CTCPhysicsStandard@@QAEXMPAVC3DVector@@PAJJ@Z` (row-local
public struct, pointer parameters) is not retail's spelling. Ego_r and FableWin both carry
`?CalculateNoStepsForStepBasedMovement@CTCPhysicsStandard@@IBEXMAAVC3DVector@@AAJJ@Z` (protected const, reference parameters).
engine/CTCPhysicsStandard.h already declares it so (`FABLE_RETAIL_CTCPHYSICSSTANDARD_STEP_DISTANCE_PASS32`). The held Codex row 0x008E5880
binds the PDB spelling (tracker: 0x008E52F0 agree_unverified -> split_fixable). At HEAD the landed row also fails strict headers
(HEADER_POLICY: its row-local CTCPhysicsStandard).

The Codex respell unit (`respell/008e52f0`, g24) replaced the step-size global with a local `0.15f` and dropped the descriptive binding of
0x012786A8 (agree_descriptive -> `-`). That is why it was not applied. This kit keeps `?g_fStepBasedMovementStepSize@@3MA` at 0x012786A8.

## What this kit does
- New `engine/CTCPhysicsStandardCalculateNoSteps.h` (add-only): the inline body on the shared class, reading the landed globals
  `g_fStepBasedMovementStepSize` (0x012786A8) and `DELTA_NOTIONAL_ZERO` (0x0129BA3C).
- 0x008E52F0 (replace source and test): includes the header and emits the one pick-any COMDAT through an anonymous-namespace helper that
  names only its own leaf (route R-LNK2005-HEADER, g13 / g14 form). The member is protected, so the address is formed in a derived helper
  struct (`Fidelity: scaffolding, not retail`). The test links the row object and calls it through a `using` access struct (6 cases).
  The file name is unchanged.
- Why the pick-any form: retail CTCPhysicsStandard.cpp holds both functions, and 0x008E5880 expands the first call inline while it calls
  0x008E52F0 at the other two. So that row needs the body visible, and a strong owner would be a second definition (LNK2005).
- Tables: the self_symbols line replaced; labels file. No reloc_bindings line spells the old symbol, and no landed source outside the kit
  spells it (census via `RENAMED.tsv`).

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 1 / 1: 0x008E52F0 RELOCATION_MATCH, test PASS (HEADER_POLICY at HEAD) |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | NEQ 0 gained |
| vtgate2 | no vftable |
| Owner link (7b) | 0 LNK2005 lines, HEAD 0, gained 0 |
| Residual binders (3b) | 0 |
| Tracker | 1 move == `EXPECTED_MOVES.tsv` (0x008E52F0 agree_unverified -> agree_pdb); 0x012786A8 unchanged (agree_descriptive) |

Last line of a passing run: `P33_G53_GATES_PASS`.
