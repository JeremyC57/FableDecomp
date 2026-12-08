# Agent C2B (2026-12-08, Fable): read VC7.1 c2.dll's live-range split barrier rule (account B's request, owner 2026-12-08)

**Request (account B, `docs/journal/2026-11/COORDINATION_LOG.md` 2026-12-08 B->A, owner: "ask A account to have a fable agent do the engineering
task"):** find the rule by which VC7.1's c2.dll places barrier tuples (IL opcode 0x1C) on block boundaries during a live-range split, and the source
fact that decides it, so a row's C++ can be changed to make retail's allocation. This is compiler reverse engineering, diagnostic only: you land
nothing and you never edit a row source.

## The case (read first)
`rebuild/candidates/manual/pending/2026-12-08_b_authoring/00a2f740/`: TERMINAL.md (the whole state, read it twice), NOTES.md, c0.cpp (the best
source, DIFFER 3017v3051), c2tools/ (B12F's gdb tools: df.py, df_host.py, dfshow.py, objcmp.py, occ*.py, regions.py, cnt*.py).
- 0x00A2F740 C3DMeshStats::InitialiseFromFileData. B12F measured that emptying the candidate lists of the 0x1C tuples at the **second split of
  `this`** (the sphere Info -> ebp split), with the source untouched, gives retail's size (3051), frame (0x170), entry registers, and retail's code
  outside the point loop (what-if wi1 / wi2).
- Rule location: c2.dll 0x107A9634 (no-register walker, placement; called from 0x10722D49) and 0x107A9518 (the per-boundary test). The 0x1C
  tuples feed 0x1078B346 (GEN / KILL / GEN2 per block) -> 0x1078B51C (solve) -> 0x1078B372 (pieces).
- Barrier boundaries at that split: end of blocks 1, 2, 10, 11, 32, 133, 140; start of blocks 4, 14, 15, 34, 132, 134, 141. c2's own live sets at
  those edges do not explain them (TERMINAL.md item 5; the +0x54 block set is the open lead).

## Method
1. Rebuild B12F's trace on this lane. The c2probe kit is in the repo: `tools/decomp_pipeline/linux_lane/lane_tools/c2probe/` (c2dbg.py, c2prio.py,
   cfg.py). VC7.1 RTM c2.dll is `$S/wine/vc71rtm/bin/c2.dll` (always hook a **copy** under `$A`, never the lane's file). B's lane path
   `/opt/fable_lane/...` does not exist here: adapt the paths in c2tools/ (copies under `$A`). Reproduce B12F's c0 numbers first (1556 tuples,
   176 blocks; first split's three 0x1C tuples in block 13; second split's 38 tuples and the KILL set above). Stop and report if they do not
   reproduce.
2. **Next experiment (B12F's):** hook 0x107A9518 per tuple it visits for candidate `this` (#87) at the second split; log the two working sets it
   keeps (copies of block +0x40 and of its set argument) and the branch it takes (0x1078BD48 = new 0x1C tuple, 0x107A9672 = add to an existing
   one). Disassemble 0x107A9518 / 0x107A9634 in full and write the test as pseudo-code with every field it reads named by what it holds.
3. From the rule, state what in the IL makes the test fire at blocks 1, 2, 4, 32, 34, 132, 133 (and 10, 11, 14, 15) and what would have to
   differ in retail's IL to remove those barriers. Then propose source forms that would change that fact, and test them as plain compiles
   (no c2 patching) against retail with the lane's grader. A what-if inside c2 is evidence, never a result.
4. If the rule is clear, test it on the two other rows of the same class (B's TERMINAL rows in `pending/2026-12-08_b_authoring/`): 0x005F59C7
   (DIFFER 2649v2652, colouring cut) and 0x00F1EED0 (DIFFER 9262v9262, SIB operand order only).

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentC2B; W=$S/w23/wt_T1B2; cd $W
```
- `$W` (FABLE_ROOT, at the commit that added this brief) is yours alone but strictly read-only: never write, build or run any git command inside it.
  Export `PYTHONDONTWRITEBYTECODE=1`; every work directory under `$A`. The main checkout `/home/user/FableDecomp` is read-only for you.
- Agent T1B10 runs at the same time in `$S/w23/wt_BEH69` / `$S/w23/agentT1B10`: do not touch either.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before compiling.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no land_check /
  run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 3 GB free machine-wide. Traces and objects are large: keep `$A` under 1 GB, delete raw traces once summarised.
- gdb is `/usr/bin/gdb`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Rules
- **No git.** Write only under `$A`. Never edit a row source, a header, a table or any file in the repo: the three rows are account B's claims.
- Byte purity: a proposed source form is plain C++ (ASM_RULES); no c2 patch, pragma or flag outside the owner's rulings is a fix.
- Evidence, not assumption: every claim about the rule cites the c2 address and the measured trace line.

## Hand-back (`$A/`)
- `RULE.md`: the barrier rule (disassembly-backed pseudo-code of 0x107A9518 / 0x107A9634, the fields named), the per-boundary log for 0x00A2F740's
  second split, and the source fact it implies. Written so it can go into `docs/pipeline/MATCHING_PLAYBOOK.md` (B asked for that write-up).
- `ROWS.md`: per row (0x00A2F740, then 0x005F59C7 / 0x00F1EED0 if reached), each source form tried, its grade, and the best source (files under
  `$A/rows/<addr>/`) for B to land.
- `tools/`: the adapted gdb scripts, with the exact command lines.
- End with a short report: the rule in three sentences, what each row's best grade is, and what B should do next.
