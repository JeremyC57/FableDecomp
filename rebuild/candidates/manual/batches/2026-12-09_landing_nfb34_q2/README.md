# Landing nfb34_q2 (2026-12-09, account A, agent NFB34)

Three caller ports, selves unchanged (0x00C57AF0 `?IsChunkReady@CVtable_012b8ed4@@UAE_NXZ`, 0x00C57B60 `?QueueChunk@CVtable_012b8ed4@@QAEXXZ`,
0x00C57C90 `?UnqueueBuffer@COpenALVoice@@QAEXXZ`): the rows leave the row-local CAudioContext model and its stand-in
`?GetProcAddress@CAudioContext` binding for g_OpenAL through the existing opt-ins of engine/CSalOpenAL.h (0x00C57B60 on B's QUEUE_CORE_PASS31 +
QUEUE_API_PASS31 path). No header change, no table change, no tracker move.
- 0x00C57C90's `// Leaf:` line is now the full symbol (HEAD strict graded it LEAF_MISMATCH on the truncated one).
- 0x00C57AF0 was not on the brief's list; the agent's compiled census of the 84 landed sources mentioning CAudioContext found it.
- Inherited: stand-in classes CVtable_012b8ed4 / COpenALVoice and their descriptive selves (D-NFB33-1); WARN RELOC_NAME g_OpenAL labelled
  g_AudioContext; D-NFB32-1 stays open (the stand-in table line for 0x00C4D740 keeps witness 0x00C55980).
