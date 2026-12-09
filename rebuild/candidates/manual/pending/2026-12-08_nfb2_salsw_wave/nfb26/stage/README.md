# NFB26 stage: resume steps

State: run u1 is land-ready and reported. Everything below needs u1 landed first (ask the coordinator to move the
worktree, between builds). stage/HEADERS/engine holds the u1 header set (same files as runs/u1/HEADERS, less CSalSwVoice.h,
which is only in the run).

## U2 (not started)
1. `source $S/wine/env.sh`; `bash tools/mkrun.sh u2 00c5b1a0 00c3f600 00c3f760 00c555e0 00c6b9a0` (add funclets and
   ??_G/??_E thunks the closure pulls in; use `python3 tools/vtdump.py <vt> <n>` and `bash tools/ownchk.sh <addr>...` first).
2. 0x00C5B1A0 -> `??0CSalSwBaseVoice@@QAE@XZ`: drop the stand-in `class CSoftwareVoice : CSalBaseVoice` (F-NFB26-1) and use
   engine/CSalSwBaseVoice.h with the staged opt-ins in agentNFB25/stage/HEADERS (CSalSwBaseVoice.h, CSalSwFilter.h). Prove ppid.
3. 0x00C3F600 / 0x00C3F640: CSalSwVoice ctor side; 0x00C3F760, 0x00C6B9A0: read retail first, not looked at by NFB26.
4. 2D table: slots 25 / 26 (0x00C5CDC0, 0x00C5CA00) are unnamed; 0x00C3F6B0 unlooked (F-NFB26-5).
5. 3D: ctor 0x00C555E0; respell slot 24 0x00C54F30 `?MixBlock@CAudioSource` -> `?Mix@CSalSw3DVoice` after an SDK compare
   (F-NFB26-2); that moves 0x012B8AE0 from split_unknown to agree.
6. T3_PULL nf370 / nf334 per R-NFB25-4 go in u2's T3_PULL.tsv.
7. Gates: `bash tools/qc.sh u2`, `VS=new HOV=<overlay> bash tools/grade_run2.sh u2`, `bash tools/gates.sh u2`,
   `REL=<t3 ids> OWNCLAIM="NFB26 naming" bash tools/allgates.sh u2`, `MACRO=<each new macro> bash tools/ppid.sh`.
   Thin rows need an overlay with src/compiled symlinks (see how x/ov_u1 was built in runs/u1/README.md) and a /EHsc
   CATALOG_CHANGES line.

## Held behind a ruling
- Forwarders 0x00C564B0, 0x00C56850, 0x00C568E0 (jmp ??1CSalBaseVoice) and 0x00C3F630 (jmp ??1CSalSwBaseVoice): R-NFB26-2.
- `??_7C3DAnimationUtil@@6B@ -> 012bee40` table line: needs the real class of 0x00C72600 (F-NFB26-1).

## Not started
- Scope 3: F-NFB25-2, the listener cut, F-NFB24-1.
