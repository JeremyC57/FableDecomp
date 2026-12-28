# C_SALOUTKS_1: ten functions of the kernel-streaming output get their SDK names on the shared header

Account C kit (second builder machine). 11 changed rows, one changed header, no new row. Built with `respell_batch.py prep / build` at 4fe8cbe196, gated at a302e8727e.

**On top: what needs reading**

- **Names from one source, the GameCODA 2.10 SDK** (`CODAApi.lib`, `SalOutputKS.obj`). No PDB covers this library. Every new name has its line in `descriptive_names.tsv` (basis `one-source:gamecoda-sdk`). Section 2 says for each function what decides beside the name.
- **0x00C5E130 and 0x00C5E1C0 are the same code at two addresses:** close the handle at +4 and set it to 0. They are the only two places with this code in the whole of Fable.exe. `CSalOutputKS::CreateBuffer` 0x00C5E650 calls 0x00C5E130 at 0x00C5E974 for the object at +2Ch, whose handle it has just filled with the event that it made: that one is `CSalEvent::Close`. 0x00C5E1C0 has no caller; the order of the functions makes it `CSalThread::Close`.
- **For 0x00C5DFE0 `CSalFile::IsOpen` and 0x00C5E1C0 `CSalThread::Close` the name rests on order, size and code alone.** Nothing in Fable.exe calls them or stores their address.
- **Six homes become pick-any; in the SDK they are pick-any too:** 0x00C5DFE0 `CSalFile::IsOpen`, 0x00C5E0C0 `CSalKsPin::SetConnectionState`, 0x00C5E130 `CSalEvent::Close`, 0x00C5E1C0 `CSalThread::Close`, 0x00C5ED80 `CSalOutputKS::GetMinBufferSamples` (these five: `HOME_CHANGE.tsv`), and the deleting destructor 0x00C5EDF0. Their bodies stand in the header or come from the compiler. The rows are thin rows of 0x00C5EAD0 (the first four) and 0x00C5ED90 (the last two), whose objects hold them. 0x00C5ED90 changes by one line, the switch that puts the body of `GetMinBufferSamples` into the class.
- **0x00C5E050 `CSalKsPin::SetProperty` stays strong as at HEAD; in the SDK it is pick-any.** It comes along because 0x00C5EAD0 calls it by its real name now. 0x00C5E0C0 did so at HEAD already, without a home of that name. Old name: `CKsObject::SetProperty`.
- **0x00C5EAD0 `ReleaseBuffer` loses its local classes** (`CWound_00c5eca0`, `CKsObject`, `CThread`). The small functions that Fable.exe expands there come from the header now.
- **Header `engine/CSalOutputKS.h`:** two new switches. `FABLE_RETAIL_CSALOUTPUTKS_RELEASEBUFFER` brings `SetConnectionState`, `CSalEvent::Set`, `CSalThread::Wait` and two imports; only 0x00C5EAD0 sets it. `FABLE_RETAIL_CSALOUTPUTKS_GETMINBUFFERSAMPLES` puts the body of `GetMinBufferSamples` into the class; only 0x00C5ED90 sets it, and 0x00C5ED80 is the pick-any copy of that header function. Eight landed tests bring a body of their own (0x00C3F9D0, 0x00C5E2C0, 0x00C5E650 and the unwind rows 0x01215280, 0x0121528E, 0x0121529C, 0x012152AA, 0x012152B8), so it cannot stand there without a switch. 195 landed rows read the header; the preprocessed text of none outside the kit changes, source or test.

## 1. What changes, and why

**Problem.** The functions of these classes stood under stand-in classes, and the class table 0x012B914C pointed at functions with other names.

**Change.** Section "On top". No function changes a byte.

## 2. Evidence

- All 11 rows are equal to Fable.exe.
- Unwind rows of renamed parents: 0.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 11 OK.
- Checks before the gate, with the kit applied at 4fe8cbe196: pre-check PASS; step 4: 11 of 11 rows; step 4c: 25 references, 0 BAD; step 4d: 11 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 11 rows, 0 not PASS. 0x00C5ED90 keeps its landed test: its class, callees and own function do not change. The other ten have a test that links the row's own object; 31 deliberate errors in copies of the objects, 31 caught. The tests use real handles, events and threads.

| Row | Name | Bytes in the SDK / Fable.exe | What decides beside the name |
|---|---|---|---|
| 0x00C5DFE0 | `CSalFile::IsOpen` | 12 / 12 | order, size, equal code; no caller |
| 0x00C5E050 | `CSalKsPin::SetProperty` | 109 / 109 | called by `SetConnectionState` 0x00C5E0C0 and by `ReleaseBuffer` |
| 0x00C5E0C0 | `CSalKsPin::SetConnectionState` | 22 / 22 | name as at HEAD; `CreateBuffer` calls it twice |
| 0x00C5E130 | `CSalEvent::Close` | 26 / 26 | `CreateBuffer` calls it for the event |
| 0x00C5E1C0 | `CSalThread::Close` | 26 / 26 | order, size, equal code; no caller |
| 0x00C5E2A0 | `CSalOutputKS::FrameIsReady` | 11 / 11 | slot 6 of the class table 0x012B914C |
| 0x00C5E630 | `CSalOutputKS::Release` | 32 / 32 | slot 2 |
| 0x00C5EAD0 | `CSalOutputKS::ReleaseBuffer` | 241 / 241 | slot 5 (4 in the SDK: Fable.exe has one more virtual function, `CreateReverbBuffer`) |
| 0x00C5ED80 | `CSalOutputKS::GetMinBufferSamples` | 6 / 6 | slot 9 |
| 0x00C5EDF0 | deleting destructor of `CSalOutputKS` | 30 / 30 | slot 0 |

**Why the five homes of `HOME_CHANGE.tsv` are pick-any.** Read in `SalOutputKS.obj` of the two libraries and compared with Fable.exe:

- In `CODAApi.lib` and in the debug library `CODAApiDbg.lib` all five are pick-any.
- In the debug library the functions of the .cpp itself (constructor, destructor, `Create`, `Release`, `CreateBuffer`, `ReleaseBuffer`, `FrameIsReady`, `FrameLock`, `FrameUnlock`, `NotifyProc`, `dsEnumDevices`) stand one after the other in one plain code section. The five stand each in a section of its own, as functions of a header do.
- The bytes in `CODAApi.lib` equal Fable.exe over the whole length: 12, 22, 26, 26 and 6 bytes. Each reference goes to the right address: `SetProperty` 0x00C5E050, the GUID 0x012B90D8, `CloseHandle` 0x0143FE30.
- `ReleaseBuffer` 0x00C5EAD0, 241 bytes and equal to the library's as well, calls none of the five; those it uses are expanded. Its calls go to `SetProperty` 0x00C5E050, `CodaFree` 0x00C3C370 and the imports `SetEvent`, `WaitForSingleObject`, `CloseHandle`.

**The functions of the SDK's object stand in the same order in Fable.exe.** From 0x00C5DFE0 on, the size (equal on both sides) in brackets: `CSalFile::IsOpen` (12) 0x00C5DFE0, `CSalFile::operator void*` (4) 0x00C5DFF0, `CSalKsPin::WriteData` (72) 0x00C5E000, `SetProperty` (109) 0x00C5E050, `SetConnectionState` (22) 0x00C5E0C0, `CSalEvent::Create` (59) 0x00C5E0F0, `Close` (26) 0x00C5E130, `Set` (11) 0x00C5E150, `operator void*` (4) 0x00C5E160, `CSalThread::Create` (54) 0x00C5E180, `Close` (26) 0x00C5E1C0, `SetPriority` (18) 0x00C5E1E0, `Wait` (32) 0x00C5E200, `dsEnumDevices` (126) 0x00C5E220, `FrameIsReady` (11) 0x00C5E2A0, `FrameLock` (14) 0x00C5E2B0.

**The old names, checked against the calls of Fable.exe:**

| Old name | Fable.exe calls the function in | Homes of the new name |
|---|---|---|
| `CKsObject::IsValid` | nowhere | one, 0x00C5DFE0 |
| `CKsObject::SetProperty` | `SetConnectionState` 0x00C5E0C0 and `ReleaseBuffer` 0x00C5EAD0 | one, 0x00C5E050 |
| `CHandleOwner_00c5e130::CloseHandle_00c5e130` | `CreateBuffer`, at 0x00C5E974 | one, 0x00C5E130 |
| `CThread::Close` | nowhere | one, 0x00C5E1C0 |

No landed row outside the kit uses the old names.

## 3. Not checked, and open work

- **Six functions of the same object have no row:** 0x00C5E0F0 `CSalEvent::Create`, 0x00C5E150 `CSalEvent::Set`, 0x00C5E160 `CSalEvent::operator void*`, 0x00C5E1E0 `CSalThread::SetPriority`, 0x00C5E200 `CSalThread::Wait`, 0x00C5E390 `CSalFile::Create`. All six are listed in `rebuild/manifest/function_partition/UNREFERENCED_INCOMPLETE_03.tsv`: nothing refers to them, and they stay out. The object of 0x00C5EAD0 holds copies of `Set` and `Wait`; both are equal to Fable.exe at 0x00C5E150 and 0x00C5E200.
- **Three landed sources still say `CKsObject`:** 0x00C5DFD0 (the constructor), 0x00C5DFF0 (`GetHandle`; the order gives `CSalFile::operator void*`) and 0x00C5E000 (`WriteStream`; the order gives `CSalKsPin::WriteData`).
- **0x00C5E180 still stands under `CThread::Create`.** The order gives `CSalThread::Create`, 54 bytes on both sides, and `CreateBuffer` 0x00C5E650 calls it at 0x00C5EA5D for its thread member at +34h. That caller uses the SDK name already.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: ten functions of the kernel-streaming output get their SDK names on the shared header (C_SALOUTKS_1)`
- Body: `IsOpen, SetProperty, two Close functions and the virtual functions of CSalOutputKS stood under stand-in classes. Names from the GameCODA 2.10 SDK, order and class table of Fable.exe. 11 rows change, one header. No function changes a byte.`
