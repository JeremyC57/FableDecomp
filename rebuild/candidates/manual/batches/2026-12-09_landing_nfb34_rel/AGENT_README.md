# run rel (agent NFB34, 2026-12-09): CSalOpenALVoice::Release 0x00C72620 off the stand-in platform binder

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; +11 lines v main 1ba66c6999, 0 removed or changed; one new default-off
macro). No table change, no self change, no relabel, no descriptive line, no catalog change, no T3 pull, no tracker move.
**Base:** wt_BEH69 = main 1ba66c6999, no stack. If main's engine/CSalOpenAL.h moves first, re-apply evidence/HEADER_DIFF_v_base.txt to
the new base (one hunk inside the FABLE_RETAIL_CSALOPENAL_SOURCE_STOP block); do not hand-patch around it.

| row | self (unchanged) | change |
|---|---|---|
| 0x00C72620 | `?Release@CSalOpenALVoice@@UAEXXZ` | caller port: the 115-line row-local `struct CAudioContext` model is gone; the body calls the header inlines GetSourceI, SourceStop, SourceI, IsSuspended, Suspend, DeleteSources, Resume on `CSalOpenAL& context = g_OpenAL` |

## Header (add-only, default off, one macro: RN-NFB31-2)
`FABLE_RETAIL_CSALOPENAL_SOURCESTOP_INLINE` (needs FABLE_RETAIL_CSALOPENAL_SOURCE_STOP): the SDK header's inline body of SourceStop
for the TU that expands it; without it SourceStop stays the declaration NFB32 added (row 0x00C57640 defines the out-of-line copy).
Same form as SOURCEPLAY_INLINE / DELETESOURCES_INLINE / GENSOURCES_INLINE. The private Suspend / Resume / IsSuspended are reached
through the existing `friend class CSalOpenALVoice;` line of FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API (run buf); no new friend line.
Proof: logs/ppid.txt (65 includers same), evidence/B_ROWS_REGRADE.txt (61 row includers PASS).

## Not clean / inferred
- The reference local (`CSalOpenAL& context = g_OpenAL;`) is kept from the landed row because it gives retail's registers; whether
  retail's source had it is not known.
- The row defines BUFFER_ERROR_API only for the friend line (and thereby m_nRefCount, class size 0x1B8 under the macro; RN-NFB33-3).
- D-NFB32-1 stays open (stand-in table line for 0x00C4D740, witness 0x00C55980). Test unchanged (HEAD standalone test).
## Gates
evidence/GATES.txt.
