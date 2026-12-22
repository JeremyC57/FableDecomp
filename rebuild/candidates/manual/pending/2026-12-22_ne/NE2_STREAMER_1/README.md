# NE2_STREAMER_1: the CODA frame streamer, its mailbox and its queue

32 rows edited, 55 tracker moves: 29 functions and tables get their names, and 26 unwind funclets settle because their parents have a class name now. A dozen invented classes and propagated labels become the four classes of one libpk file group: `CCodaFrameStreamer` with its abstract base `CFrameStreamer`,
`PKCMailbox<CCodaFrame*>`, `PKCStaticQueue<CCodaFrame*>` and `CLockedRingBuffer`, plus the item `CCodaFrame`. All names here are descriptive: libpk has no PDB and no RTTI. The file and class names
come from retail's own trace strings.

**On top of GEN_G01.** That kit gave 0x00C49AC0 a generated name; this kit replaces it.

**One new header, libpk/PKCStaticQueue.h.** Retail's queue traces name the file (`d:\dev\audio\ver_fable_1.5_b\libpk\PKCStaticQueue.h`, lines 57 and 67). It holds `PKCQueue<T>` and `PKCStaticQueue<T>`,
which were part of libpk/CCodaFrameStreamer.h or copied into row files. `PKCMailbox<T>` goes into libpk/PKCMailbox.h behind FABLE_RETAIL_PKCMAILBOX_TEMPLATE; the older untyped `PKCMailbox` in that
header, one instance over a read request, stays as it is.

## Classes

| class | evidence | what it replaces |
|---|---|---|
| `CCodaFrameStreamer` | the constructor and the destructor trace `.\CCodaFrameStreamer.cpp`; both store table 0x012B8138 | `CCodaFrameStreamer_00c49650`, `CScriptModuleSelfTerminate` (0x00C49620), `CCodaPlayback_00c49420`, generated names on slots 3 and 4 |
| `CFrameStreamer` | table 0x012B80AC: six pure slots and a deleting destructor; the streamer's destructor stores it last. 0x00C38D60 already calls its streamer this way | `CStreamerBase_00c49650`, `CVtable_012b80ac` |
| `PKCMailbox<CCodaFrame*>` | Receive 0x00C49FF0 traces `PKCMailbox.h`; same bodies as the landed `PKCMailbox<SFileRequest>` | `CPair_00c49a70`, `CScriptEntry_00c49b30`, `CMailboxQueue`, `CV_StatueMasterScript` (0x00C49C30), `CMailbox_00c49ff0` |
| `PKCStaticQueue<CCodaFrame*>` | Push and Pop trace `PKCStaticQueue.h`; table 0x012B80C8 | `CUnprovenStaticQueueWord_00C49E30`, `CAIStateGroup_HoverHornetQueen` (0x00C49FE0), generated names on slots 2 and 3 |
| `CLockedRingBuffer` | Push and Pop of the same member (+0x48) are landed under this name | `CFrameStack`, `SPair_00c49d00` |
| `CCodaFrame` | the constructor traces `.\CFrame.cpp`; 0x00C491B0 frees the block it allocates | `CLocalDetailCacheMap::CloseStaticMap` (0x00C491B0) |

## Tables

Every slot goes to retail's function, and every function is landed under its class.

| table | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| 0x012B80C8 queue | Pop 0x00C49F10 | Push 0x00C49E30 | GetCount 0x00C49B10 | IsFull 0x00C49B20 | | | |
| 0x012B8138 streamer | SubmitFrame 0x00C49470 | GetFreeFrameCount 0x00C49610 | GetQueuedFrameCount 0x00C49620 | GetFrame 0x00C49640 | GetSampleRate 0x00C49410 | SetSourceVolume 0x00C49420 | deleting destructor 0x00C4A170 |
| 0x012B80AC base | pure | pure | pure | pure | pure | pure | deleting destructor 0x00C493F0 |

Slot 4 is the sample rate: 0x00C49410 returns the word at +0x40 that the constructor fills from its rate argument, and SubmitFrame puts the same word into the buffer description.

## Comparison

Every row's own function equals its landed one apart from renamed symbols.

- 24 rows: the whole object is equal apart from renamed symbols. Three of them (0x00C49E30, 0x00C49F10, 0x00C49FF0) keep the string class they had in the file: engine/CString.h would add an unused copy of `CString::Init`.
- 0x00C49D00: the whole object is equal but for `??1CBlockHolder_00c49d00`, an unused copy of the stand-in's destructor, which is gone with the stand-in.
- 7 rows belong to classes that get their real virtual functions, or take a pick-any copy from a unit of their own (EXTRA_RULES, class rename):

| row | added | gone |
|---|---|---|
| 0x00C49650, destructor | the full base and streamer tables; EQ 0x00C493E0, 0x00C493F0, 0x00C49AC0, 0x00C4A170 and the string constructor 0x00C08880; 1 unreached copy (`CString::Init`) | the stand-ins' one-slot tables and their copies |
| 0x00C49820, constructor | the full base and streamer tables; EQ 0x00C493E0, 0x00C493F0, 0x00C49A70 and 0x00C08880; 2 unreached copies (`CString::Init`, `??0CFrameStreamer`) | the stand-ins' one-slot tables and their copies |
| 0x00C493E0, 0x00C493F0 | the full base table; each has the other's function as an EQ copy | the stand-in models |
| 0x00C49AC0 | nothing | the stand-in `VecDel` |
| 0x00C49A70 | 1 unreached copy (the mailbox's deleting destructor, which retail does not have) | `CPair_00c49a70` |
| 0x00C4A170 | the full base and streamer tables; EQ 0x00C493E0, 0x00C493F0 and 0x00C49A70; 4 unreached copy constructors | the stand-in `VecDel` |

These five small rows are units of their own: a helper that is never called makes VC7.1 emit the function from the shared header. As thin rows of the constructor or the destructor they would bring along more copies of
`??0CString@@QAE@XZ`, which its home 0x00C08880 defines strongly.

**/EHsc for 0x00C4A170** (CATALOG_EDITS.tsv): its unit also emits the mailbox destructor 0x00C49A70, which has an unwind frame in retail. Without the option that copy is not retail's.

**0x00C49A70 has no body in the source.** The mailbox's destructor is the compiler's own: retail expands it in 0x00C49650 and keeps one copy for the constructor's unwind code. The model gives both.

33 unwind funclets include an edited source and are proven with it; their names stay. 0x00C4BC80, the mailbox of the read requests, only changes its include (the queue template moved).

**Tests.** The tests of 26 rows now compile the row's own source in; before, most tested a copy of the code and six tested nothing. The three tests that carry a copy of SubmitFrame's source follow its new call.

**Left for later.** `PKCStaticQueue<SFileRequest>` calls the same helper `GetTailIndex` (0x00C1B460) that the other instances call `OldestIndex`, and its row files spell `Pop` and `Receive` with an out pointer where these return the
item by value. The mailboxes over other item types (0x00C48860, 0x00C4BC20, 0x00C4BD70, 0x00C4BE10) still have local models.

## Vftables (gate step 6)

vtgate2 finds a class's retail table through RTTI. libpk and libcoda have none, so it says `retail vftable not found` for every class here, at HEAD and in the kit.
18 owner objects get another verdict than at HEAD, because the kit renames the classes: `??_7CStreamerBase_00c49650@@6B@`, `??_7CVtable_012b80ac@@6B@` and `??_7T@@6B@` become
`??_7CFrameStreamer@@6B@`; `??_7CCodaFrameStreamer_00c49650@@6B@` becomes `??_7CCodaFrameStreamer@@6B@`; 0x00C4A170 emitted no table at HEAD and now emits four. VT_ACCEPT.tsv records the 18, with
logs/vt_<address>.expected (the form of B_SPEECH_1).

Proof: session_kit/vtnortti.py with this kit's tables applied reads each table at the address that TABLE_CHANGES.tsv or reloc_bindings.tsv binds (logs/vtnortti_<address>.txt). No slot is BAD:

| table | slots | result |
|---|---|---|
| CFrameStreamer 0x012B80AC | 7 | all OK; RETAIL_LONGER, because the next dword is slot 0 of the next table, 0x012B80C8 |
| CCodaFrameStreamer 0x012B8138 | 7 | all OK, same length |
| PKCStaticQueue<CCodaFrame*> 0x012B80C8 | 4 | all OK; RETAIL_LONGER, because the next dword is slot 0 of the next table, 0x012B80D8 (four pure slots) |
| PKCQueue<CCodaFrame*> (0x00C4A170 only) | 4 | not read: its table has no address binding, at HEAD neither; the kit's copy is four `__purecall` |

Regrade with strict headers and strict leaf, as in gate step 4: 95 of 95 (70 rows and the rows that include their sources), logs/regrade_strict.log.

## Landing
- Queue subject: `land: the CODA frame streamer, its mailbox and its queue take one shared model with every table slot named, 32 rows, 55 tracker moves (NE kit NE2_STREAMER_1)`
- Body: `The queue template gets retail's own header name, libpk/PKCStaticQueue.h, from the path in its trace strings.`
