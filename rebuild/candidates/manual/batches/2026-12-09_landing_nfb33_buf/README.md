# Landing nfb33_buf (2026-12-09, account A, agent NFB33)

The buffer / error unit of the CSalOpenAL platform class cut: 17 rows in one run (the GetError / CheckError tie allows no smaller closed cut).
Eleven self respells from the stand-in `CAudioContext` onto `CSalOpenAL`:
0x00C4D960 GetError, 0x00C4DBE0 CheckError, 0x00C4D870 GenBuffers, 0x00C4D8C0 DeleteBuffers, 0x00C4D910 BufferData, 0x00C57550 SourceI,
0x00C574B0 GenSources, 0x00C57690 SourceQueueBuffers (all basis `one-source:gamecoda-sdk`), 0x00C4D790 Suspend, 0x00C4D7D0 Resume,
0x00C57730 GetEnumValue. Six caller ports, selves unchanged: 0x00C4DC40, 0x00C4E1B0, 0x00C57800, 0x00C72930, 0x00C72A40, 0x00C72C40
(row-local CAudioContext / g_AudioContext models gone; g_OpenAL through engine/CSalOpenAL.h).
- Rulings (coordinator): RN-NFB33-1 accepted: Suspend / Resume are the SDK body plus one store (16 of 17 instructions), basis
  `one-source:gamecoda-sdk (SDK 2.10 fork; body differs)`; B's header already names these inlines so. RN-NFB33-2 accepted: GetEnumValue is NOT
  an SDK name (retail-only slot +0xEC, loader string alGetEnumValue); name and signature are a best guess in the SDK's style, basis `style`.
  RN-NFB33-3 accepted until B answers: the friend line for the stand-in class CAudioBuffer and m_nRefCount +0x1B4 (class grows to 0x1B8)
  exist only under the new macro.
- Header: engine/CSalOpenAL.h (B's), +95 lines, none removed or changed, ten default-off macros: eight
  `FABLE_RETAIL_CSALOPENAL_{GETERROR,CHECKERROR,GENBUFFERS,DELETEBUFFERS,BUFFERDATA,SOURCEI,SUSPEND,RESUME}_OUTOFLINE` (each wraps an inline B
  wrote, B's lines unchanged in `#else`), `FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API` and `FABLE_RETAIL_CSALOPENAL_GENSOURCES_INLINE`. PPID.txt.
- Table: 11 stand-in lines deleted, 11 added (plus the adds the witness stage derived); one rewitness (`?GetProcAddress@CAudioContext` ->
  0x00C4D740, witness 0x00C4D960 -> 0x00C55980, proven by compile). No tracker move.
- Ownership: B's batch acctB_b12b16 mentions 0x00C72C40 / 0x00C72A40 in notes about a slot spelling; not rows B landed (agent and coordinator).
- The new rows carry full `// Leaf:` lines (HEAD strict had 10 LEAF_MISMATCH from truncated ones).
- Not done: 0x00C4E1B0's own class (F-NFB28-4); tests still spell a local CAudioContext.
- Research kept in the agent stage: the SDK Debug library's CodeView lists all 68 data members of CSalOpenAL; every slot name used so far
  matches it; retail differs by one retail-only slot (+0xEC), a swapped pair (+0xE4 / +0xE8) and two tail members (+0x1B0, +0x1B4).
