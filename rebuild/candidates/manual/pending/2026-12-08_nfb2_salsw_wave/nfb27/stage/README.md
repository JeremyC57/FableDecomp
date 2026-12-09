# NFB27 stage: resume steps

Nothing is half-built here: every run under ../runs is closed (see each README.md). The stage holds no pending headers of mine.
Do not take agentNFB25's staged CSalVoice.h.

Environment: `export S=<scratchpad>; source $S/wine/env.sh; A=$S/w23/agentNFB27` (tools in $A/tools are pointed at agentNFB27 and wt_BEH69;
repoint both for a new agent / worktree).

Order per run: `mkrun.sh <run> <addrs>` -> write runs/<run>/rows/*.cpp -> overlay x/ov_<run>/{include/engine, src/compiled/<landed path> symlinks}
-> runwork/<run>_work/leaves.txt -> `qc.sh <ov>/include runwork/<run>_work/head/oracle.tsv rows...` -> `VS="head new" HOV=<ov>/include grade_run2.sh <run>`
-> `gates.sh <run>` -> tables -> `pkrun_wt.sh <run>` -> `python3 dnafter.py <run>` -> `REL=<t3 ids, comma> OWNCLAIM="NFB27 naming" allgates.sh <run> [prior]`
-> `MACRO=<m> ppid.sh <HEADERS> <abs out> <rows>` -> RESULTS.tsv, EXPECTED_MOVES.tsv -> `lcall.sh <run>`.

Next work, in order:
1. 0x00C54F30 (HELD.tsv): own run stacked on u2a. Start: `sdkcmp2.py 00c54f30='?Mix@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@I_N@Z'` (SDKOBJ=$S/w23/agentNFB18/x/sdk),
   then identify the sibling 0x00C54EA0 among the SalSw3DVoice.obj privates, port both onto engine/CSalSw3DVoice.h (/GS row).
2. OpenAL 2D / 3D class cut (FLAGS F-NFB27-1 / 1b): vtdump.py 012b8cc8 20, 012b8d48 21; coffvt.py on SalOpenAL2DVoice.obj / SalOpenAL3DVoice.obj;
   respell the two ctors, slot-0 rows 0x00C56830 / 0x00C568C0, implicit dtors 0x00C56850 / 0x00C568E0 (thin, /EHsc), factories (pull T3 rename2).
3. CSalOpenALVoice slot respells (F-NFB27-2), row by row after ownchk.sh (B owns 0x00C724F0 / 0x00C71E10 / 0x00C71E90 / 0x00C5B7C0).
4. Scope 3 of BRIEF_NFB26 (not started).
