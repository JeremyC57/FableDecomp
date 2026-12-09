# NFB34 stage: resume steps

Environment as nfb33/stage/README.md, with A=$S/w23/agentNFB34 (export S and W=$S/w23/wt_BEH69 before `source $S/wine/env.sh`).
tools/ are NFB33's repointed (agentNFB34, --claim NFB34); x/sdk (115 Release objects) and x/sdkdbg (Debug SalOpenAL* and SalOutput*
objects, CodeView) are copied / extracted here. New: x/seq.sh `<run>:<macro|->`... = grade_run2 + x/chain.sh per run, one at a time,
deletes the sandboxes after each (run it with nohup in the background and poll x/seq.done; one seq at a time).
Per run: tools/mkrun.sh -> rows/ -> runwork/<run>_work/leaves.txt -> tools/qc.sh -> the nine tsv files -> x/seq.sh -> README + GATES.

State: base wt_BEH69 = main 1ba66c6999. Five runs closed, gated and handed back by message: d70, q2, rvb, rel, ip (NOTES.md table).
d70 and q2 are landed on main (batches 2026-12-09_landing_nfb34_d70 / _q2; main's rows byte-equal to mine); rvb, rel, ip were not when I stopped. They are independent (no stack); only rel carries a header (evidence/HEADER_DIFF_v_base.txt is its
add: re-apply to the new base if engine/CSalOpenAL.h moves on main first, do not hand-patch). Main moved during the build (def76_dm /
def76_wm, renderer); ask for a fresh worktree before building anything new. No sandbox is left; nothing is half-built.

## Next work, in order
### A. 0x00C880A0 (the last compiled binder of ?GetProcAddress@CAudioContext outside the create unit)
CAudioSource::ApplyHardware, 229 lines, float-heavy; its row-local CAudioContext defines GetProcAddress / EAXSet / Sourcef / Sourcefv /
GetError inline. Header members exist on B's paths (EAXSet default inline; SourceF + SourceFv inline need PLAYQUEUE_PASS31 +
DIMENSION_PARAMS_PASS31, which also give EAX3SetSource and m_fHeadroomGain = its `MasterGain`?: check the offset). It is the table
witness of ?SAL_EAX30_BufferProperties@@3U_GUID@@B (keeps emitting it) and one of three binders of ?g_AudioContext@@3UCAudioContext@@A.
Stop rule: two source forms, then hold with the diff.
### B. DS output class cut (scope 2). Landing waits on the coordinator's reading of B's answer to RN-NFB33-4; RN-NFB34-2 open.
Evidence: nfb33 DS_OUTPUT_CLASS_LEADS.tsv (row -> SDK map) + here stage/evidence/DS_CUT_CALLERS.txt, DS_CUT_OWNERSHIP.txt (all 18 clean
of UNMATCHED / B pool / acctB on worktree and main; T3 holds nf372 on 0x00C56D30, nf404 on 0x00C572C0, rename2 on 0x00C3EC80),
SDK_CSALOUTPUT_DS_MEMBERS.txt (SDK CodeView), DS_LAYOUT_DIFFS.txt (retail member order).
Header engine/CSalOutputDs.h (new file; include "engine/CSalOutputKS.h" unchanged, define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
in the rows so CSalOutput has the retail slot 4; engine/CSalOutputNull.h is the sibling pattern):
  class CSalOutputDs : public CSalOutput { ctor; virtual dtor; Create(const GUID*, HWND, bool); Release(); CreateBuffer(unsigned, unsigned);
  ReleaseBuffer(); FrameIsReady(); FrameLock(); FrameUnlock(void*); GetMinBufferSamples() const; protected: bool CreateDSBuffer(
  IDirectSoundBuffer*&, int, unsigned, bool); IDirectSoundBuffer* m_pDsBuffer (+4); IDirectSound* m_pDs (+8); unsigned m_outputOffset
  (+0xC), m_outputBufferSize (+0x10), m_outputFrameSize (+0x14); }  (size 24; retail member order, F-NFB34-3)
  class CSalOutputDsReverb : public CSalOutputDs { ctor; virtual dtor; virtual bool CreateReverbBuffer(unsigned int); } (retail overrides
  slot 4, not CreateBuffer as the SDK does).
  0x00C572C0 is the base body CSalOutput::CreateReverbBuffer (B's descriptive slot name; slot 4 of 0x012B8DF8 and of 0x012B8ED4).
Closed cuts the caller graph allows (each at most 8 rows):
  1. the seven callerless SDK-identical slots: 0x00C56F70 Create, 0x00C57010 Release, 0x00C57040 ReleaseBuffer, 0x00C57070 FrameIsReady,
     0x00C570D0 FrameLock, 0x00C57110 FrameUnlock, 0x00C56D50 GetMinBufferSamples (self respells; check each stand-in self's table
     lines and binders first: 0x00C56D50 is ?Get@T@@QAEHXZ, a shared stand-in spelling).
  2. 0x00C57140 CreateDSBuffer + its two callers 0x00C57380 CreateBuffer and 0x00C56D70 CreateReverbBuffer (touches d70's row again:
     stack on d70).
  3. ctors / dtors / vftables: 0x00C572F0, 0x00C57310, 0x00C573C0, 0x00C56D30, 0x00C56D60, 0x00C56E40, 0x00C572C0 + caller 0x00C3EC80
     (8 rows; T3 pulls nf372, nf404, rename2; table lines ??_7CDisplayManager / ??_7CGroupA_00c3ec80 -> 012b8df8, ??_7CVtable_012b8d98
     -> 012b8d98, ??1CVtable_012b8df8 -> 00c57310 retire). 0x00C572C0 is also slot 4 of 0x012B8ED4: its vftable rows (0x00C57780,
     0x00C577B0, 0x00C57410) bind slots by address only, check with the witness stage.
  Name-collision check on a fresh worktree first: the cut's stand-ins include the self ??1CDisplayManager@@QAE@XZ (0x00C57310) and the table
  line ??_7CDisplayManager@@6B@ -> 012b8df8, and main's def76_dm landing is respelling display-manager symbols (g_pDisplayManager lines moved).
  0x012B8ED4 needs a descriptive class name in SDK style (the brief; e.g. CSalOutputOpenAL) with a DESCRIPTIVE_NAMES line: its own cut.
### C. 0x00C4E1B0 onto engine/CSalOpenALBuffer.h (F-NFB28-4), then scope 3 of BRIEF_NFB26: as nfb33/stage/README.md sections B / C.
### D. create / release / vftable unit: not mine until B answers (nfb32/stage/README.md section A, nfb33 SDK_SLOT_MEMBERS.tsv).

## Traps found this session (besides NFB33's)
- qc reads flags only from a `// Flags:` source line: a catalog-flag row (0x00C71CF0, /EHsc) needs a temporary copy with the line.
- A caller port can end the row's witness role for a stand-in data line: `awk -F'\t' '$3=="<addr>"' reloc_bindings.tsv` first (F-NFB34-8).
- engine/CSalOpenALVoice.h pulls engine/CSalOpenAL.h only with ENVELOPE_PASS29 + CALCPARAMS_PASS31; PLAYQUEUE_PASS31 also needs
  QUEUE_CORE_PASS31 and `#include "engine/CCodaSource.h"` before it.
- census2.py wants paths relative to rebuild/src/compiled and absolute list / symbol file paths (it chdirs to $W).
- A funclet row (0x0121xxxx) #includes its parent: regrade it in the after sandbox when the parent changes (runs/rvb/evidence).
- The inline body of SourceQueueBuffers exists only on B's QUEUE_API_PASS31 path, which does not combine with SOURCE_INLINES.
