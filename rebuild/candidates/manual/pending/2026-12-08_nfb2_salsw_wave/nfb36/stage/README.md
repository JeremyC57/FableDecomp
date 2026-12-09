# NFB36 resume steps (paused by the owner 2026-12-09 after run ob1)

## State
- Landed: a3d (1546a8cd8f), sld (c65619878c). Handed back, land-ready: cso (needs its T3_REWRITE applied first; coordinator landing it), ob1 (catalog flags only).
- Not started: brief item 5 (the OpenAL create / release / vftable unit), the 0x00C56EC0 respell, the 0x012B8ED4 class cut (DEBT D-NFB36-3 / -4).

## Environment
S=<scratchpad>; `source $S/wine/env.sh` (sets FABLE_EXE; it also sets FABLE_ROOT to the main checkout -- override FABLE_ROOT=$W for census2).
A=$S/w23/agentNFB36 (tools/, x/seq.sh, x/chain.sh, x/redo.sh); W=a read-only worktree. No git. Write only in the agent dir. The worktree wt_BEH69 is at
b88be74589 and LACKS a3d / sld: any run touching engine/CSalOpenAL.h, 0x00C880A0, 0x00C72E00, 0x00C4E1B0, 0x00C4DE00 or 0x00C3C7A0 must be built on the
run copies (runs/a3d/HEADERS/engine/CSalOpenAL.h, runs/a3d|sld/rows) and say "stacked on a3d/sld" -- or ask for a worktree at main HEAD.

## Per-run recipe (as used for a3d / sld / cso / ob1)
1. `bash tools/mkrun.sh <run> <addr...>` (rows.txt, head/payload.json, orig/, runwork oracle). `touch x/W_MARK`.
2. Rows in runs/<run>/rows/<addr>.cpp with `// Leaf:` and `// Flags:` (flags only on that line). runwork/<run>_work/leaves.txt (`addr leaf`).
3. Header changes: copy the worktree header into runs/<run>/HEADERS/engine/, add an add-only default-off `FABLE_RETAIL_<CLASS>_...` block. If the header
   includes siblings by bare name (CSalOutputKS.h does; CSalOpenAL.h check), build a symlink overlay tree (see NOTES: x/csohov recipe) and pass it as HOV.
4. `bash tools/qc.sh <overlay> runwork/<run>_work/head/oracle.tsv rows/*.cpp` until SAME (two source forms at most, then hold with the diff).
5. Table files (TABLE_CHANGES, SELF_SYMBOLS, relabel, DESCRIPTIVE_NAMES, CATALOG_CHANGES, T3_PULL / T3_REWRITE, RESULTS), `bash tools/basecheck.sh <run> <relpaths>`.
6. `HOV=<overlay> bash x/seq.sh <run>:<MACRO|NONE>` in the background (until-loop on SEQ_DONE in x/seq.done). If allgates times out (after2 with a bare
   HEADERS overlay), run `bash x/redo.sh <run>` (after sandbox with the sandbox include tree, purity, passchk, land_check, pkland).
7. Read evidence; compact logs/ppid.txt to non-same lines + a count; tools/own2.sh <addrs> > evidence/OWNERSHIP.txt; write GATES.txt, README.md,
   EXPECTED_MOVES.tsv (from TRACKER_MOVES.txt); `find $W -newer x/W_MARK -type f` empty; message the coordinator.

## Item 5 (the OpenAL create unit) -- where to start
- Layout source: NFB33's SDK_SLOT_MEMBERS.tsv (all 68 CSalOpenAL data members from the SDK CodeView):
  $W/rebuild/candidates/manual/pending/2026-12-08_nfb2_salsw_wave/nfb33/stage/evidence/SDK_SLOT_MEMBERS.tsv. The open rulings it waited on: RN-NFB31-2,
  RN-NFB32-4 / -5 (B's layout); B stopped, so A decides; changes to engine/CSalOpenAL.h add-only, default-off macros, ppid over every includer (71 at b88be74589,
  68 by the coordinator's own count after a3d).
- Rows still binding the row-local CAudioContext model (runs/a3d/evidence/CENSUS_GPA.txt): ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z from 00c561f0,
  00c55980, 00c562f0, 00c4d9b0, 00c568f0; ?g_AudioContext@@3UCAudioContext@@A from 00c56a40, 00c3ec30, 00c4d9b0, 00c57460. These move to g_OpenAL /
  CSalOpenAL::GetALProcAddress (the SDK private loader the landed rows already use) and end F-NFB36-1 (0x0143BDB0 two spellings).
- 0x00C4DC40 (Create, self ?Create@CAudioBuffer@@QAEJPBUSAudioBufferDesc@@@Z; 4 spellings) is SDK ?Create@CSalOpenALBuffer@@QAEHABU_CBUFFERDESC@@@Z
  (declared in engine/CSalOpenALBuffer.h); respell its binders 00c4e1b0 (row-local binder struct, D-NFB36-2), 00c3c6b0, 00c3c750.
- Recount the unit (about 23 rows) from the brief's list against main before starting; census with tools/census2.py (absolute paths for list / syms files).
