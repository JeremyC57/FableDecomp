# runs/uUE (agent BEH29, 2026-12-06): 0x00957A20 UpdateEmote full port + self respell (the uWF ruling's queued port) -- READY (after uWF)

**Base: HEAD 712c26e952 + uWF.** orig/00957a20.cpp is uWF's rows/00957a20.cpp (the in-place ConvertWFToSeconds rename, what HEAD holds once uWF
lands); HEADERS/ carries uWF's engine/CMainGameComponent.h unchanged (`_CONVERTWFTOSECONDS`) next to this run's own header. head/payload.json was built
at the worktree (pre-uWF): re-run land_check pre once uWF has landed. Run here (no-claim copy, `logs/land_check_pre_noclaim.log`): screen, holds, results OK; stale FAILs on
`orig/00957a20.cpp` alone, as expected for the HEAD + uWF base.

| address | role | old self | new self | grade (overlay = HEADERS/) |
|---|---|---|---|---|
| 0x00957A20 | full port + self respell | `?UpdateEmote@CAIStateGroupBehaviourBaseMethods@@QAE_NXZ` (made-up helper struct) | `?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ` (Ego_r 0x0097C610 + FableWin 0x02C03F10) | RELOCATION_MATCH PASS, strict headers + strict leaf |

The row-local models (CAIStateGroupBehaviourBaseMethods over a local CAIStateGroupBase, local CTCTalk / CSoundPair / CCreatureActionBase /
CCreatureAction_PlayAnimation / CAIBrain / CWorld) are replaced by the shared headers in the recipe of the landed twin 0x0096F570 (BEH28 uWF):
CAIStateGroupBase GetWorld / GetCreature / GetPWorldSeed / AIAction_PerformActionAndWait, CThing::GetTC<CTCTalk> (GETTC_EXPANDED), GFRandom(100, seed)
for the inline ROR13 random (unsigned: the conversion bias), GFFloatRandom.h for the 0.25 roll, CCreatureAction_PlayAnimation.h, CSoundPair.h,
CMainGameComponent::ConvertWFToSeconds. Matched on the first compile. The binder 0x0096F050 already binds the new self (reloc_bindings line); no table
line names the old one. Catalog `CAIStateGroupBehaviourBase UpdateEmote` is right (no relabel). Test: HEAD's (`00957a20_TEST PASS`). Log:
`logs/vland_s1.log` (its one WARN RELOC_NAME is the 0x00415FD3 catalog name `DivideByGameSpeed`, which uWF's relabel replaces).

Header: engine/CAIStateGroupBehaviourBase.h (CAIStateGroup* family, in BEH29's set, not in BRIEF_DEF23's): add-only
`FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_UPDATEEMOTE` (nested in the retail branch: the protected declaration `bool UpdateEmote();`, no layout change).
The inserted lines move the file's ten `FABLE_STATIC_ASSERT` lines, so each is pinned at its old line (`FABLE_STATIC_ASSERT_AT(<line>, ...)`, the
brief's rule; the typedef names stay the same). hdrcheck2 (`logs/hdrcheck2.txt`): default, `FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE` and the new macro
alone all `=same` (the new macro only acts inside the retail branch); CMainGameComponent.h as in uWF. Includer proof (`logs/ppid.txt`): 8 includers, 0
differ, 0 preprocess errors. Diffs: `logs/CAIStateGroupBehaviourBase.h.diff` and `logs/CMainGameComponent.h.diff` (uWF's, copied).
Callers (`logs/callsites_00957a20.txt`): 0x0096F050 (binds the new self) and 0x00957B80 CAIStateGroup_HandyMan::IsRunnable, a tail jump through the
made-up `tail_91b010_00957a20` free function (no table line; it never bound the old self either, so this run neither creates nor cures that split:
HELD.tsv / NAME_FIXES.tsv).

Checks: relocation symbols (`logs/relocs.txt`, hints ConvertWFToSeconds=0x00415FD3): all PDB names bound to their landed targets, plus the template
LowerBound (0x0040F020's landed leaf). pk_all: 0 NEQ (EQ 4). vtgate2: GATE2 OK. holds: no T3 line names 0x00957A20.
Tables: none. EXPECTED_MOVES (cumulative uWF + uDD + uSB + uUE at HEAD): 0x00957A20 split_fixable -> agree_pdb.
