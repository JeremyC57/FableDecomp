# Pass 33 rows, kit g54: 0x008E5880 CTCPhysicsStandard::PerformStepBasedMovement on the shared CalculateNoSteps body (row kit; lands after g53) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp f9cada1fd9 with kit g53 applied (g53 lands first: it respells 0x008E52F0 to its PDB
name and adds `engine/CTCPhysicsStandardCalculateNoSteps.h`). Gated by `land_check.sh` on a clean worktree (log `logs/land_check.log`). No
script from the Codex package was run; the row text is the Codex pass 33 row (`rows/008e5880`, read as data).

## Why it was held
RECONCILE: "tracker: NAME_FIXES 0x008E52F0 (PDB protected const, reference parameters: not name-only)". g53 clears that. The second issue
was the Codex row's local `inline` copy of `CalculateNoStepsForStepBasedMovement` with a `0.15f` local. It is now one shared text: the row
includes the g53 header (same statements, reading the landed step-size global at 0x012786A8).

## Row
| Row | Leaf | Grade (strict) | Flags |
|---|---|---|---|
| 0x008E5880 | `?PerformStepBasedMovement@CTCPhysicsStandard@@IAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@AAVC3DVector@@@Z` (Ego_r + FableWin) | RELOCATION_MATCH PASS | /Gr |

The row expands the first CalculateNoSteps call and calls 0x008E52F0 at the other two. Its object emits the body as a pick-any COMDAT,
which is the same selection as the owner after g53, so the link has no clash. The test defines the two globals the shared body reads.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 1 / 1 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 4, NOADDR 32, NEQ 0 |
| vtgate2 | no vftable |
| Real VC7.1 link | 1 row object + 4 definers (incl. 0x008E52F0 after g53): 0 LNK2005 lines, 0 new |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` (0x008E5880 agree_pdb before and after; 0x008E52F0 stays agree_pdb) |
| Table | 2 adds (0x008E52F0 PDB spelling, 0x006AFE60 `CTCPhysicsBase::RespondToCollision`, in Ego_r) |
| Booking | UNMATCHED_ROWS -1, UNMATCHED_NOW -1, RESERVED marked 1 |

Last line of a passing run: `P33_G54_GATES_PASS`.
