# C_NSOUND_2: the decoder thread and the wide string of the sound library stand on shared classes

Account C kit (second builder machine). 76 changed rows, 12 shared headers (3 new), no new row. Built with `respell_batch.py prep / build` at BASESHA, gated at GATEDSHA.

**On top: what needs reading**

- **C_NTEXT_10 and C_NHEAD_3 have to land first.** C_NHEAD_3 brings `libpk/CPKDecompressedStream.h` with `CPKDecompressedStream` and `C16BitSamplePtr`; 0x00C47F10, a row of both kits, takes them from there and calls 0x00C628A0 by its name of that kit, `GetLength`. The copy constructor of `PKCWideString`, 0x00C16900, has its own name from C_NHEAD_3 already; its text there is the base here, and here its two calls get the names of their homes 0x00C16820 and 0x00C16800. The home of `GetLength` is outside this kit: on a head without C_NHEAD_3 `namepairs.py` shows this one pair (it did not fit at HEAD either). From C_NTEXT_10: Its `libpk/PKCStaticQueue.h` holds the bodies of `GetCount`, `IsFull`, `OldestIndex`, `Push` and `Pop` behind the switches `FABLE_RETAIL_PKCSTATICQUEUE_BODIES` and `FABLE_RETAIL_PKCSTATICQUEUE_PUSH_POP`. 0x00C48DE0, 0x00C48DF0, 0x00C48E00 and 0x00C48F20 only instantiate them. On top of that text this kit adds one more switch, `FABLE_RETAIL_PKCSTATICQUEUE_CTOR_DTOR`, with the constructor and the destructor; 0x00C48F80, 0x00C4BE80, 0x00C48DB0 and 0x00C4BB00 only instantiate them. A second switch, `FABLE_RETAIL_PKCQUEUE_NOVTABLE`, keeps the class table of the interface `PKCQueue` out of the object of 0x00C4BE80: Fable.exe has none. Measured without `__declspec(novtable)`: the object holds `??_7?$PKCQueue@K@@6B@`, four times `__purecall`, beside `??_7?$PKCStaticQueue@K@@6B@`; the class-table check (gate step 6, `vtgate2.py`) stops with NEW_WRONG "retail vftable not found: no type descriptor gives it and no landed binding". The function has the bytes of Fable.exe either way. Its old line and that of 0x012B8364 are in `VT_GONE.tsv`.
- **The queue of the buffered reader is `PKCStaticQueue<unsigned long>`.** 0x00C4B270 and 0x00C4B300 called it `PKCStaticQueue<SReadRequest>`, a made-up record of one word. Its class table 0x012B8364 has 0x00C4BEB0 in slot 0, which gives the item back in eax and not through a hidden pointer, so the item is a plain word. **The homes join this kit:** the constructor 0x00C4BE80 and the destructor 0x00C4BB00 are `PKCStaticQueue<unsigned long>` too, on the shared header, and the class table is `??_7?$PKCStaticQueue@K@@6B@` in every table of the kit. Their only callers are 0x00C4B300 (at 0x00C4B36F), 0x00C4B270 (at 0x00C4B2E3) and the unwind functions 0x01215DB0 and 0x01215DD8. So the nine unwind rows of the two callers run along.
- **C_WHDR_ENG (landed) brought an older text of `libpk/CASyncDecoder.h`; this kit replaces it.** All sources that read that header are in this kit or run along.
- **`libpk/CASyncDecoder.h` is one description of the decoder thread now.** It uses the shared queue, mailbox, array and string of libpk instead of copies of its own. The thread's work is `CASyncDecoderWorker`, class table 0x012B8034 with the one slot `Run`; `CASyncDecoder` holds it as a member, though the naming research called it a base. Proof in Fable.exe: the constructor 0x00C48640 calls 0x00C485E0 and stores no class table after it; the destructor 0x00C48290 calls `~PKCThreadManager` 0x00C354A0, `operator delete` and 0x00C48220 and stores none. 0x012B8034 is stored only at 0x00C48605 and 0x00C48240, and nothing else in the file refers to it. A derived class with a constructor of its own would store its table.
- **All names are descriptive.** libpk has no symbols in Ego_r, FableWin or Ego_d (raw search of the three files for every name of the kit, `logs/pdbraw.tsv`), and no RTTI. The file names in its trace texts name the classes `PKCAutoDeleteArray`, `PKCMailbox`, `PKCStaticQueue` and `CASyncDecoder`. Every name has its line with its reason.
- **Twenty-one rows join the kit; the order did not have them.** Four of them come with the thread of the library, see below. 0x00C168B0 and 0x00C44A90 call 0x00C16820 and 0x00C38510 and would have kept the old names of these homes. 0x00C48960 is `Send` of the same mailbox. 0x00C2D490 is the second caller of `UseInstance`. 0x00C2D2F0 and its caller 0x00C16050 called the three words of the reader parameters `SBufferedReaderSegment`, a second name of `PKCBufferedReaderParams`. 0x00C354A0 is the thread's destructor and 0x00C25C20 its caller. 0x00C4B300 and 0x00C4B270 write the class table of the buffered reader, 0x00C4BE80 and 0x00C4BB00 build and destroy its queue. 0x00C38870, 0x00C38880, 0x00C38A40, 0x00C38AC0 and 0x00C39130 come with the names of the next point.
- **The three words of `CInstance` at +0x170, +0x174 and +0x178 are length, position and loop count.** They were `m_position`, `m_param1` and `m_param2`; the getters 0x00C38890, 0x00C38880 and 0x00C38870 are `GetLength`, `GetPosition` and `GetLoopCount` now. **These names are descriptive:** no PDB has the class; they say what Fable.exe does with the words, and each has its line in `DESCRIPTIVE.tsv`. Read in Fable.exe:
  - `GetCurrentInfo` 0x00C2D420 has one caller, at 0x00C15D93 in 0x00C15D50. That function is slot 6 of the table 0x012B2A74, `LHA::CMusicSystem::GetEngineStatus(float& position)` in FableWin.pdb and Ego_r.pdb. It divides the word of +0x174 by the word of +0x170 (0x00C15DD0 to 0x00C15DE7) and gives the quotient out as `position`; when one of the two is negative it answers "priming".
  - `GetCurrentInfo` fills its first argument from 0x00C38880, the second from 0x00C38870 and the third from 0x00C38890: position, loop count, length.
  - The word of +0x170 comes with the answer to the open request (0x00C38A97). `Run` 0x00C47F10 fills it from 0x00C628A0, which calls slot 1 of the decoder, `IAudioStream::GetLength`.
  - The words of +0x174 and +0x178 come with every answer to a seek or a read request (0x00C38A85, 0x00C38A91, 0x00C38ADF, 0x00C38AE5). `Run` fills them from the position of the stream, 0x00C62780, and from its word at +0x0C, 0x00C628C0.
  - That word starts as `LoopCount` of `LHA::CMusicPlayOptions` (both PDBs), which 0x00C2D260 passes on; `CPKDecompressedStream::Read` 0x00C62790 counts it down at each rewind, and -1 has no end.
- **`CInstance::Setup` 0x00C38CD0 has typed parameters now:** `(PKCFileManager*, const unsigned short*, long, float, long, const PKCBufferedReaderParams&, float, float)`. Its body hands them to `RequestOpen` 0x00C484B0, `RequestSeek` 0x00C48300 and `SetTarget` 0x00C3A950, its only caller 0x00C2D260 takes them from the manager and the request. At HEAD the row had words in place of the pointers and floats, and read two of them as floats through casts.
- **0x00C168B0 is the constructor of `PKCWideString` from a text,** no pointer to a thing of the game. No call in Fable.exe leads to it.
- **0x00C48290 calls the thread's destructor 0x00C354A0 as `~PKCThreadManager`, and that row has the name now;** C_NMIX_21, which had it, leaves it out. `~CTimerHost` 0x00C25C20 calls it by the same name. The third caller 0x00C259C0 keeps a stand-in name until C_NMIX_21, as at HEAD.
- **Slot 0 of the class table 0x012B8458 of the buffered reader is `OnReadComplete(bool, unsigned char*)` 0x00C4AB90** in the constructor 0x00C4B300 and the destructor 0x00C4B270; both called it `v00`, a name without a function. The type `SStreamSegment` in the constructor's own name is work of C_NSOUND_3.
- **`RequestOpen` 0x00C484B0 takes the reader parameters by reference; this is a reading, not a proof.** A pointer and a reference give the same code in the function and in its caller 0x00C38CD0. For the reference speaks the function that gets these parameters in the end, the landed constructor of `CPKDecompressedStream` 0x00C62920, and `PKCBufferedReader` and `CreateDecoderStream`, which take them so; the message holds them by value. The home and its one caller change their name together.
- **pi and -pi have no variables any more.** 0x0128F604 and 0x012B1EB8 are the compiler's literals `__real@40490fdb` and `__real@c0490fdb`; Fable.exe has one of each for all its libraries. This changes `libpk/CFader.h` for every reader that uses the angle: 0x00C25EA0, 0x00C3A7D0 and 0x00C45940 outside the kit take the literal names, their code is equal.
- **`CInstance.h`:** `IsSettledAtZero` 0x00C3A8F0 returns `bool` and is `const`. Its only caller, `CInstance::Update` 0x00C38D60, tests al (0x00C38FC8). The header said so at HEAD, without `const`.
- **0x00C48E00, `Pop`, keeps a forced copy constructor (`FABLE_FORCEINLINE` in `CASyncDecoder.h`);** it stands behind a switch in the header now, with its Inline-budget line. Measured alone: 288 bytes with it, equal; 228 with plain `inline` and 228 without a written constructor, because the compiler then calls a copy constructor of the message, which Fable.exe does not have.
- **0x00C48770 is the copy constructor of `SOpenArgs`; HEAD called it `operator=`.** The bytes do not decide it: as an assignment they differ only in the target of one call. Read in Fable.exe:
  - It calls 0x00C16900 (at 0x00C48799) for the name at +0x10. 0x00C16900 has an exception frame and writes 0 to both words of its target, at 0x00C1691F and 0x00C16921, without reading them; then it assigns the text (0x00C16820). So the target is raw memory: a copy constructor.
  - The assignment of the same class is 0x00C16950: no frame, no zeros, straight to 0x00C16820, which reads the old size at +4 and lets 0x00C169D0 free the old text. `SDecoderMessage::operator=` 0x00C49100 calls that one, at 0x00C4912F.
  - The only caller, `Pop` 0x00C48E00 (at 0x00C48ED2), takes its target from the hidden return pointer (edi, read from the stack at 0x00C48EBC, given back in eax, `ret 4`): a return slot that nobody has constructed.
  - `Run` 0x00C47F10 has the same copy expanded, into a local, and calls 0x00C16900 at 0x00C480E8.
  - The function has 59 bytes; the row's head comment said 57.
- **Ten functions turn from strong to pick-any.** Two of them are 0x00C48770 and 0x00C48D90, the copy constructor and the default constructor of `SOpenArgs`. Both stand on the list of `home_change.py`; their lines are in `HOME_CHANGE.tsv`. The shared type writes neither. The compiler, 13.10.3077, writes both itself, 59 and 26 bytes, all equal to Fable.exe, and both as pick-any functions.
  - 0x00C48D90: nothing in Fable.exe calls it. The five request functions 0x00C48300, 0x00C483A0, 0x00C48430, 0x00C484B0 and 0x00C48560 and the message's constructor 0x00C48F30 have it expanded; with a constructor that is only declared none of the six gets the bytes of Fable.exe, and a strong 0x00C48D90 gives six clashes in step 6b.
  - The eight others that turn are members of class templates: 0x00C169D0, 0x00C16B10, 0x00C48800, 0x00C48860, 0x00C48960, 0x00C48DE0, 0x00C48DF0, 0x00C48F20. Three of them have a line in `HOME_CHANGE.tsv` too, because five unwind rows that run along (0x01211D00, 0x01211D20, 0x01215810, 0x01215818, 0x01215820) are proven through them: 0x00C169D0 and 0x00C16B10, members of `PKCAutoDeleteArray`, whose trace texts name `libpk\PKCAutoDeleteArray.h` lines 57 and 77, and 0x00C48860 of `PKCMailbox`, whose trace text names `libpk\PKCMailbox.h` line 63. All three stand on the list of `home_change.py`.
- **In one row the text of the class `SOpenArgs` differs from all others: `Pop` 0x00C48E00.** It declares the default and the copy constructor behind the switch `FABLE_RETAIL_SOPENARGS_COPY_DECL`, without a body. In Fable.exe the copy constructor is the compiler's own, as the row 0x00C48770 has it. Fable.exe calls it there; without the declarations VC7.1 expands it: 322 bytes, not 288.
- **Four functions exist only to make the compiler write a member function:** in 0x00C47EA0, 0x00C48740, 0x00C48770 and 0x00C48D90, in an unnamed namespace, never called, each with its Fidelity line.
- **0x00C2D260 has one name now.** 0x00C2D5E0 called it `StartInstance`, its landed home is `UseInstance`; the caller takes that name. The request is `const`: the function only reads it. Both callers, 0x00C2D490 and 0x00C2D5E0, use this name. The line of `reloc_bindings.tsv` for `StartInstance` has no user after this kit.
- **25 rows take shared classes in place of their own,** each equal with them: `CInstance` of `libpk/CInstance.h` in 0x00C38830, 0x00C38840, 0x00C38A20 and 0x00C38CD0, with `CInterpolatedFloat` in 0x00C3A8F0; `CInstanceManager` of `libpk/CInstanceManager.h` in 0x00C2D260, 0x00C2D420, 0x00C2D490, 0x00C2D520 and 0x00C2D5E0; `CSoundAtmosChannel` of `libpk/CSoundAtmos.h` in 0x00C38510, 0x00C44A90 and 0x00C46F40, there with `CAmbientSource` and `CSoundEmitter`; `PKCWideString` in 0x00C168B0; `CRampedParam` and `CFader` of `libpk/CFader.h` in 0x00C0B510 and 0x00C25F00; `CString`, the assert hook and `CDebugBreak` of `engine/CString.h` in 0x00C169D0, 0x00C16B10, 0x00C2D5E0, 0x00C48640, 0x00C48860, 0x00C48E00 and 0x00C4B300, there with `PKCMailbox` and `PKCStaticQueue` of libpk; `CCodaFrame` of `libpk/CCodaFrameStreamer.h`, `CPKDecompressedStream` and `C16BitSamplePtr` of `libpk/CPKDecompressedStream.h` in 0x00C47F10; `PKCStaticQueue` in 0x00C4BB00 and 0x00C4BE80.
- **`libpk/PKCBufferedReader.h` can stand beside the class template `PKCMailbox` now:** with `FABLE_RETAIL_PKCMAILBOX_TEMPLATE` its member is `PKCMailbox<unsigned long>`, the same 0x20 bytes. 0x00C47F10 needs both headers. No other unit defines that switch together with this header.
- **Classes of their own stay in 5 rows;** the table in section 3 has the reason for each.
- **The thread of the library is `PKCThreadManager` in every row now,** with one description in `libpk/PKCThreadManager.h`. The class name is the one in the trace texts `.\PKCThreadManager.cpp` of 0x00C35510 (line 6) and 0x00C355E0 (line 23). At HEAD the constructor 0x00C355E0 stood under `CWorkerThread_00c355e0` with the parameters `SThreadParams_00c355e0`, a name that also stood in the symbol of `??0CTimerHost`.
  - The home 0x00C355E0, the thread procedure 0x00C35510 that it starts (`PKCThreadProc`), `CTimerHost` 0x00C25B10 and `CSoundEventManager` 0x00C11D00 join. The callers 0x00C48640, 0x00C48290 and 0x00C25C20 and the destructor 0x00C354A0 take the header. 0x00C355E0 and 0x00C35510 with their three unwind rows were in C_NSOUND_3 and leave it.
  - `PKCThreadParams` {stack size, priority} is a descriptive name: the constructor gives the first word to `CreateThread` and the second to `SetThreadPriority`. `PKCThreadTarget`, whose slot 0 the thread runs, is descriptive too.
  - The timer of the library stood in three rows with three texts; `libpk/PKCTimerManager.h` has `PKCTimerTarget`, `PKCTimerManager` and `CTimerHost` for 0x00C25B10, 0x00C25C20 and 0x00C11D00. 0x00C11D00 takes `CSoundSystem` from `libpk/CSoundSystemOwner.h` too; C_NSOUND_3 changes that header, so the row and its six unwind rows run along there.
- **The three answers of the decoder thread stand once in `libpk/CASyncDecoder.h`,** behind `FABLE_RETAIL_CASYNCDECODER_REPLIES`, which is off by default: `SOpenReply`, `SSeekReply` and `SReadReply`. 0x00C47F10 writes them; 0x00C38A40 and 0x00C38AC0 read them and had them under three other names, two with an address. The third word of the last two is `m_loopCount` for writer and readers, for the reasons given above. The queues that carry the answers, `libpk/PKCOneShotQueue.h`, still have them as arrays of words (`CInstanceFormatMessage` and four more); their 20 landed rows are not in this kit. The answers to the close and the exit request are one word that nobody reads; they stay in 0x00C47F10.
- **Clean portable C++.** No assembler, no `volatile`. No flag changes.
- **Used copies that differ from their home:** 0 new.

## 1. What changes, and why

**Problem.** The functions of the decoder thread, of its messages and of the wide string stood under some twenty stand-in classes, many with propagated names such as `CAIStateGroup_BirdFlyToFood` or `CWorldMap`. A link would not have joined callers and functions.

**Change.** Section "On top". No function changes a byte.

## 2. Evidence

- All 170 rows, the 76 changed and the 94 that run along, are equal to Fable.exe on the built objects, every relocation target included (`logs/retail.tsv`, `logs/exe.txt`).
- Slots and lengths of the class tables were read from Fable.exe: 0x012B8034 had a wrong name in its slot in 0x00C48220 and 0x00C485E0, 0x012B8024 in slot 0 in 0x00C48DB0 and 0x00C48F80, 0x012B8458 in its slot in 0x00C4B270 and 0x00C4B300, 0x012B8364 in all four slots in 0x00C4BB00 and 0x00C4BE80; all are right now. Gate step 6: STEP6.
- Unwind rows of renamed parents: 29, and 33 of parents that keep their name; they run along unedited, but 0x012143C0, 0x012157F0 and 0x01215850 are not in the kit; nor is 0x01211D52, a row of C_NHEAD_3.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE. All 76 tests are new and link the object of their row; none of them links without it. Of 293 deliberate errors in copies of 73 of these objects (3 rows have no place for one) 282 are caught; 8 of the other 11 change the start value of the exception state, the rest stand in section 3, each with its reason. The errors change displacements of one and of four bytes, constants and conditions; displacements from esp and ebp are left out. In 0x00C4BE80 each store without a relocation is also replaced by NOPs once: 4 of 4 caught; the one store of 0x00C4BB00 is the class table, which its test calls through. The rows of the thread, the timer and the three answers again at every place, eleven rows: 135 of 139. The four others are the start value of the exception state in 0x00C354A0 and 0x00C48290 and two places of 0x00C47F10: `or ebp, 0FFFFFFFFh` with -2 in place of -1 gives the same result, because only the sign is asked, and `lea ecx, [ecx]` is filler.
- Readers of the twelve headers, 1,652 landed rows by the list of the lane: `CFader.h`, `CInstance.h` and `CInstanceManager.h` change without a switch, so 74 landed rows outside the 76 read another text; nine more include 0x00C4B270 or 0x00C4B300, and eleven are the unwind rows of 0x00C355E0, 0x00C35510, 0x00C25B10 and 0x00C11D00. All 94 stand in `rows.txt` with their sources unchanged, 170 rows in all, and go through every check like the others. No code changes in any of them.

| Rows that run along | Names that change in their objects |
|---|---|
| 0x00C25EA0, 0x00C3A7D0, 0x00C45940 | the variables of pi and -pi become the literals `__real@40490fdb` and `__real@c0490fdb` |
| 0x01211C72, 0x01211C7A, 0x01211D00, 0x01211D20, 0x01211D40, 0x01213AC0, 0x01213AD9, 0x01213B22, 0x01214AAA, 0x01214AB5, 0x01214ABD, 0x01215810, 0x01215818, 0x01215820, 0x01215910, 0x01215918, 0x01215920, 0x0121592B, 0x01215943, 0x0121594E, 0x01215960, 0x01215972, 0x01215984, 0x01215996, 0x012159A8, 0x012159BA, 0x012159CC, 0x012159E1, 0x012159E9, 0x012159F4, 0x01215A10, 0x01215DB0, 0x01215DBB, 0x01215DC6, 0x01215DD8, 0x01215DE3, 0x01215DEE, 0x01215DF6, 0x01215DFE, 0x01215E06, 0x0121162E, 0x01211639, 0x01211647, 0x01211652, 0x0121165D, 0x01211668, 0x01213262, 0x0121326D, 0x012143D5, 0x012143E7, 0x012143F2 (unwind rows that include a source of this kit) | those of the source |
| the other 40 | none |

The landed tests of the 62 unwind rows that include a source of this kit pass on their new objects. 0x00C3A7D0 also stands in C_NTEXT_10; what that kit changes stays there.

## 3. Not checked, and open work

- Classes that rows keep for themselves, with the result of one try with the shared header:

| Row | Class | Shared header | First error of the try |
|---|---|---|---|
| 0x00C44A90 | CAmbientEmitter and its owner | libpk/CAmbientEvent.h | C2011: 'PKCDeferredBank' : 'class' type redefinition |
| 0x00C4B270 | PKCBufferedReader | libpk/PKCBufferedReader.h | C2065: 'm_pBufferMemory' : undeclared identifier |
| 0x00C4B300 | PKCBufferedReader, the segment and the source | libpk/PKCBufferedReader.h | C2511: 'PKCBufferedReader::PKCBufferedReader(void *,const SStreamSegment &)' : overloaded member function not found in 'PKCBufferedReader' |
| 0x00C47F10 | the reply mailboxes, the one-word answers to close and exit | none has them | - |
| 0x00C11D00 | `CAudioDevice`, the class of the landed 0x00C1C0B0 | none has it | - |

- The deliberate errors that no test catches, with the reason:

| Row | Place | Error | Why |
|---|---|---|---|
| 0x00C16050 | +0x0 | `push -1, constant` | unreachable: the state is written again before the first call |
| 0x00C16820 | +0x53 | `and ecx, 3, constant` | same result: a text of two-byte characters never leaves an odd number of bytes |
| 0x00C168B0 | +0x0 | `push -1, constant` | unreachable: the state is written again before the first call |
| 0x00C16900 | +0x0 | `push -1, constant` | unreachable: the state is written again before the first call |
| 0x00C169D0 | +0x103 | `jbe 0x114, constant` | unreachable: the test before it has already excluded 0 |
| 0x00C16B10 | +0x0 | `push -1, constant` | unreachable: the state is written again before the first call |
| 0x00C354A0 | +0x0 | `push -1, constant` | unreachable: the state is written again before the first call |
| 0x00C47F10 | +0x2F9 | `lea ecx, [ecx], displacement` | filler between the last `ret` and the jump table, never run |
| 0x00C48220 | +0x0 | `push -1, constant` | unreachable: the state is written again before the first call |
| 0x00C48290 | +0x0 | `push -1, constant` | unreachable: the state is written again before the first call |
| 0x00C4B270 | +0x0 | `push -1, constant` | unreachable: the state is written again before the first call |

- The landed test of 0x01215DBB calls the queue `PKCReadRequestQueue` in a model of its own; `reloc_bindings.tsv` has a line for that name from an older text of 0x01215DB0. No source uses it.
- The shared `PKCBufferedReader` has 0x48 bytes without names in front, where 0x00C4B270 and 0x00C4B300 read twelve members and the queue; `CAmbientEmitter` of `libpk/CAmbientEvent.h` has a zone and a definition where 0x00C44A90 reads the owner and the volume, and that header has another class `PKCDeferredBank` than `libpk/CSoundAtmos.h`.
- `libpk/PKCWideString_00c16820.h` has no reader after this kit; it was not deleted.
- 0x00C2D420 still holds a strong copy of `GetCurrentInstance` 0x00C2D2B0, as at HEAD: its bytes need that body in the same file, and `#pragma auto_inline(off)` around it: without the pragma VC7.1 expands the body, 125 bytes, not 102.
- The test of 0x00C38A20 printed `AddTrigger_PASS`, a propagated name; it prints `00c38a20_TEST PASS` now, with the line for the catalog in `CATALOG_EDITS.tsv`.
- 0x00C49010, `Push` of the queue, still has the classes of its own text.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

NONAMELINE

## Copies that differ from their landed function at HEAD already

NEQOLD

## Landing
- Queue subject: `land: the decoder thread and the wide string of the sound library stand on shared classes (C_NSOUND_2)`
- Body: `The asynchronous decoder, its messages, queue and mailbox, and libpk's wide string had about twenty stand-in classes. They take one shared description each; the three class tables get the right function names. All names are descriptive. 76 rows and 12 headers change. No function changes a byte.`
