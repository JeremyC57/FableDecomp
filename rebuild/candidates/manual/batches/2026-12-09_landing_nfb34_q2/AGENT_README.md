# run q2 (agent NFB34, 2026-12-09): three streaming-output rows off the stand-in platform binder (0x00C57AF0, 0x00C57B60, 0x00C57C90)

**Needs at landing:** nothing but the three row sources (and the self_symbols leaf_given of 0x00C57C90, now the full symbol). No header,
no table change, no relabel, no descriptive line, no catalog change, no T3 pull, no tracker move.
**Base:** wt_BEH69 = main 1ba66c6999, no stack. Main moved by two def76 landings while this was built (evidence/BASE_CHECK.txt).

| row | self (unchanged) | change |
|---|---|---|
| 0x00C57AF0 | `?IsChunkReady@CVtable_012b8ed4@@UAE_NXZ` | caller port: `g_OpenAL.GetSourceI` (header inline, expanded) |
| 0x00C57B60 | `?QueueChunk@CVtable_012b8ed4@@QAEXXZ` | caller port: `GetError`, `BufferData`, `SourceQueueBuffers` (header inlines, expanded) |
| 0x00C57C90 | `?UnqueueBuffer@COpenALVoice@@QAEXXZ` | caller port: `GetError`, `SourceUnqueueBuffers` (header inlines, expanded); full `// Leaf:` line |

The row-local `struct CAudioContext` / `g_AudioContext` model is gone from the three rows; they reach the platform object through
engine/CSalOpenAL.h (B's header, via engine/CSalOpenALVoice.h, RN-NFB30-1) on existing opt-ins only:
0x00C57AF0 / 0x00C57C90 on SOURCE_PLAY_PAUSE + SOURCE_INLINES (the path of landed 0x00C57D80); 0x00C57B60 on B's
QUEUE_CORE_PASS31 + QUEUE_API_PASS31 (the only path with an inline SourceQueueBuffers body; it does not combine with SOURCE_INLINES,
and the row needs nothing from that branch). 0x00C57AF0 was not in the brief's list: the compiled census found it binding the same
stand-in (evidence/GPA_STANDIN_CENSUS_compiled.txt) and it is the same class as 0x00C57B60.

## Not clean / inferred
- The rows keep their stand-in classes (CVtable_012b8ed4, COpenALVoice: two names for one retail class, vftable 0x012B8ED4) and their
  descriptive selves: the streaming-output class cut is not done (D-NFB33-1 carried).
- D-NFB32-1 stays open: `?GetProcAddress@CAudioContext@@QAEPAXPBD@Z` -> 0x00C4D740 stays tabled (witness 0x00C55980, create unit).
- Tests are the HEAD standalone tests, unchanged (they spell their own local CAudioContext): D-NFB31-2 form.
- The buffer-name / source fields went from unsigned long to unsigned int to match the header's parameter types (same bytes; a
  type choice, not evidence).
## Gates
evidence/GATES.txt.
