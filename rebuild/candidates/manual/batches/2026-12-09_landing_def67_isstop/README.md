# Landing def67_isstop (2026-12-09): 0x008FD010 takes the PDB self of CAIStateGroupBase::IsStopping

Agent DEF67 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF67.md`), coordinator account A. Agent README: AGENT_README.md.

- Self respell: `?IsStopping@CAIStateGroupBase@@QBEJXZ` -> `?IsStopping@CAIStateGroupBase@@IBE_NXZ` (Ego_r + FableWin; the spelling caller
  0x009542B0 already binds), re-ported on engine/CAIStateGroupBase.h + CAIBrain.h. The byte read at CAIBrain +0x05 is
  CASuspendableProcess::StopRunning (Ego_r layout) through FableWin's inline `IsSuspendableProcessStopping`. No header or table change.
- T3 (ruling RN67-1): the nf295 line names 0x008fd010 but is about the made-up binder in 0x0093C4E0, which stays owed. The line was set
  aside for the land and restored byte-identical (t3_restore.py; cmp against the saved copy).
- Spellings left at 0x008fd010: the self, and the made-up binder lines of 0x0093C4E0 (Adapter) and 0x0094FEB0 (DragonMethods). Tracker:
  no move (split_fixable stays; 4 -> 3 spellings).
- Gates: pre PASS; lander 1 landed, 0 held; pk --leaf OK (0 NEQ); re-witness 1 of 1; post PASS.
