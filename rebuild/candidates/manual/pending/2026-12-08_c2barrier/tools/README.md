# tools/ -- agent C2B, 2026-12-08. All diagnostic; they hook a COPY of c2.dll (c2dbg.py makes it per run under $C2PRIO_RUNS).

Environment for every command:
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentC2B; W=$S/w23/wt_T1B2
export FABLE_ROOT=$W PYTHONDONTWRITEBYTECODE=1 LANDVERIFY_WORK=$A/lv A C2PRIO_RUNS=$A/runs
pgrep -x wineserver32 >/dev/null || wine cmd /c exit </dev/null >/dev/null 2>&1
LEAF='?InitialiseFromFileData@C3DMeshStats@@QAE_NABVCCharString@@ABVC3DMeshFile@@_NPAVCMovableResourceMemoryPool@@@Z'
```
| tool | command used | what it does |
|---|---|---|
| g.py | `python3 tools/g.py 00a2f740 3051 "$LEAF" rows/00a2f740/v2.cpp --flags /Gr --save` | plain-compile grade (verify_and_land.parity_of; retail bytes from $FABLE_EXE); `--save` writes `<src>.dis` / `.diff`; appends ATTEMPTS.log |
| dcmp.py | `python3 tools/dcmp.py q/00a2f740/retail.dis rows/00a2f740/v2.cpp.dis [--slots] [--n 60]` | listing diff with relocations masked; `--slots` also masks `[esp+N]` |
| slotmap.py | `python3 tools/slotmap.py q/00a2f740/retail.dis rows/00a2f740/v2.cpp.dis` | retail slot -> our slot table when the code is equal with slots masked |
| grp.py + grp_host.py | `GRP_CFG='{"func":"InitialiseFromFileData"}' python3 tools/grp_host.py rows/00a2f740/c0.cpp c2/c0grp.json /Gr` (30 s) | trace of the group split pass 0x107A8F54 (regions, sets, barrier sites), the per-block helper 0x10740EBC and the per-candidate walker 0x107A9634; `"creators":1` also logs every 0x1C tuple creation with its return address |
| grpshow.py | `python3 tools/grpshow.py c2/c0grp.json` | prints the calls: ids, regions (blocks, free registers), barrier sites |
| bar.py + bar_host.py | `python3 tools/bar_host.py rows/00a2f740/c0.cpp c2/c0bar.json /Gr` (default watch [87]; `BAR_CFG='{"watch":[ids]}'` selects others) | per-tuple trace of 0x107A9518 for the watched candidate ids (occupied / free sets before each tuple). The call-level events were used (run once with watch [87]: the walker never ran for #87); the per-tuple part has not been exercised |
| df.py, df_host.py, dfshow.py, cnt.py, cnt_host.py, regions.py, objcmp.py, occ*.py | `python3 tools/cnt_host.py rows/00a2f740/c0.cpp /Gr`; `python3 tools/df_host.py rows/00a2f740/c0.cpp c2/c0df.json /Gr`; `DF_CFG='{"wi_split":7}' OBJ_OUT=c2/wi1.obj python3 tools/df_host.py ...` | B12F's tools with the paths adapted (dfshow.py: the event loop no longer stops at ktraw events). Used for the reproduction |
| grpsim.py | `python3 tools/grpsim.py c2/c0grp.json c2/v2grp.json c2/5f_b0grp.json` | replays RULE.md section 2 from a grp.py trace and compares regions, region register sets and the ordered barrier sites with c2's (all ten calls EQUAL: c2/grpsim_result.txt) |
| jcmp.py | `python3 tools/jcmp.py q/00a2f740/retail.dis rows/00a2f740/s3.cpp.dis` | compares jump targets by instruction index (the graders and dcmp.py normalise them away) |
| objdis.py | `python3 tools/objdis.py c2/wi1.obj "$LEAF" a2f740 c2/wi1.dis` | disassemble a function of an object |
| phook.py + phook_host.py, pack.py, qs.py | `PH_CFG='{"func":"InitialiseFromFileData@C3DMeshStats","tracew":false}' python3 tools/phook_host.py rows/00a2f740/v1.cpp c2/v1ph.json /Gr` | hand886's frame-packer trace (paths adapted). pack.py's replay does not fit this function (regime 0) |
| c2fn.py | `python3 tools/c2fn.py 107A8F54` | recursive-descent disassembly of one c2 function (c2.dll is block-reordered) |
| c2dis.py / c2own.py | `python3 tools/c2dis.py 10722CBB 60`; `python3 tools/c2own.py 107411ef` | linear disassembly; which function owns an address |
| c2dbg.py, c2prio.py, cfg.py | `python3 tools/c2prio.py rows/005f59c7/b0.cpp --trace --blocks` | copies of the repo's c2probe kit |

Reproduction of B12F's numbers (all reproduced): c0 DIFFER(3017v3051) 150 hunks; 1556 tuples / 176 blocks; three 0x1C tuples in
block 13 at the first split; 38 tuples at the second split, KILL(#87) = {1, 2, 4, 10, 11, 14, 15, 32, 34, 132-134, 140-142, 145};
wi1 = 3051 bytes, frame 0x170, `mov ebp,ecx`. One difference: 16 of the 38 tuples list all five ids, 14 list {42, 89, 92}, 6
list {42, 87, 89, 92}, 2 list {92} (TERMINAL.md says each lists the five).

Notes
- grp.py numbers blocks by their position in the function's block list at each group call (`"prio_order":1` in GRP_CFG keeps
  the priority-pass ordinals instead, which is B12F's numbering; later calls then show blocks made after that pass as 0).
- `c2/c2.dll` is a copy of the toolchain's c2.dll (for the static disassemblers); `q/*/retail.dis`, `*.diff` and `rows/*/*.dis`
  hold retail or compiled bytes. None of that goes into the repo. Only RULE.md, ROWS.md, the sources and the scripts are text.
- Nothing under $W or /home/user/FableDecomp was written; no git command was run.
