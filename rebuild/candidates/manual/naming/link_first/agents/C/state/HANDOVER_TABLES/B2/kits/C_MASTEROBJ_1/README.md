# C_MASTEROBJ_1: the master object of libpk's split reads gets one class, its reader is the shared CAudioFile

Account C kit (second builder machine). 17 changed rows and 37 unwind rows that follow their parents, two changed headers, three new headers, no new row. Built with `respell_batch.py prep / build` at 4a6b472ce5, gated at f1238c29f0.

**On top: what needs reading**

- **Eleven functions become members of one class, `PKRACMasterObject`.** Nine of them stood under six made-up classes (`CMasterObject_00c4c370`, `CDependency_00c4c6c0`, `CLockedQueue_00c4c2f0` and others), two as free functions. The class is named after its file: the messages in 0x00C4C370, 0x00C4C440, 0x00C4C6C0, 0x00C4C7A0, 0x00C4C8B0, 0x00C4CAB0, 0x00C4CC90 and 0x00C4CD80 give `.\PKRACMasterObject.cpp`. The landed `libpk/PKRASlaveObject.h` used the name already.
- **All names are descriptive.** libpk stands in no PDB and has no type information. 14 lines in `DESCRIPTIVE.tsv`.
- **The first parameter of `ReplyToUser` is a `bool` everywhere.** 0x00C1DB60 had `char`, 0x00C62E60 `bool`. `IUserCallback::ReplyToUser(bool success, void* context)` is slot 0 of both; 0x00C4C440 calls it for the user of the read. All rows are equal with it.
- **`PKRASlaveCallback` derives from `IUserCallback` now.** The master object passes it to the reader where 0x00C32060 passes its own callback. 0x00C62E60 stays equal.
- **The reader is `CAudioFile`, not a class of its own.** The landed `ReadRemote` 0x00C3BF30 stood under `CAsyncFileReader`. Section 2 has the proof: every step from `PKCFileManager::Open` to `ReadRemote`, and the slots. `ReadRemote` is a member of the shared class now, behind a switch that is off by default.
- **0x00C4A3B0 `PKCBufferedReader::Refill` is in the kit as the second caller of `ReadRemote`.** It declared the reader and the callback itself and called 0x00C3BF30 under `CAsyncFileReader`. It takes both from the shared headers now; nothing else in it changes. Its own local `PKCBufferedReader` stays: `libpk/PKCBufferedReader.h` does not model the first 0x48 bytes that this function uses.
- **Three calls of `CAudioFile::Read` cast the size and the context to pointers** (in 0x00C3BF30, 0x00C4C8B0 and 0x00C4CAB0). The shared header declares the last four of its six parameters as `void*`. Only their names change here: block, blocks, size, dest, context, callback. Giving them types would change the landed overrides 0x00C33080 and 0x00C32F60; that stays open work.
- **Three new headers in `libpk/`:** `IUserCallback.h`, `PKRACMasterObject.h`, `CUserMailboxCallback.h` (with `SFileReply`). Two change: `CAudioFile.h` (`FABLE_RETAIL_CAUDIOFILE_READREMOTE`, and the parameter names) and `PKRASlaveCallback.h` (base class).
- **`IUserCallback` has `__declspec(novtable)` behind a switch, `FABLE_RETAIL_IUSERCALLBACK_NOVTABLE`,** off by default and set only in 0x00C62E60. Without the switch the object of 0x00C62E60 would get a class table of the interface, which it does not have at HEAD; the unit of this row in Fable.exe has no store of one. Whether Fable.exe holds the table elsewhere is open (section 3). The functions are equal with and without it. 0x00C32060 and its unwind row 0x012141C0 have that extra table at HEAD and keep it (section 3).
- **`SFileReply` has its constructor (true, 0).** The three rows here are equal with and without it. Fable.exe has it in place in 0x00C1DD50, the constructor of the reply queue.
- **0x00C1DA30 `PKCMailbox<SFileReply>::Receive` returns the item by value now,** as the shared `libpk/PKCMailbox.h` declares it and the landed 0x00C49FF0 of the same class template has it. The row had a local template with `T* Receive(T* item)`. Both forms give the same 241 bytes, because the caller passes the place for the result. No landed row called it by the old spelling.
- **Two objects hold a copy without a home:** the constructor of `IUserCallback`, 9 bytes in 0x00C32060, as at HEAD, and 3 bytes in 0x00C62E60, new. Nothing in either object refers to it. The short form comes from the switch alone, which leaves out the store of the class table; a unit without the switch writes the 9 bytes. The 3 bytes are not the constructor of the class and must not be taken for it later.
- **37 unwind rows come along without a text change.** They are graded inside their parents' objects and carry their names (`SELF_SYMBOLS.tsv`, `SELF_MULTI_OK.tsv`).
- **1 home turns from strong to pick-any:** 0x00C4CEB0, a deleting destructor.
- **0x00C4CEB0, the deleting destructor, is a thin row of 0x00C4CD80,** the only function that deletes the object; it takes that row's `/EHsc` (`CATALOG_EDITS.tsv`).
- **The hook 0x0143BB2C has one name in all rows of the kit, `g_pfnAssertHook`** (before: `g_pfnLogSink_0143bb2c`, `g_pfnErrorReport`).

## 1. What changes, and why

**Problem.** Every row had its own model of the object, of the reader and of the callback, so no caller named its callee as the callee names itself. `CLandscapeBackgroundPatch_vector_deleting_destructor` stood on 0x00C4CEB0.

**Change.** One header each for the object, the reader and the callbacks. No row's own function changes a byte.

## 2. Evidence of the names

| Function | Name | Evidence |
|---|---|---|
| 0x00C1DA30 | `PKCMailbox<SFileReply>::Receive` | descriptive (libpk stands in no PDB); the message names libpk\PKCMailbox.h; libpk/PKCMailbox.h returns the item by value |
| 0x00C1DB60 | `CUserMailboxCallback::ReplyToUser` | descriptive (libpk stands in no PDB); slot 0 of the table 012b32cc, whose object 0x00C32060 builds; message "Cannot reply to the user mailbox" |
| 0x00C3BF30 | `CAudioFile::ReadRemote` | descriptive (libpk stands in no PDB); reports from .\PKCFile.cpp; its object is the file that PKCFileManager::Open gives (chain of calls in the README of C_MASTEROBJ_1) |
| 0x00C4C2F0 | `PKRACMasterObject::PKRACMasterObject` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; only caller Create 0x00C4CC90, which allocates 30h bytes for it |
| 0x00C4C330 | `PKRACMasterObject::AddFailure` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; counts at +8 the reads that did not start; callers ReadPart 0x00C4C8B0 and ReadBlocks 0x00C4CAB0 |
| 0x00C4C370 | `PKRACMasterObject::~PKRACMasterObject` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; called by the deleting destructor 0x00C4CEB0 and by Finalise 0x00C4CD80; message "If it was not finalised, then how did I get here?" |
| 0x00C4C440 | `PKRACMasterObject::Complete` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; answers the user when all reads have come back; callers ReceiveObject 0x00C4C7A0 and Finalise 0x00C4CD80 |
| 0x00C4C6C0 | `PKRACMasterObject::AddSent` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; counts at +0 the reads that were started; callers ReadPart 0x00C4C8B0 and ReadBlocks 0x00C4CAB0 |
| 0x00C4C7A0 | `PKRACMasterObject::ReceiveObject` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; message "No room for this received object"; the landed callers 0x00C62C30 and 0x00C62E40 use this name |
| 0x00C4C8B0 | `PKRACMasterObject::ReadPart` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; reads whole blocks into the buffer of a PKRASlaveObject_Local, which copies the part that is wanted |
| 0x00C4CAB0 | `PKRACMasterObject::ReadBlocks` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; reads whole blocks straight to the destination, slot 1 of the reader has the same job |
| 0x00C4CC90 | `PKRACMasterObject::Create` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; makes the object for CAudioFile::ReadRemote 0x00C3BF30 |
| 0x00C4CD80 | `PKRACMasterObject::Finalise` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; messages "Dependancy already finalised" and, in the destructor, "If it was not finalised" |
| 0x00C4CEB0 | `PKRACMasterObject::scalar deleting destructor` | descriptive (libpk stands in no PDB); the class after the file of its messages, .\PKRACMasterObject.cpp; calls ~PKRACMasterObject 0x00C4C370 and operator delete |

- Size: 0x00C4CC90 allocates 30h bytes; the constructor 0x00C4C2F0 writes the members up to +2C.
- `Finalise` with an s, as in the messages ("If it was not finalised", "Dependancy already finalised").

**The reader is the shared `CAudioFile`.** Every step was read in Fable.exe:

| Address | What is handed on |
|---|---|
| 0x00C17697 | `OpenBankFile` 0x00C17640 calls the file-local load function 0x00C174A0; the file manager is in ecx |
| 0x00C174D5 | slot 0 of the manager (`PKCFileManager::Open`) gives the file in eax |
| 0x00C174D7, 0x00C174DC | pushed for `PKCAutoFile` 0x00C31D80, which keeps it |
| 0x00C175B8, 0x00C175BD | `GetChecked` 0x00C31DB0 gives it back in eax; `mov ecx,eax` |
| 0x00C175C1 | `ReadBankData` 0x00C17400 gets it in ecx |
| 0x00C1741A | `PKSerialiseLoad` 0x00C17940 gets it, ecx was not touched since the entry |
| 0x00C17959, 0x00C1795E | `push ecx`, the argument of `CMemoryStream` 0x00C31F60 |
| 0x00C31F7F | loaded into ebx; 0x00C31FAD calls its slot 0 |
| 0x00C31FEE, 0x00C31FF2 | ebx stored in the loader (one word), whose address goes in ecx to `LoadDataFromRemote` 0x00C32060 |
| 0x00C32079, 0x00C32094 | `mov esi,ecx`, `mov ecx,[esi]`: the file is in ecx again |
| 0x00C320C8 | `ReadRemote` 0x00C3BF30 gets it in ecx |

| Slot | `CAudioFile` table 0x012B4F38 | `CForwardingAudioFile` 0x012B4F60 | `CDefaultAudioFile` 0x012B4F4C | Calls in this kit and in the chain |
|---|---|---|---|---|
| 0 `GetSize(unsigned long*)` | pure | 0x00C33070 | 0x00C32F40 | 0x00C31FAD |
| 1 `Read`, six words | pure | 0x00C33080 | 0x00C32F60 | 0x00C3BFDB, 0x00C4CA5A, 0x00C4CC3E |
| 2 `GetUnitSize()` | pure | 0x00C33090 | 0x00C32F30 | 0x00C3BF73, 0x00C4C96E, 0x00C4CC29 |
| 3 `Close()` | pure | 0x00C33050 | 0x00C32FA0 | |
| 4 destructor | 0x00C33000 | 0x00C330C0 | 0x00C33020 | |

The six words of `Read` are, by these calls: first block, number of blocks, bytes wanted, destination, context, callback. `CDefaultAudioFile::Read` agrees: it multiplies the first word by the unit size to get the place in the file.

- All 17 rows are equal to Fable.exe.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 112 OK, 2 BETTER.
- Access letters (`access_def.py`): 17 of 17 objects, no name with another letter.
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code: 108 functions, none differs. Used copies that differ from their home: 0 in total, 0 new.
- Header readers with the new switch off, sources and tests: 88 rows, 98 files. The new parameter names change their text, so the objects were compiled with the old and the new headers and compared, all sections and references (94, without the rows of the kit): 84 are the same. The other 10 take in a source of the kit: eight unwind rows of 0x00C4C8B0 and 0x00C4CAB0, which are in the kit, and source and test of 0x012164C0, an unwind row of 0x00C62E60. Its own code is the same; the object gains the unused constructor of `IUserCallback` (top of this file).
- Checks before the gate, with the kit applied at 4a6b472ce5: pre-check PASS; step 4: 156 of 156 rows; step 4c: 892 references, 0 BAD, 48 calls whose name is not that of the home, as at HEAD (section 3); step 4d: 114 rows, 0 differ; step 6b: exit code 0, 0 clashes, 16 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 114 rows, 0 not PASS. Each row has a new test that links the row's own object.
  - 0x00C3BF30 is tested with a buffer object that does plain arithmetic on blocks of 8, 16 and 32 bytes, for every offset below 40 and every size below 72: each byte arrives once and in its place, and the kind and number of the calls is right. One message of it cannot be reached (line 87, "Cannot remote read if we have padding!"): a padding always makes the read a part.
  - 0x00C4A3B0 is tested on generated states of the window and the slots. Two of its messages, those of lines 145 and 170, never occur in these states and are not tested.
  - 102 deliberate errors, each in a copy of an object: 87 tests failed. The other 15 change the number -1 that stands for "no state" in the exception handling: the `push -1` at the start of fourteen rows (all but 0x00C4C2F0, 0x00C4C330 and 0x00C4CEB0) and `or edi,-1` at +0x47 of 0x00C4CC90. Only an exception inside the function would read it, and the tests throw none.
  - All tests were run once more with every freed block filled with 0xDD: all pass.
  - The callees are stand-ins, so the tests say nothing about them.

**Every copy or table that this kit calls wrong, checked against the calls of Fable.exe.** No used copy of a function was wrong at HEAD. One class table was: `CUserMailboxCallback` in 0x00C32060 and its unwind row 0x012141C0.

- Which address: 0x00C32060 itself stores 0x012B32CC into the callback, and slot 0 of that table is 0x00C1DB60. HEAD's object had another function name in the slot; the kit gives it the name of 0x00C1DB60.
- Overloads: none of the three PDB files has a `ReplyToUser`; libpk stands in no PDB.
- Homes: two landed rows are called `ReplyToUser`, 0x00C1DB60 (`CUserMailboxCallback`) and 0x00C62E60 (`PKRASlaveCallback`). They belong to two classes with a table each (0x012B32CC and 0x012B93DC), so the symbols differ and each has one address.

## 3. Not checked, and open work

- 0x00C62F50, the constructor of the callback object 0x0139CA38 (it stores the table 0x012B93DC), has no landed row.
- 0x00C1DF70 is the twin of 0x00C32060 for whole blocks: the same loader, slot 1 of the reader, a `CUserMailboxCallback` on the stack. It stands with classes named by address and under `CAIStateGroup_00c1df70::InitializeAndDispatch`; its caller is 0x00C1D950. It calls 0x00C1D9D0 and 0x00C1DA30 under stand-ins of its own, never under a name that this kit takes away. A trial on the shared headers is equal (211 bytes) and has the right class table 0x012B32CC; it is for a later kit with 0x00C1D950 and 0x00C1B030.
- **`CAudioFile` is probably `PKCFile` in the original:** `ReadRemote` reports from `.\PKCFile.cpp`. The kit does not rename it.
- The parameters of `CAudioFile::Read` have no types of their own yet (top of this file). `CMemoryStream` 0x00C31F60 and `PKSerialiseLoad` 0x00C17940 call the same class `IRemoteSource`.
- `libpk/PKCBufferedReader.h` has no members for the first 0x48 bytes of the object; 0x00C4A3B0 keeps its local class until then.
- 57 landed rows spell the hook 0x0143BB2C otherwise (`g_pfnErrorReport`, `g_pfnLogSink`, `g_pfnLogSink_0143bb2c`). No home is renamed here; they are for a kit of their own.
- 0x00C32038, code behind 0x00C31F60 that no landed row covers, calls 0x00C3BF30.
- **48 calls in the 114 rows that were read use a stand-in for the callee, all as at HEAD.** Fifteen are in 0x00C3BF30, which calls the buffer object (0x00C4BFA0, 0x00C4BFC0, 0x00C4C010, 0x00C4C020, 0x00C4C030, 0x00C4C1D0, 0x00C4C2C0, 0x00C4C2D0) as `CRACBuffer`, and one in 0x00C32060 (0x00C1DD50 as `CReplyHandler`). The others are in 0x00C16F00, 0x00C17400, 0x00C174A0 and 0x00C47F10, which only include a changed header. The addresses are right; the names are for later kits.
- 0x00C32060 keeps a local `CReplyHandler` and `CReplyMailbox`.
- Rows with an `SFileReply` of their own: 0x00C1D9D0, 0x00C1DC40, 0x00C1DCE0, 0x00C1DD50, 0x00C1DD70, 0x00C1DE50, 0x00C1DF30, 0x00C1DF40, 0x00C1DF50.
- 0x00C1B030, `Receive` of `PKCMailbox<SFileRequest>`, still has the local template and `T* Receive(T* item)`; no shared header has `SFileRequest`. 0x00C1DC40 and 0x00C1B130 (`Send`) have the right name but a local template.
- **0x00C32060 and 0x012141C0 emit a class table of `IUserCallback` that is bound to no address,** as at HEAD. Step 6 on the finished object of 0x012141C0 reads: `012141c0 BETTER`.
- **Whether Fable.exe holds the class table of `IUserCallback` is open.** Code of libpk stores these tables whose first slot is `__purecall`: 0x012B328C (constructor 0x00C1C7A0), 0x012B329C (0x00C1D760), 0x012B400C (0x00C26750), 0x012B4020 (0x00C26D50), 0x012B4D30 (0x00C311B0), 0x012B4D38 (0x00C311E0), 0x012B7D60 (0x00C465A0) and 0x012B3420 (stored at 0x00C1ED80 and other places). None of them stands next to 0x012B32CC or 0x012B93DC. (0x012B32BC, stored at 0x00C1DB30, stands directly before 0x012B32CC, but has four `__purecall` slots in a row.) One of them may be the table of this interface. By its place 0x012B329C is a candidate: one pure slot, stored by a constructor of 9 bytes that nothing calls, 0x00C1D760, among the functions of the streamed sample, where `CUserMailboxCallback::ReplyToUser` 0x00C1DB60 stands too. Against it: 0x012B400C and 0x012B4020 show the same picture, a table of one pure slot directly before the table of a class whose slot 0 is a deleting destructor, as 0x012B32A0 of `CStreamedSample` has 0x00C1DD30. So 0x012B329C may just as well be an interface of `CStreamedSample` with a pure destructor. What the three have in common decides it, in a later kit. The constructor's 9 bytes prove nothing: every class with one pure slot leaves the same.
- `CStreamBlockReader`, another view of the reader in landed rows, stays.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: the master object of libpk's split reads gets one class (C_MASTEROBJ_1)`
- Body: `Eleven functions stood under six made-up classes or as free functions. They are members of PKRACMasterObject now, the class that their own messages name; the reader is the shared CAudioFile, the callbacks get shared headers. 17 rows change, all names are descriptive (libpk stands in no PDB). No row's own function changes a byte.`
