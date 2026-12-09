# NFB28 stage: resume steps

Nothing is half-built: every run under ../runs is closed (README.md per run). The stage holds no pending headers.

Environment: `export S=<scratchpad>; source $S/wine/env.sh; A=$S/w23/agentNFB28` (tools in $A/tools point at agentNFB28 and wt_BEH69;
repoint both for a new agent / worktree; lcall.sh carries `--claim NFB28`).

Order per run (unchanged from NFB27): `mkrun.sh <run> <addrs>` -> rows/*.cpp -> overlay x/ov_<run>/{include/engine, src/compiled/<landed path>
symlinks for thin-row parents} -> runwork/<run>_work/leaves.txt -> `qc.sh <ov>/include runwork/<run>_work/head/oracle.tsv rows...` ->
`VS="head new" HOV=<ov>/include grade_run2.sh <run>` -> `gates.sh <run>` -> tables -> `pkrun_wt.sh <run>` -> `python3 dnafter.py <run>` ->
`REL=<t3 ids> OWNCLAIM="<agent> naming" allgates.sh <run> [prior runs]` -> `MACRO=<m> ppid.sh <HEADERS> <abs out> <rows>` -> RESULTS /
EXPECTED_MOVES -> hand back.

Three traps met this session:
- Run long gates with the Bash tool's background mode; a `( ... ) &` inside a foreground call can outlive it and overlap the next grade.
- **Never regrade includers of engine/CSalOpenAL.h through FABLE_HDR_OVERLAY**: the header includes "CodaEnvironment.h" by same-directory
  lookup, the overlay copy breaks it for TUs that include it directly and cl spins under Wine. Use `sbx.py <root> rebuild/include/engine/X.h=<file>...`
  and `FABLE_ROOT=<root>` (see runs/oal23/evidence/B_ROWS_REGRADE.txt).
- dnafter.py builds on the worktree table: for a stacked run, merge the prior run's x/<run>_descriptive_names_after.tsv by hand before
  trkrun3.sh (else the prior run's moves show as agree_unverified).

Next work, in order:
1. CSalOpenALVoice slots (HELD.tsv lines 1-2). Cheapest closed runs: {0x00C727B0 Stop}, {0x00C72800 SetPlayCursor}, {0x00C72FE0 PlayQueue}
   (SDK-equal), then {0x00C72930 Create}, {0x00C72620 Release}, {0x00C73050 Update}. Each row sits on a row-local stand-in of the voice
   (CAudioSource : CCodaVoice) and of the OpenAL platform (CAudioContext, g_AudioContext 0x0143BDB0). The strict-header rule forces the
   self onto engine/CSalOpenALVoice.h (m_uiVoice +0x58, m_nQueueAdd +0x5C, m_nQueued +0x60); the platform model can stay row-local
   (callee spellings unchanged) unless the g_OpenAL cut (H-NFB13-1, F-NFB28-1) is done first. Macro set that compiles a bare
   CSalOpenALVoice TU: the #define list of runs/oalv_gpc/rows/00c71e00.cpp. Their descriptive_names lines (904-912, style) are replaced by address.
   After they land, the D-NFB27-3 note (stand-in vftables carrying slot names) is void: run oal23 removed the stand-in classes.
2. The CSalOpenAL platform class cut (F-NFB28-1): vftable 0x012B8C18 = ??_7CSalOpenAL@@6B@ (two stand-in bindings, witnesses 0x00C55CD0 /
   0x00C56370; slots 0-3, 6-11 by the SDK order in runs/oal23/evidence/VTABLES.txt). Then 0x012B8D98 / 0x00C56E40 / 0x00C56D60 (F-NFB28-2).
3. Scope 3 of BRIEF_NFB26 (not started): F-NFB25-2 (0x00C330F0 = ??2CCodaObjectBase, no landed row: authoring; 0x00C33110 = ??_VCCodaObjectBase,
   landed stand-in, 6 funclet call sites), the listener-class cut F-NFB24-7, F-NFB24-1. Lead from this session: every TU that uses the
   inline CCodaObjectBase operators in an EH frame shows `??3CCodaObjectBase` ADDR_CONFLICT(EQ) 0x00C33100 on its funclet rows in pk.
4. 0x00C4E1B0 (F-NFB28-4): re-author onto engine/CSalOpenALBuffer.h to drop the last stand-in binding on 0x00C4DE00.
