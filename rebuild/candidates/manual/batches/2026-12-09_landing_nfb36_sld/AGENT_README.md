# run sld (agent NFB36, 2026-12-09): the 0x00C4E1B0 class port (F-NFB28-4) -- CSalOpenALBuffer::SetLocalDesc on engine/CSalOpenALBuffer.h (brief item 2)

**Needs at landing:** no header change. TABLE_CHANGES: 2 deletes + 2 adds (0x00C4E1B0's caller spelling, and 0x00C4DE00's spelling at 0x00C4E1B0).
1 self respell (SELF_SYMBOLS.tsv), relabel.tsv 1 line. DESCRIPTIVE_NAMES.tsv: 2 NEW lines (00c4e1b0 and 00c4de00, one-source:gamecoda-sdk; neither address has
a descriptive_names line at HEAD, so nothing is removed). No T3 pull, no catalog flag change, no hand table change.
Tracker: 00c4e1b0 and 00c4de00 split_unknown -> agree_descriptive (EXPECTED_MOVES.tsv). **Base:** wt_BEH69 = main b88be74589, no stack (independent of a3d).

| row | self (old -> new) | change |
|---|---|---|
| 0x00C4E1B0 | `?SetData@CAudioSoundBuffer@@QAEJPBUSWaveData@@@Z` -> `?SetLocalDesc@CSalOpenALBuffer@@QAEHABU_CBUFFERDESC@@@Z` | port onto engine/CSalOpenALBuffer.h (this), engine/CodaBufferDesc.h (_CBUFFERDESC), g_OpenAL; binds 0x00C4DE00 by its landed self MakeStereoBuffer |
| 0x00C3C7A0 | unchanged `?SetupEventNotification@CVtable_012b4f84@@UAEJPBUSBufferDesc_00c3c7a0@@@Z` | binder only: calls CSalOpenALBuffer::SetLocalDesc (header) instead of the row-local CDeviceBuffer_00c3c7a0::Rebuild |

## Names
- SetLocalDesc: GameCODA SDK 2.10 SalOpenALBuffer.obj; same statement sequence, retail fork (extra leading `nChannels > 2 -> -14`, GetError /
  BufferData / CheckError called out of line). One source.
- MakeStereoBuffer (0x00C4DE00, landed self since CODEXP26 / NAME_FIXES_QUEUE land1122p26 but without a descriptive line): the SDK member at the
  same call position in SetLocalDesc. The run adds its descriptive line because it removes the last other spelling (?KeepShadowCopy@CAudioSoundBuffer).

## Not clean / inferred / for the coordinator
- Create 0x00C4DC40 (the not-created branch) stays bound under its stand-in binder spelling ?Create@CAudioSoundBuffer@@QAEJPBUSWaveData@@@Z via a two-line
  row-local binder struct: 0x00C4DC40 is in the create unit (brief item 5), whose SDK name is ?Create@CSalOpenALBuffer@@QAEHABU_CBUFFERDESC@@@Z (declared in
  engine/CSalOpenALBuffer.h). Respelling it here would change 0x00C4DC40's spellings in a run that does not own it (DEBT D-NFB36-2).
- 0x00C4DE00 is in B batch 2026-12-08_landing_acctB_b12b18 (B stopped; not reserved); only its table line changes.
- 0x00C3C7A0's catalog leaf is a prefix (`?SetupEventNotification@CVtable_012b4f84@@`), so strict grade shows LEAF_MISMATCH PASS at HEAD and after, unchanged.
- The static helper ToALFormat (the SDK's CSalOpenAL::CodaFormatToOpenFormat shape) leaves a NOADDR static copy (pkland note R524-1, may land).
- 0x0143BDB0 is labelled g_AudioContext in the manifest while the row binds ?g_OpenAL@@3VCSalOpenAL@@A (WARN RELOC_NAME, as HEAD).
- Tests unchanged (HEAD standalone tests).

## Gates
evidence/GATES.txt.
