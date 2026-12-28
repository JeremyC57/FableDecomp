# C_SALOUTKS_2: the last five stand-in functions of the kernel-streaming output get their SDK names

Account C kit (second builder machine). 6 changed rows, one changed header, no new row. Built with `respell_batch.py prep / build` at d5bb426614, gated at eb03727d78.

**On top: what needs reading**

- **Names from one source, the GameCODA 2.10 SDK** (`CODAApi.lib`, `SalOutputKS.obj`). No PDB covers this library. Every new name has its line in `descriptive_names.tsv` (basis `one-source:gamecoda-sdk`). Section 2 says for each function what decides beside the name.
- **For 0x00C5DFF0 `CSalFile::operator void*` it is order alone.** The operator of `CSalEvent`, 0x00C5E160, has the same 4 bytes, and so have some 750 places in Fable.exe. Nothing refers to it.
- **Five homes become pick-any; in the SDK they are pick-any too** (both libraries): 0x00C5DFD0 `CSalFile::CSalFile`, 0x00C5DFF0 `CSalFile::operator void*`, 0x00C5E000 `CSalKsPin::WriteData`, 0x00C5E180 `CSalThread::Create`, 0x00C5E3F0 `CSalFile::Attach` (`HOME_CHANGE.tsv`). They are thin rows: 0x00C5DFD0 of the constructor 0x00C5ED90, 0x00C5E000 of `FrameUnlock` 0x00C5E2C0, the other three of `CreateBuffer` 0x00C5E650. Their objects hold them, equal to Fable.exe. The three rows of `CreateBuffer` take its flag `/GS` (`CATALOG_EDITS.tsv`).
- **0x00C5E650 `CSalOutputKS::CreateBuffer` changes by one line,** the new switch. Its own function stays equal, 1144 bytes.
- **Header `engine/CSalOutputKS.h`:** one new switch, `FABLE_RETAIL_CSALOUTPUTKS_CREATEBUFFER`, set by 0x00C5E650 only. It brings the bodies of `CSalFile::Attach`, `CSalFile::Close`, `CSalEvent::Create` and `CSalThread::Create` into the class, as the SDK has them, and the imports `CloseHandle` and `CreateThread`. It is not to be used together with `FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS`, which has a body of `Close` too. No inlining keyword. 206 landed rows read the header; the preprocessed text of none outside the kit changes, source or test.
- **The copy of `CSalEvent::Create` in the object of 0x00C5E650 had 47 bytes at HEAD and has 59 now,** like the SDK's and Fable.exe's at 0x00C5E0F0 (no row): the two flags go to `CreateEventA` as 1 or 0. `CreateBuffer` has it expanded; its own bytes do not depend on it.
- **A correction to the README of C_SALOUTKS_1.** It says of 0x00C5E130 and 0x00C5E1C0: "They are the only two places with this code in the whole of Fable.exe." That is true only with the called function counted in: both call `CloseHandle`. 0x00C73800, `CRegistryKey::Close`, has the same 26 bytes but for the function it calls. The two names do not hang on that sentence.
- With this kit no landed name of the classes `CKsObject`, `CThread` and `CVtable_012b90d4_00c5ec50` is left.

## 1. What changes, and why

**Problem.** Five functions of the SDK's `CSalFile`, `CSalKsPin` and `CSalThread` stood under stand-in classes, each with a class of its own in the source.

**Change.** Section "On top". No function changes a byte.

## 2. Evidence

- All 6 rows are equal to Fable.exe.
- Unwind rows of renamed parents: 0.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 5 OK, 1 BETTER.
- Checks before the gate, with the kit applied at d5bb426614: pre-check PASS; step 4: 6 of 6 rows; step 4c: 56 references, 0 BAD; step 4d: 6 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 6 rows, 0 not PASS. The five thin rows have a new test that links their own object; 16 deliberate errors in copies of the objects, 16 caught. 0x00C5E650 keeps its landed test: its class, callees and own function do not change.

| Row | Name | Name at HEAD | Bytes in the SDK / Fable.exe | What decides beside the name |
|---|---|---|---|---|
| 0x00C5DFD0 | `CSalFile::CSalFile` | `CKsObject::CKsObject` | 16 / 16 | it stores the class table of `CSalFile` 0x012B90D4; no caller |
| 0x00C5DFF0 | `CSalFile::operator void*` | `CKsObject::GetHandle` | 4 / 4 | order alone; no caller |
| 0x00C5E000 | `CSalKsPin::WriteData` | `CKsObject::WriteStream` | 72 / 72 | the only function of Fable.exe with this code; no caller |
| 0x00C5E180 | `CSalThread::Create` | `CThread::Create` | 54 / 54 | the only one with this code; `CreateBuffer` calls it at 0x00C5EA5D for its thread member, under this name already |
| 0x00C5E3F0 | `CSalFile::Attach` | `CVtable_012b90d4_00c5ec50::Reset` | 47 / 47 | the only one with this code; `CreateBuffer` calls it at 0x00C5E901, under this name already |

The bytes of the SDK and of Fable.exe are equal over the whole length; only the addresses of the class table and of the imports are filled in by the linker.

**The order.** From 0x00C5DFD0 to 0x00C5E2B0 the functions of the SDK's object stand in Fable.exe in the same order. C_SALOUTKS_1 lists them; the two that were missing there are the constructors of `CSalEvent` 0x00C5E0E0 and of `CSalThread` 0x00C5E170, 16 bytes each and equal to the SDK's.

## 3. Not checked, and open work

- **0x00C5E0E0 and 0x00C5E170** have no row; nothing refers to them, and they stand in `rebuild/manifest/function_partition/UNREFERENCED_INCOMPLETE_*.tsv`, as 0x00C5E0F0 and 0x00C5E160 do. They stay out.
- **The old stand-in names stay in text outside the kit.** The landed sources 0x00C5EC00 and 0x00C5EC50 name `CVtable_012b90d4_00c5ec50` in a comment that tells their history. Four landed tests, 0x00C5DFE0, 0x00C5E050, 0x00C5E1C0 and 0x00C5EAD0, use `CKsObject` or `CThread` in comments and as names of the classes that the test itself writes. A later kit takes them.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: the last five stand-in functions of the kernel-streaming output get their SDK names (C_SALOUTKS_2)`
- Body: `The constructor, operator void* and Attach of CSalFile, CSalKsPin::WriteData and CSalThread::Create stood under stand-in classes. Names from the GameCODA 2.10 SDK, order and code of Fable.exe. 6 rows change, one header. No function changes a byte.`
