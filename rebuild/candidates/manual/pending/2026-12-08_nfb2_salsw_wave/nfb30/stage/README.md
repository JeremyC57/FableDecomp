# NFB30 stage: resume steps

Nothing is half-built. runs/calc and runs/pause are landed; runs/play is closed and land-ready (if it has not landed when you start,
do not stack on it without saying so). The stage holds no pending header: the newest engine/CSalOpenAL.h is runs/play/HEADERS (main +
46 lines). Environment: `export S=<scratchpad>; source $S/wine/env.sh; A=$S/w23/agentNFB30` (tools in $A/tools point at agentNFB30 and
wt_BEH69: repoint both; lcall.sh carries `--claim NFB30`). SDK objects: $A/x/sdk (re-extract from
$S/sdk/gamecoda/tree/CODA/lib/Win32/CODAApi.lib if the dir is gone; sdkcmp2.py / sdkrel.py default to it). wt_BEH69 was at 3174c50683,
behind main by my landed runs: ask for a fresh worktree first.

Order per run (what calc / pause / play used): `mkrun.sh <run> <addrs>` -> rows/<addr>.cpp -> runwork/<run>_work/leaves.txt ->
`qc.sh <HEADERS dir or x/emptyhdr> runwork/<run>_work/head/oracle.tsv rows...` (SAME) -> `VS="head new" grade_run2.sh <run>` (HOV defaults
to the run's HEADERS) -> tables by hand (RESULTS / SELF_SYMBOLS / TABLE_CHANGES / relabel / DESCRIPTIVE_NAMES / EXPECTED_MOVES + the three
empty ones) -> `gates.sh <run>` -> `pkrun_wt.sh <run> [extra addrs]` -> `dnafter.py <run>` -> `OWNCLAIM="<agent> naming" allgates.sh <run>
[prior runs]` (background mode) -> with a header: `MACRO=<m> ppid.sh $A/runs/<run>/HEADERS <abs out> $A/runs/<run>/rows` and
`breg.sh <run> <landed includer addrs>` (sandbox root, no overlay) -> README / GATES -> hand back. x/play_chain.sh is the whole chain as
one script. Delete x/trk_* x/after_* x/wit_* lc after each pass (allgates leaves about 300 MB).

Traps (NFB28's and NFB29's still hold), plus:
- A row may not bind one address under two spellings (RELOC_IDENTITY): port each platform caller whole (F-NFB30-2).
- Rows graded through the HEADERS overlay must not include engine/CSalOpenAL.h directly (cl spins; after2.sh uses the overlay):
  include engine/CSalOpenALVoice.h with ENVELOPE_PASS29 + CALCPARAMS_PASS31 + CODA_OPENAL_BUFFER_PASS26 + CCODACONTEXT_PROCESS.
  If cl spins, kill only your own cl.exe / vland.py, never the wineserver.
- The header chain declares the Win32 GetProcAddress: drop a row's own `extern "C" GetProcAddress(void*, ...)`.
- A stacked run goes stale when its base lands: refresh orig/ and head/payload.json from the new HEAD (fresh worktree).
- SOURCE_INLINES is laid out only where B's QUEUE_API_PASS31 is off.

Next work, in order:
1. Plan the platform cut by caller (F-NFB30-2). Build the table {caller row -> platform members it binds (reloc_bindings witnesses +
   row-local inlines)} for the 21 witnesses of the CAudioContext lines, then pick sets that close: a set of callers plus every
   out-of-line member only they bind. Name leads: stage/evidence/SDK_PLATFORM_NAME_LEADS.tsv (bounded compare of each landed
   CAudioContext_* row against all 62 SDK CSalOpenAL members; one symbol in column 4 = SDK-identical; several = shape-identical siblings,
   tell them apart by the string the row pushes; `-` = body differs or no SDK member). Check every row for B ownership first (not done
   beyond the rows of my three runs).
2. Cheapest next sets (not started; bodies compared only as far as the leads file says): {0x00C575A0 GetSourceI, 0x00C725B0
   SourceRewind, 0x00C576E0 SourceUnqueueBuffers} are self-only respells if no landed row binds their stand-in spelling (check
   reloc_bindings; the header already carries the inlines: the self row needs an out-of-line switch like SOURCEPLAY_INLINE's);
   {0x00C4D960 GetError, 0x00C4DBE0 CheckError, 0x00C57690 SourceQueueBuffers + callers 0x00C72C40, 0x00C4E1B0} (closes the platform
   part of D-NFB30-2 and overlaps scope item 0x00C4E1B0; B's header has GetError / CheckError inline and SourceQueueBuffers declared).
3. The vftable 0x012B8C18 = ??_7CSalOpenAL@@6B@ with ctor 0x00C55CD0 / dtor 0x00C56370 and slots 0-3, 6-11 (bases:
   nfb29/stage/evidence/SDKCMP_platform_and_callees.txt corrected by stage/evidence/SDKCMP_platform_slots_bounded.txt: SetCaps is
   SDK-identical). The class needs its virtuals declared on B's header (slots 6..11 are not declared; add-only opt-in).
4. 0x012B8D98 / 0x00C56E40 / 0x00C56D60 (F-NFB29-4: probably CSalOpenALReverb; compare the SDK table and ctor first).
5. 0x00C4E1B0 (F-NFB28-4), then scope 3 of BRIEF_NFB26 (NFB28 stage/README.md step 3).

## Late update (2026-12-09 13:55)
- Run play is on main: at 13:53 main's four row sources (0x00C575F0, 0x00C57D80, 0x00C72800, 0x00C73050) became byte-identical to runs/play/rows/ and main's engine/CSalOpenAL.h is identical to runs/play/HEADERS/engine/CSalOpenAL.h. I ran no git, so I did not see the commit or batch name.
- stage/evidence/SDK_PLATFORM_NAME_LEADS.tsv is complete (52 rows + header). It lists shape classes, not names: relocations and displacements are masked, so Play/Pause/Stop, the Sourcei/GetSourcei/Sourcef/Sourcefv group and Queue/Unqueue each list every sibling. The discriminator for each remaining row is the function-pointer slot offset tied to the loader's al* string at 0x00C4D740. Only 0x00C73380 (EAX3SetSource) has a single candidate; 0x00C57730 has none.
