# CSoundEvent independent dispatch controls

**Keep 00c20720 and 00c213c0 conditional.** These 31 diagnostic VC7.1 RTM 3077 builds use the merged declarations with local overlays only. None yielded a clean standalone replacement for GetMode, UpdateTrackedParameters or the two earlier callers. The previous exhaustive 00c20720 and combined 26-method results remain in `../sound-order-author63/state-single` and `../eventunit63`. This directory makes no change to those proposals, the catalog or assigned rows. The descriptive method names and inferred state predicates follow that existing evidence.

## What changed

* The two named member adapters in `member-tail` have the same class, return type, argument list and calling convention as the methods they forward to. Each selectable out-of-line copy is an actual five-byte tail jump to the original member, with one displacement at +1. At each live site the compiler expands the adapter and calls the correctly named target directly. `ADAPTERS.tsv` records the extra copies. There is no alias substitution in the original member's operands. `member-visible` adds genuine inline bodies of the dependencies. Neither form conveys the requisite call effects to the optimizer.
* `tail` and `typed` use a named static dispatch through an event reference and a compile-time member-pointer template respectively. Their visible-body variants keep the genuine release switch. All six forms reproduce the earlier independent 15-byte getter and 419-byte update exactly in both code and fields. See `SPLIT.tsv` for comparison to the earlier separate owners. These new dispatch adapters are experiments only and have no retail address claims.
* `in-class` places the real bodies at their declaration sites in the shared class model, isolated in this directory. Its separate 43-byte state copy matches, but the compiler also expands the validation at the caller. The explicit noinline boundary in `in-class-called` restores calls to the original names and still gives 15/419. The size-preference control `size-called` uses /Os on top of /O2 /Oy /W3. It shrinks the switch to 28 and tracking to 385. The mode result remains 15. All other controls use /O2 /Oy /W3 with /D_USE_ANSI_CPP.
* `evaluation` uses a sequenced return for the getter and explicit low-byte flag selection for tracking. `branch` factors the position and pan decisions into two guarded exits. Both tracking bodies are 398 bytes and still test BL. A control using C++03 throw() on the state and mode members reproduces 15/419. The exception specification is unproven and excluded from any proposal.

## Measured constraints

| Method | Reference bytes | Named member tail | In-class with called bodies | Size preference |
| --- | ---: | ---: | ---: | ---: |
| 00c207a0 IsPlayingVirtual | 21 | 25 | 25 | 25 |
| 00c20ee0 GetMode | 11 | 15 | 15 | 15 |
| 00c213c0 UpdateTrackedParameters | 415 | 419 | 419 | 385 |
| 00c21a20 ResumeAfterData | 34 | 36 | 36 | 36 |

The exact grouped GetMode uses ECX at +7 immediately after the CheckState field at +3. The standalone getter reads through ESI at +a and shifts that call to +6. IsPlayingVirtual changes from ECX at +9 to ESI at +c. ResumeAfterData keeps its validation field at +7 and adds an ECX restore at +10 before the next receiver use. Tracking reads TrackFlags into DX and tests DL at +70 and +88 after the two GetMode fields at +68 and +80. The named member and isolated called-body forms use BX, with BL tests at +71 and +89 after fields +69 and +81. Both ECX and EDX are caller-saved. A same-signature tail jump alone supplies no evidence that either register is preserved across an unknown target. No compiler or source control here establishes that fact for the independent objects.

`SUMMARY.tsv` covers 55 measured event definitions. Each object has exactly one ordinary definition. Code and fields compare independently against the registered reference object. The local labels in CheckState are normalized to their own section offsets. `SITES.tsv` records the observed register uses and `*_fields.tsv` lists targets, kinds and addends. `INPUTS.tsv` pins the local artifacts. All comparisons fail before a new link or formal row grade would be appropriate. No new runtime or landing claim is made.

To regenerate the controls from pass33, set PYTHONPATH=. and run ../venv/bin/python on control.py, member.py, inline.py, outlined.py, size.py and report.py in this directory in that order. The in-class variants use a distinct header for tracking because it also needs the getter body. The exact tracking views are retained under their tracking/libpk subdirectories. The other views use libpk directly. The scripts write only the independent control directory.
