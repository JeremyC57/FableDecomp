# NFB36 notes (2026-12-09), account A, GameCODA sound rows; base wt_BEH69 = main b88be74589

## Closed runs (messaged to the coordinator)
- a3d (brief item 1): 0x00C880A0 -> ?CalcParams@CSalOpenAL3DVoice@@QAEXPBVCCoda3DSource@@I@Z (SDK, 378/378 instructions), binder 0x00C72E00.
  Header engine/CSalOpenAL.h + FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST (add-only, default off; ppid 71 same). Remove descriptive_names line 880.
  Ends the last ?GetProcAddress@CAudioContext binding outside the create unit (census: runs/a3d/evidence/CENSUS_GPA.txt).
- sld (brief item 2, F-NFB28-4): 0x00C4E1B0 -> ?SetLocalDesc@CSalOpenALBuffer@@QAEHABU_CBUFFERDESC@@@Z, binder 0x00C3C7A0; 0x00C4DE00's
  KeepShadowCopy spelling -> MakeStereoBuffer; 2 new descriptive lines; moves 00c4e1b0 / 00c4de00 split_unknown -> agree_descriptive.

- cso (brief item 3, leads): 0x00C56E60 -> ??1CSalOutput (pick-any reference form), 0x00C572D0 -> ??_GCSalOutput (thin row on the 0x00C572F0 unit);
  0x00C572F0 / 0x00C5ED90 define the new opt-in FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY (engine/CSalOutputKS.h, add-only, default off; ppid 137 same);
  0x00C573C0 unchanged (regraded). T3_REWRITE of both nf404 lines (drops 0x00C56E60). Messaged.
- ob1 (brief item 4, D-NFB35-5): /Ob1 catalog flag + Flags line on 0x00C56D30 / 0x00C56E40 / 0x00C56D70; all gates pass, pkland 0. Messaged.
- Paused by the owner after ob1 (coordinator 2026-12-09): item 5 not started; resume steps in stage/README.md.
- Coordinator 2026-12-09: a3d (1546a8cd8f) and sld (c65619878c) landed; later runs touching CSalOpenAL.h or 00c880a0 / 00c72e00 / 00c4e1b0 /
  00c4de00 / 00c3c7a0 must be built on the run copies and say "stacked on a3d/sld". cso and ob1 touch none of them.

## Findings
- Manifest writer (setup question): none of the tools copied into $A writes rebuild/manifest/functions.tsv in the worktree. relab.py writes
  x/trk_<label>/functions.tsv (a copy), recheck.py writes into runwork; tools are run with cwd $W only for reads. The 11 appended
  function_partition rows after NFB35's run came from outside the $A tool set. Every run checks `find $W -newer x/W_MARK -type f` (empty each time).
- One stray write outside $A early in the session: $S/nfb36_m.txt (a scratch message file in the scratchpad root, not the worktree or main).
- Main moved during the session: main's engine/CSalOpenAL.h equals runs/a3d/HEADERS byte for byte at 19:53Z (the a3d landing in flight).
- The purity classifier does not follow a retail-asm helper reached through another function (sal_gainToLevel -> sal_round): spelling the
  call graded genuine where HEAD was retail_asm; a3d spells the level math on sal_round.
- cso trials (x/cso_try): thin row on the HEAD ctor TU 0x00C572F0 gives ??_GCSalOutput 31 v 30 with and without /Ob1; /Ob0 matches the leaf but
  emits out-of-line ??0CSalOutput / ??0CCodaObjectBase (breaks the ctor copy); ~CSalOutput declared only in the emitting TU: 0x00C572F0
  SAME, ??_GCSalOutput SAME (30), ??1CSalOutput pick-any reference form SAME (7). The dtor's own TU (CSalOutput::~CSalOutput(){} out of line)
  emits no ??_GCSalOutput at all (the vptr store is dead, so no vtable).
- 0x00C56E60 (retail C7 01 68 58 2B 01 C3) stores ??_7CCodaObjectBase (0x012B5868): ~CSalOutput's own store is dead under the inline base dtor.
- Tooling: a header overlay holding only engine/CSalOutputKS.h does not compile (the header includes KernelStreaming.h / CodaEnvironment.h by bare
  name; MSVC and clang look in the overlay copy's directory). qc / grade used x/csohov (a symlink copy of rebuild/include with the run header);
  after2.sh with the bare HEADERS overlay hung cl.exe to the timeout (allgates 1800 s); x/redo.sh reran the allgates tail with HOVX=emptyhdr in the sandbox.
- Retail placement: ??1CSalOutput 0x00C56E60 sits in the CSalOutputDsReverb block (after ??_GCSalOutputDsReverb 0x00C56E40); ??_GCSalOutput 0x00C572D0 in the
  CSalOutputDs block (after CreateReverbBuffer 0x00C572C0, before ??0CSalOutputDs 0x00C572F0). Retail's ??_G calls ~CSalOutput out of line where the SDK expands it.
- Symlink overlay recipe (x/csohov): mkdir H/engine; link every rebuild/include entry but engine into H; link every engine/* file into H/engine; replace the
  changed header's link with a link to runs/<run>/HEADERS/engine/<file>; pass H as qc's overlay and as HOV to grade_run2.
