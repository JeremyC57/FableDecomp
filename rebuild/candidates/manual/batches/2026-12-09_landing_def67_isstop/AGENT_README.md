# run isstop (agent DEF67, 2026-12-09): 0x008FD010 CAIStateGroupBase::IsStopping (PRIORITY beh queue line)

LAND-READY UNDER RULING RN67-1 (coordinator, 2026-12-09). land_check rest STOPS on "008fd010 T3 nf295"; that T3 line is about the binder in 0x0093C4E0, stays owed
and is NOT pulled (T3_PULL.tsv is header only). The coordinator sets the line aside for the land and restores it byte-identical after (t3_restore.py).
Because rest stopped, no pk_head file exists and POST_SIM.txt is a crash trace, not a result. Every other gate ran: grades, relsym 0 problems, pk 1 NOADDR,
purity, passchk, tracker.

HAND_TABLE_CHANGES is empty. TABLE_CHANGES: none. No header change (four existing opt-in macros only), no test change. 1 row.

| row | old self | new self | what |
|---|---|---|---|
| 0x008FD010 | `?IsStopping@CAIStateGroupBase@@QBEJXZ` | `?IsStopping@CAIStateGroupBase@@IBE_NXZ` | respell + re-port on engine/CAIStateGroupBase.h + engine/CAIBrain.h |

Grade: HEAD strict HEADER_POLICY (local model) -> new MATCH PASS strict and non-strict.

## Names
- Self: Ego_r.pdb / FableWin.pdb `?IsStopping@CAIStateGroupBase@@IBE_NXZ` (protected, const, bool); the landed 0x009542B0 already binds this spelling.
- The CAIBrain +0x05 byte: CASuspendableProcess::StopRunning. Ego_r layout of CASuspendableProcess has Running at +4 and StopRunning at +5; the RTTI chain is
  CAIBrain : CSuspendableProcessMicrothread : CASuspendableProcess; FableWin.pdb lists the inline reader
  `?IsSuspendableProcessStopping@CASuspendableProcess@@QBE_NXZ`. The row calls PBrain->IsSuspendableProcessStopping() (inlined) and reads its own Terminated.
  Two sources (Ego_r layout + FableWin function name); no header change was needed, the members are in the shared headers behind existing macros.

## Table spellings at 0x008fd010 after the run
- `?IsStopping@CAIStateGroupBase@@IBE_NXZ` (self, and witness 009542b0)
- `?IsStopping@CAIStateGroup_StealthSeekEnemy_Adapter@@QAE_NXZ` (witness 0093c4e0; made up; T3 nf295, stays)
- `?IsStopping@DragonMethods@@QAE_NXZ` (witness 0094feb0; made up; stays)
Tracker (main, before -> after): status split_fixable -> split_fixable (no move; n_spellings 4 -> 3; the tracker's tier field reads T3 -> T1). No worse than HEAD.
EXPECTED_MOVES.tsv is header only.

## Finding (RN67-1 condition 3; inference, not compiled)
A calls-only port of 0x0093C4E0 onto the real self does not look possible without a class change: the row's Adapter derives from the flat
engine/CAIStateGroup_StealthSeekEnemy.h (a `_pad_0x04` layout with no CAIStateGroupBase base), and the real IsStopping is a protected const member of
CAIStateGroupBase. Reaching it needs either the StealthSeekEnemy header to derive from CAIStateGroupBase (the flat-struct header change), or a row-local
redeclaration of CAIStateGroupBase (a local model of a class that has a shared header, which strict mode rejects). The same holds for 0x0094FEB0 (DragonMethods).
