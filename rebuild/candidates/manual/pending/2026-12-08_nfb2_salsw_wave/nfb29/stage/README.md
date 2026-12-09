# NFB29 stage: resume steps

Nothing is half-built: every run under ../runs is closed. The stage holds no pending headers; stage/evidence holds SDK compares for the
next cuts. Environment: `export S=<scratchpad>; source $S/wine/env.sh; A=$S/w23/agentNFB29` (tools in $A/tools point at agentNFB29 and
wt_BEH69; repoint both for a new agent; lcall.sh carries `--claim NFB29`).

Order per single-row self respell (what the six runs used): `mkrun.sh <run> <addr>` -> rows/<addr>.cpp (tools/mkrow.py splices the landed
platform model between a header file and a body file; macro set in x/macros.txt) -> `echo "<addr> <leaf>" > runwork/<run>_work/leaves.txt`
-> `qc.sh $A/x/emptyhdr runwork/<run>_work/head/oracle.tsv rows...` (SAME) -> `VS="head new" HOV=$A/x/emptyhdr grade_run2.sh <run>` ->
`gates.sh <run>` -> `mktab.sh <run> <addr> <old> <new> <class> <member> <basis> <dn note> <results reason> [from to why]` ->
`RLEN=<len if unpadded> sdkcmp2.py -v <addr>=<sym>` -> `pkrun_wt.sh <run>` -> `dnafter.py <run>` -> `OWNCLAIM="<agent> naming" allgates.sh <run>`
(background mode) -> README / GATES -> hand back. x/trk_before was deleted to save disk: trkrun3.sh rebuilds it on first use.

Traps (NFB28's three still hold: background mode for long gates; never regrade includers of engine/CSalOpenAL.h through
FABLE_HDR_OVERLAY, use sbx.py roots; merge a prior run's descriptive_names_after by hand for a stacked run), plus:
- sdkcmp2.py needs RLEN for a row with no int3 padding after it (F-NFB29-1).
- allgates.sh's lcall step needs RESULTS.tsv to exist first (write the tables before allgates, or rerun lcall.sh alone).
- ownchk.sh reads the worktree; repeat the four greps on the main checkout before each hand-back.

Next work, in order:
1. The CSalOpenAL platform class cut (F-NFB28-1; D-NFB29-2 ends with it). Rows: ctor 0x00C55CD0, dtor 0x00C56370, slots of 0x012B8C18:
   0 ??_G 0x00C565D0, 1 Create 0x00C56A40, 2 Release 0x00C56490, 3 SetCaps 0x00C56060, 6 CreateReverb 0x00C55F00, 7 SetHeadroom
   0x00C55D70, 8 EAXSet 0x00C564F0, 9 EAXGet 0x00C55F60, 10 ProcessStart 0x00C55FE0, 11 ProcessEnd 0x00C56020 (4 / 5 landed by oal23).
   Bases per row from stage/evidence/SDKCMP_platform_and_callees.txt (re-run the unpadded ones with RLEN first). Check every row for B
   ownership first (not done). The class name change also moves ~30 `?X@CAudioContext` selves and g_AudioContext (reloc_bindings: 34
   CAudioContext lines, 21 witnesses), and two addresses already carry B's real spellings beside the stand-ins (0x00C4D740
   ?ALGetProcAddress@CSalOpenAL, 0x0143BDB0 ?g_OpenAL: witness B's 0x00C71870). Smallest closed slices, each one member with all its
   callers: {0x00C72560 SourcePause + caller 0x00C727B0}, {0x00C575F0 SourcePlay + its callers}; they need the member (and its
   entry-point slot, e.g. +0x74 for alSourcePause) on engine/CSalOpenAL.h as an add-only opt-in on B's header: ppid over every includer,
   B's rows regraded read-only in a sandbox root.
2. F-NFB28-2 with the lead F-NFB29-4 (0x012B8D98 probably ??_7CSalOpenALReverb@@6B@): compare the SDK reverb table and ctor first.
3. D-NFB29-1 / F-NFB29-2: {0x00C72E00 -> CalcParams, 0x00C72C40 -> UpdateQueue, callers 0x00C72FE0 / 0x00C73050}; stacks on runs pq and
   update. B's opt-ins CALCPARAMS_PASS31 / PLAYQUEUE_PASS31 declare both members but include engine/CSalOpenAL.h and change the
   PlayQueue declaration site: check the vftable order of a TU that defines them against 0x012BEE40 before use.
4. 0x00C4E1B0 (F-NFB28-4): re-author onto engine/CSalOpenALBuffer.h after an SDK compare.
5. Scope 3 of BRIEF_NFB26: F-NFB25-2 (0x00C33110), F-NFB24-7, F-NFB24-1 (not started; NFB28's stage/README.md step 3 has the lead).
