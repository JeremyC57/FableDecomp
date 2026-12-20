# CX1_CODAUSE_1: the GameCODA buffer's Use takes its SDK name on the shared CSalBuffer header and closes the two-spelling address its callers left

CX1 link-first hand kit (link-first, CODAUSE (main ruling (i) on CX1k's CODASNP request: the 0x00C3C750 Use port is the kit after CX1_CODASNP_1): CSalBuffer 0x00C3C750). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_CODAUSE_1.tsv`, `logs/edits.patch`). Built at bab796b469. Gated at bab796b469: `KIT_CX1_CODAUSE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00C3C750 `?Use@CSalBuffer@@QAEHXZ` (was `?CreateHardwareBuffer@CSoundBuffer_00c3c750@@QAEJXZ`).

**Headers.** No header change of its own. The guarded, default-off opt-in it uses, engine/CSalOpenALBuffer.h FABLE_RETAIL_CSALOPENALBUFFER_ISCREATED_INLINE, landed with the header-only prerequisite CX1_CODASNPHDR_1; the row also uses the landed PASS22_CSALSW_CALCPARAMS, CODA_OPENAL_BUFFER_PASS26, CSALSW_UPDATE_PASS30, CCODAREFCOUNTER_OBJECT and CSALBUFFER_USE_PORT30 opt-ins.

**Form.** One self respell onto the shared engine/CSalBuffer.h model (CSALBUFFER_USE_PORT30 declares ?Use@CSalBuffer@@QAEHXZ). The body tests g_pSal's hardware layer (CSalPlatform::IsHwCreated, m_pHw +0x1D4) and the OpenAL copy's created bit (CSalOpenALBuffer::IsCreated, +0x38 bit 0, the ISCREATED_INLINE opt-in), refuses a descriptor of more than two channels with -14 (C_ERR_BUFFERTYPE), and otherwise creates the OpenAL buffer from the descriptor. The leaf is relocation-only against retail.

**Callees and data.** CSalBufferBase::GetDesc 0x00C3C4A0 (out of line, twice; the SDK spelling ?GetDesc@CSalBufferBase@@QBEABU_CBUFFERDESC@@XZ already bound there by 0x00C35E30), CSalOpenALBuffer::Create 0x00C4DC40 (the SDK spelling 0x00C4E1B0 already uses; the address keeps its own self until its port) and ?g_pSal@@3PAVCSalPlatform@@A 0x0143BC2C (bound there by 0x00C5ACB0). The row-local spellings ?GetDesc@CSoundBuffer_00c3c750, ?Create@CDeviceBuffer_00c3c750 and ?g_pAudioDevice_0143bc2c@@3PAUCAudioDevice_00c3c750@@A go.

**Names.** ?Use@CSalBuffer@@QAEHXZ is a GameCODA 2.10 SDK name, one source; the body differs (native fork), so the descriptive_names line carries basis sdk and the fork note.

**Exact-spelling binders (curbind current-sha + exe xrefs, at the build HEAD d1bddab846).** The HEAD self ?CreateHardwareBuffer@CSoundBuffer_00c3c750@@QAEJXZ has no binder; the callers SetBuffer 0x00C43E20 and QueueBuffer 0x00C43F80 bind ?Use@CSalBuffer@@QAEHXZ since CX1_CODASNP_1. No LEFT lines; no vftable rows.


**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00C3C750 (`CSoundBuffer_00c3c750::CreateHardwareBuffer` -> `CSalBuffer::Use`).

**Link items cleared (2).** Net unresolved: -2 code spellings (?Use@CSalBuffer@@QAEHXZ resolves at 0x00C3C750, which goes back to one spelling; the row-local ?GetDesc@CSoundBuffer_00c3c750 at 0x00C3C4A0 goes, where the SDK ?GetDesc@CSalBufferBase is already bound; ?Create@CDeviceBuffer_00c3c750 gives way to the SDK ?Create@CSalOpenALBuffer@@QAEHABU_CBUFFERDESC@@@Z at 0x00C4DC40, net 0 until that address's own port), -1 data alias spelling (?g_pAudioDevice_0143bc2c@@3PAUCAudioDevice_00c3c750@@A at 0x0143BC2C, where ?g_pSal@@3PAVCSalPlatform@@A is bound), +0.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00c3c750 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: the GameCODA buffer's Use takes its SDK name on the shared CSalBuffer header and closes the two-spelling address its callers left, 1 rows, 1 tracker moves (CX1 kit CX1_CODAUSE_1)`
- Body: `The GameCODA buffer's Use (0x00C3C750) takes its SDK 2.10 name on engine/CSalBuffer.h: with a platform hardware layer and no OpenAL copy yet it refuses more than two channels and creates the OpenAL buffer. Its callers already bind ?Use@CSalBuffer@@QAEHXZ (CX1_CODASNP_1), so the address keeps one spelling again. Built at bab796b469: 1 moves expected (split_unknown -> agree_descriptive).`
