# Lane A PAUSE_STATE (round 24, paused on owner request 2026-12-17)

## State
- No kit was handed over this round. Kit P4A_CWM1 (CWorldMap unit, base a565cc6cca) has NOT passed its gates.
  - Last run: g8. It stopped at 7d: `CHAIN_STOP leafeq 004fb4d0`.
  - Cause: the LEAFEQ map for 0x004FB4D0 lacks the callee respell `?gnr@P@@QAEHHH@Z -> ?GetNextRegionOnWayToRegion@CRegionConnectionGraph@@QBEJJJ@Z`.
  - Fix: fill columns 5/6 (map_old/map_new) of the 004fb4d0 line in p4a/r24/cfg/rows.tsv. That line now reads `004fb4d0  ?M@S@@QAEHHH@Z  ?GetNextRegionOnRouteTo@CWorldMap@@QBEJJJ@Z`.
    Copy the map format from a line that has one, e.g. 004fb330.
  - Steps 0 to 7b passed in g8 (8 is not reached yet).
- The worktree is removed. The unpassed kit folder is saved at p4a/r24/kit_P4A_CWM1_unpassed/ (plus README.draft.md, which still lists 0x004FB310: remove it from the draft).
  All inputs are in p4a/r24/: cfg/, new/, stage.py, vt/*.expected, DECISIONS.tsv.keep, and g*.log.
- Restart:
  1. `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a24 <base>` (absolute path!).
  2. `python3 p4a/r24/stage.py $W $KD P4A_CWM1 p4a/r24/cfg`.
  3. `cp p4a/r24/DECISIONS.tsv.keep $KD/DECISIONS.tsv; mkdir $KD/logs; cp p4a/r24/vt/*.expected $KD/logs/`.
  4. `bash gate_slot.sh bash p4a/gate24.sh P4A_CWM1 $PWD/p4a/r24/g9`.
  5. Run `git checkout -- .` before every restage.
  6. On a new base, recheck that the HEAD texts of all touched files and the OPEN records are unchanged.

## Kit P4A_CWM1 now: 16 rows, 15 expected moves (all to agree_pdb)
- Rows: 004fb4b0 004fc130 004fc150 004fb330 004fb4d0 004fcbb0 004ff390 00828590 0063a6e0 0051d1e0 (Option S thin row of 005066e0) 006b1580 006bdc60
  004b3060 004b33e0 00891e30 00506940.
- Moves:
  - rtti_identified: 004fb4b0 004fc130 004fc150.
  - split_unknown: 00828590 0063a6e0.
  - split_fixable: 004fb330 004fb4d0 004fcbb0 004ff390 0051d1e0 00500eb0 004fc180 00506940 01244ab4 01244284 (lane B's record).
- Fixes this round, after the gate stops:
  - CIDrawWorldMap.h: the trailing assert is pinned as FABLE_STATIC_ASSERT_AT(20, ...). Without the pin, 4b found 260 includers that differed.
  - PK_DEBT has 2 lines: 0051d1e0 map/vector ctor copies, emitter 005066e0, comdat IDENTICAL. The thin row carries a Pick-any note, and T3_ADD has 2 matching lines.
  - VT_ACCEPT has 2 lines, 0051d1e0 and 00506940, with logs/vt_*.expected.
- Dropped from the kit: 0x004FB310 PeekDefinitionManager (and with it the 00415fbc side move and the Run_00415fbc table delete). Reason: 6b CLASH.
  - The new self would be strong, but landed 0x00502E90 (PEEKDEFINITIONMANAGER_INLINE) defines a referenced pick-any copy, which would give LNK2005.
  - It needs a unit decision: an Option S unit with 00502e90, or a change to 00502e90. Ask main.

## LEFT for CWorldMap
- 0x004FB310 (above).
- 0x004FE630 GetNavigationSectionOffsetInFile: needs the real std::set / pair / CAFile.
- 0x00501D30 GetLevelFilesFromWorldFile: the stand-in body is in binder 00502170.
- The now-unused PASS22_SOUNDTHEME opt-in in CWorldMap.h (phase P).
- The 006b1580 F2d rider.

## Next units (brief round 24)
- CShaderRenderManager 11, CGameCameraManager 10, CGroundNavigatorExternalInterface_Methods 10 (E3), CHandleBasedMemoryPool 8, then 5+ classes by size.
- Then the CThingSearchTools C7 rows 0x00685EE0 / 0x00914AA0.

## Lessons
- A header add that moves lines before an unpinned FABLE_STATIC_ASSERT changes __LINE__ and breaks 4b exact-text equivalence: pin it.
- An Option S thin row gains every copy of the parent TU. Book NEQ copies as PK_DEBT against the parent, and record the vtgate2 verdict in VT_ACCEPT.
- A respell of a function that a landed row also emits inline (pick-any) fails 6b: check `llvm-objdump -t` of the binders first.
- Respelt callees need LEAFEQ map columns.
- Never run `git stash` in the worktree (the stash list is shared with the main checkout). An accidental one was dropped at once.

- 2026-12-18 (main): the autoport pilot kit AP_CIE_1 takes 7 CIEngine rows from E3 (00b232e0, 00b233d0, 00b233e0, 00b23430, 00b23440, 00b23480, 00b235e0); skip them on resume.
- 2026-12-18 (main): autoport kits AP_NBQ_1 (00a7d920 00a7d930 00a7d940 00a7d970 00a7d980) and AP_EIPB_1 (00b3aa60 00b3aa70 00b3aa90 00b8fda0 00b8fdb0) take these E3 rows; skip them on resume.
