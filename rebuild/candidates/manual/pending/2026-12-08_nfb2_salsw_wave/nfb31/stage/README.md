# NFB31 stage: resume steps

Nothing is half-built. Runs ool3, src3, lst3, eaxa, eaxb are on main (checked against the main checkout's files). Run alc2 is closed
and land-ready on exactly that state (HEADERS = main's engine/CSalOpenAL.h + 18 lines). The worktree wt_BEH69 is still at af5aa756af,
behind main by those five landings: ask for a fresh worktree before building anything (mkrun / recheck read the worktree).

Environment: `export S=<scratchpad>; source $S/wine/env.sh; export W=$S/w23/wt_BEH69; A=$S/w23/agentNFB31` (tools in $A/tools point at
agentNFB31 and wt_BEH69: repoint both; lcall.sh carries `--claim NFB31`; rdis.py / callers.py / sdkcmp2.py need FABLE_EXE, i.e. the env
sourced, and own.py needs W exported). SDK objects: $A/x/sdk. No git: land_check runs through shim/git (file answers only).

Order per run (what all six used): `tools/mkrun.sh <run> <addrs>` -> HEADERS/engine/CSalOpenAL.h (copy the newest, add the opt-in) ->
rows/<addr>.cpp -> runwork/<run>_work/leaves.txt -> `tools/qc.sh $A/runs/<run>/HEADERS runwork/<run>_work/head/oracle.tsv rows...` (SAME)
-> tables (RESULTS / SELF_SYMBOLS / relabel / DESCRIPTIVE_NAMES + the five header-only ones; HAND_TABLE_CHANGES `rewitness` lines with
witness `old -> new`) -> `VS="head new" tools/grade_run2.sh <run>` -> `x/chain.sh <run> <macro> [prior runs in order]` (gates, pk,
dnafter with the stack, allgates, ppid, includer regrade in a sandbox root; it deletes its sandboxes) -> README / evidence/GATES.txt ->
hand back. Run the chain in the background and poll its log (about 6 minutes for 3 rows).

Traps (NFB28 / 29 / 30's still hold), plus:
- tools/ownchk.sh was vacuous on the acctB leg until this session (F-NFB31-2): use this copy. Positive control: 0x00C4DE00 -> ACCTB.
- tools/dnafter.py must get the prior runs of a stack (chain.sh passes them) or the tracker sim shows false moves (F-NFB31-3).
- The opt-ins are laid out on ONE macro path: PASS26 + CALCPARAMS_PASS31 + ENVELOPE_PASS29 + CCODACONTEXT_PROCESS on; PLAYQUEUE_PASS31,
  QUEUE_API_PASS31, DIMENSION_PARAMS_PASS31 off (F-NFB31-5). A member B defines inline needs a `<MEMBER>_OUTOFLINE` wrap of B's lines
  (runs eaxa / eaxb show the form; RN-NFB31-1).
- A row that is the table witness of a line it stops emitting: census the landed sources, then `rewitness` to an unported row and prove
  the new witness by compiling its landed source (runs/eaxa/evidence/REWITNESS_CHECK.txt).

Next work, in order (stage/evidence/PLATFORM_CALLER_TABLE.txt is the caller table; nfb30's SDK_PLATFORM_NAME_LEADS.tsv the shape classes):
1. Cheap sets. (a) {0x00C57640 SourceStop ("alSourceStop", slot +0x7C) + its only caller 0x00C579C0}: 2 rows; 0x00C579C0 also expands
   three resolver inlines (find which from the strings it pushes) and must move whole. (b) 0x00C4D740 self -> ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z
   (SDK-identical 78 bytes; B's header declares it and defines it inline only under DIMENSION_PARAMS_PASS31; the stand-in table line
   stays for the unported callers). (c) 0x00C574B0 GenSources / 0x00C4D870 GenBuffers are NOT self-only: caller 0x00C57800.
2. 0x00C56060 SetCaps (F-NFB31-6): `tools/sdkrel.py` on the SDK COMDAT for the names of the six globals, then a one-row run (virtual;
   FABLE_RETAIL_CSALOPENAL_CREATE_VOICE declares it). The other no-caller virtual slots 0x00C55D70 SetHeadroom (SDK-identical 40 bytes),
   0x00C55F60 / 0x00C564F0 (virtual EAXGet / EAXSet: same shape, tell them apart by the string) need slots 7-9 declared on the class:
   an add-only opt-in that appends the virtuals after Create3DVoice in SDK order (slot 6 CreateReverb, 7 SetHeadroom, 8 EAXSet, 9 EAXGet,
   10 ProcessStart, 11 ProcessEnd; check the order against retail vftable 0x012B8C18: 6 0x00C55F00, 7 0x00C55D70, 8 0x00C564F0,
   9 0x00C55F60, 10 0x00C55FE0, 11 0x00C56020).
3. The buffer / error unit (HELD.tsv): about 17 rows that cannot be cut below the GetError / CheckError tie. B's 0x00C4DE00 already
   calls the header inline CheckError and needs no change. Say in the hand-back that the caller graph does not allow 4-row runs.
4. The create / release unit and the vftable (scope item 2): wait for RN-NFB31-3 (0x00C4D9B0). Members: 0x00C55980 CheckDLL, 0x00C559C0,
   0x00C55AA0 OpenDevice, 0x00C55B00 CreateAndMakeContext, 0x00C55B70 Reset, 0x00C55C80, 0x00C55DA0, 0x00C561F0 IsExtensionPresent,
   0x00C56290 CloseDevice, 0x00C562F0 IsCreativeHW, 0x00C568F0 InitializeParameters, 0x00C565F0, 0x00C56A40 (slot 1, SDK Create),
   0x00C56420, 0x00C56490 (slot 2, SDK Release), 0x00C565D0 (slot 0), ctor 0x00C55CD0, dtor 0x00C56370, 0x00C57460.
5. 0x012B8D98 / 0x00C56E40 / 0x00C56D60 (ends D-NFB31-1 through 0x00C56D70), then scope 3 of BRIEF_NFB26.
