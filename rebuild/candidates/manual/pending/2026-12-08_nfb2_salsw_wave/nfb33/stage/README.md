# NFB33 stage: resume steps

Environment as agentNFB32/stage/README.md, with A=$S/w23/agentNFB33 (export S and W=$S/w23/wt_BEH69 before `source $S/wine/env.sh`).
tools/ are NFB32's repointed (agentNFB33, --claim NFB33). New: tools/arx.py (MS archive extractor; x/sdk = 115 Release objects,
x/sdkdbg = Debug SalOpenAL objects with CodeView), tools/hreg.sh <out> <addr...> (read-only HEAD regrade; KEEP=1 keeps x/hreg_work),
x/mkhdr_buf.py (rebuilds run buf's header from a base header). x/chain.sh <run> <macro|-> runs the gate chain (one at a time).
Export S before any background job that runs dnafter.py (it reads os.environ['S']).

State: base wt_BEH69 = main b9e95269d1. One run, runs/buf (17 rows), closed, gated and handed back; not landed when I stopped.
Main moved during the build (def75 renderer landings); if engine/CSalOpenAL.h moves on main before buf lands, rebuild HEADERS with
runs/buf/evidence/mkhdr_buf.py from the new base, do not hand-patch. Ask for a fresh worktree before building anything new.
No sandbox is left; nothing is half-built.

## Next work, in order
### A. DS output class cut (scope item 4; ends D-NFB31-1 through 0x00C56D70). Needs RN-NFB33-4.
stage/evidence/DS_OUTPUT_CLASS_LEADS.tsv is the row -> SDK map (17 rows), DS_OUTPUT_SDK_BOUNDED.txt the figures.
Steps: (1) tools/callers.py + ownchk on each of the 17 rows (not done); (2) new header engine/CSalOutputDs.h: class CSalOutputDs :
CSalOutput (B's engine/CSalOutputKS.h declares CSalOutput with the retail-only slot 4 under FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23;
siblings engine/CSalOutputMM.h / CSalOutputNull.h are the pattern), CSalOutputDsReverb : CSalOutputDs; member layout from the SDK Debug
library's CodeView (extract SalOutputDs*.obj from CODAApiDbg.lib with tools/arx.py; I extracted only SalOpenAL*.obj); (3) T3_PULL
lines for nf372 (0x00C56D30) and nf404 (0x00C572C0); (4) table lines: ??_7CDisplayManager / ??_7CGroupA_00c3ec80 -> 012b8df8,
??_7CVtable_012b8d98 -> 012b8d98, ??1CVtable_012b8df8 -> 00c57310. Smallest closed cut is probably the whole class pair (ctor / dtor
emit the vftables); check with the caller census whether the `=` leaf slots can go first as respell-only runs.
### B. 0x00C4E1B0 onto engine/CSalOpenALBuffer.h (F-NFB28-4). Stacks on run buf (its row source changes there): wait for buf to land.
Its WARN at HEAD: KeepShadowCopy labelled CSalOpenALBuffer::MakeStereoBuffer; PAIRS other_spelling ?Create@CAudioSoundBuffer v 0x00C4DC40's self.
### C. scope 3 of BRIEF_NFB26: not started.
### D. create / release / vftable unit: not mine until B answers; agentNFB32/stage/README.md section A + SDK_SLOT_MEMBERS.tsv.

## Traps found this session
- ownchk hits on 0x00C72C40 / 0x00C72A40 are mentions (F-NFB33-8).
- qc cannot read jump-table rows (F-NFB33-4).
- Run the witness stage before finalising TABLE_CHANGES (F-NFB33-5).
- Enumerators AL_FORMAT_STEREO8 / 16 are defined in engine/CodaPCM.h: a row that includes it must not redefine them.
- sdkcmp needs objects re-extracted here (agentNFB31's x/sdk is gone).
