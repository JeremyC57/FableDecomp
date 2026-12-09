# Agent DEF67 hand-back notes (2026-12-09)

Work dir: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentDEF67. Base: wt_T1B2 as given (never moved by me; no git used).

## Runs
| run | state | rows | notes |
|---|---|---|---|
| hover8 | LANDED (2026-12-09_landing_def67_hover8) | 008ea9f0 | UpdateHoverAnim re-port; CAnimSet.h IsLooping opt-in; 2 deletes + 2 adds; NF532-4 waiver |
| sdata | LANDED (def67_sdata) | 00cd4640..00cd4710 (8) | six ?Hook@T@@ selves respelt to NScript OnPersist / Init; 8 relabel lines |
| isstop | land-ready under RN67-1 | 008fd010 | rest stops on T3 nf295 by design; no tracker move |
| dsb | gates clean | 00743d10 | static fastcall Alloc; 1 delete + 1 add |
| mtd | gates clean except vtgate2 BAD inherited from HEAD (RN67-2) | 009d8710, 009d88b0 | 1 delete + 2 adds; 1 relabel line |
| staged/mtdb | NOT a run, not graded | 009d8630, 009d85f0 | needs mtd landed and the worktree moved |

## Queue lines struck as stale (self already carries the PDB spelling at HEAD; checked in self_symbols, not re-graded)
0x0097D130, 0x008C0020, 0x008C0040, 0x008E3720, 0x008E3700, 0x00900DC2, 0x0073FCB0, 0x00744130, 0x007441A0, 0x00743D40, 0x0073D9A0, 0x00739DB0.
0x0091CDC0: self is right; its label check was not done.

## Researched, not started
- 0x0093D720 OnReadyToAttack (see DEBT.tsv).
- 0x0090082B / 0x0090088F / 0x009007C7 (Maze ctor binder), 0x00C26240 (catalog name), 0x00934100 / 0x008138E0: looked at only.

## Not started at all
- Scope 3 (nfb21 rest: CCrimeSet rows 0x00639590 / 0x0065C146 / 0x0065C2D0 / 0x0065CE56; made-up lines at 00512da0 / 00639590 / 00638ee0).
- Scope 4 (0x0055FC90, 0x0070A570, 0x00519F50). 0x00698840 stays held on T3 nf300.

## Facts found (verified by compile + byte compare unless marked)
- CThing +0x60 slot 70 is PhysicsTC->GetFacingVector() (hover8).
- CAIBrain +0x05 is CASuspendableProcess::StopRunning, read by the FableWin inline IsSuspendableProcessStopping (isstop; Ego_r layout + FableWin name).
- lib_microthread: with inline `MarkAsDead() { Dead = true; }` and `~MicroThreadInfo() { }`, the 0x009D8710 unit emits retail's bytes for 0x009D8630, 0x009D85F0,
  0x009D88B0 and itself. HEAD's unit emitted a ??_GMicroThreadInfo that calls an undefined ??1.
- VC7.1 mangles top-level const parameters of a definition (Q6AXPAX@ZQAX), which is the PDB spelling of CreateMicroThread.
- Inference only: a calls-only port of 0x0093C4E0 needs the StealthSeekEnemy flat header to gain its CAIStateGroupBase base.

## Tool notes
- In run mtd SELF_SYMBOLS.tsv was header only after mkres.py (seen once, cause not found; isstop and dsb had theirs). Check it before allgates, else pk shows the respelt self as NOADDR.
- A thin row that includes another row's source: the 'new' grade compiles it against the WORKTREE copy of that source; the 'after' step did compile 009d88b0 against the same-run 009d8710 (its pk went 13 -> 15 symbols). So a four-row mtd run may be gateable through the after path only; not tried.
- mktab2.py note text still says "longfind1" / "STLport"; fix by hand.
