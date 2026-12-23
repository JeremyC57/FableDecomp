# B_DSHOW_3: the command queue, the list and two filter functions of the DirectShow base classes take their SDK names

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_DSHOW_3.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 59f1af8b3e9. Gated at 0fb93d404c. It needs no other open kit; B_DSHOW_1 and B_DSHOW_2 have landed. 47 rows: 28 function rows and 19 unwind funclet rows that only include a parent among them. rows.txt has six more, 0x00CAB770 and 0x00CAC300 with their funclets 0x01216FA0, 0x01216FA8, 0x012170C0 and 0x012170C8. They are not edited: they use an opt-in of engine/CBasePin.h to which the kit adds a line, so the builder proved them again.

**Problem.** Nine functions of strmbase were landed under stand-ins such as CEditControlCentre::InsertTrackNodeSorted and CAudioBank_00caabe0::ResumeAllSounds, and AmGetLastErrorToHResult was landed as an extern "C" name. Seven members of CBaseList were public in our declarations, which gives them other names than the library's protected ones. So their callers bound names that nothing defines.

**Names.** strmbase, DirectX SDK Summer 2004. Every new name is the one that `rebuild/oracles/vendor_signatures.tsv` gives for the address, found by the bytes of the library's object. The tracker counts them as proven, so the kit has no DESCRIPTIVE lines.

## Part 1: filters, position and errors

| Row | Name | Source file |
|---|---|---|
| 0x00CAAB30 | CBaseFilter::Stop | amfilter.cpp |
| 0x00CAABE0 | CBaseFilter::Pause | amfilter.cpp |
| 0x00CADC10 | CRendererPosPassThru::RegisterMediaTime | ctlutil.cpp |
| 0x00CADD00 | CRendererPosPassThru::GetMediaTime | keeps its name |
| 0x00CB0BC0 | AmGetLastErrorToHResult, C++ linkage | wxutil.cpp |
| 0x00CAB870, 0x00CAC400, 0x00CAC920 | CDynamicOutputPin | keep their names; they call 0x00CB0BC0 |
| 0x00CB1030 | CMsgThread::GetThreadMsg | keeps its name; its funclet bound a made-up lock class |

**CRendererPosPassThru has no shared header.** engine/CBaseVideoRenderer.h only names the class. So 0x00CADC10 declares it in the row, with the layout that the landed rows of the class use; before, the same record stood there as a made-up audio device.

**0x00CADD00 used a string where retail has a GUID.** The row passed the literal "ExecuteTask" at 0x012AA3F4, and landing logs had flagged it (LITERAL_DIFF). The 16 bytes there are the GUID {7B785574-8C82-11CF-BC0C-00AA00AC74F6}, which uuids.h defines as TIME_FORMAT_MEDIA_TIME. The row now declares that constant and binds `_TIME_FORMAT_MEDIA_TIME`.
Fable.exe refers to 0x012AA3F4 nine times: 0x00CADD5F and 0x00CADD84 in this row, and 0x00CADEBB, 0x00CADEE2, 0x00CADF2B, 0x00CADF5B, 0x00CADF82, 0x00CAE130 and 0x00CAE148 in code without rows. No other row refers to it, as a string or otherwise.

## Part 2: CCmdQueue

| Row | Name |
|---|---|
| 0x00CAF680 | CCmdQueue::New |
| 0x00CAF820 | CCmdQueue::Run |
| 0x00CAF890 | CCmdQueue::EndRun |
| 0x00CAFE90 | CCmdQueue::Insert |
| 0x00CAFF70 | CCmdQueue::Remove |
| 0x00CB0040 | CCmdQueue::SetSyncSource |
| 0x00CAF580, 0x00CAF750, 0x00CAF8F0, 0x00CAFA10 | destructor, SetTimeAdvise, GetDueCommand, GetCommandDueFor: keep their names |

All ten are functions of ctlutil.cpp and use one new header, engine/CCmdQueue.h. 0x00CAF680 now names the constructor of CDeferredCommand 0x00CAF230, whose row has had that name already.

**engine/CCmdQueue.h (new).** Our own declarations of CCmdQueue, CDeferredCommand, IDeferredCommand, CDispParams and CBaseDispatch, with only the members the rows need. ctlutil.h is the source of the names and of their order; no SDK text or comment is copied. Sizes are asserted: CDeferredCommand 0x50, CCmdQueue 0x70.

**Three bodies are written from the retail bytes and our own declarations, not from the SDK's text:**
- CCmdQueue::CheckTime (engine/CCmdQueue.h, FABLE_RETAIL_CCMDQUEUE_CHECKTIME, 0x00CAFA10 only): written from 0x00CAE170 and compiled alone it gives the bytes of 0x00CAE170. 0x00CAFA10 has it expanded; 0x00CAF8F0 calls the copy. 0x00CAE170 has no row.
- CBaseList::CNodeCache::RemoveFromCache (engine/CBaseList.h): expanded in AddTailI, AddHeadI, AddAfterI and AddBeforeI.
- CRefTime::operator+= (engine/CBaseVideoRenderer.h): expanded in 0x00CAF750 and 0x00CAFA10.

## Part 3: CBaseList

| Row | Name | Change |
|---|---|---|
| 0x00CB1380 | CBaseList::GetNextI | public to protected |
| 0x00CB13A0 | CBaseList::GetI | public to protected |
| 0x00CB13C0 | CBaseList::FindI | public to protected |
| 0x00CB1460 | CBaseList::AddTailI | public to protected |
| 0x00CB14D0 | CBaseList::AddHeadI | public to protected |
| 0x00CB15D0 | CBaseList::AddAfterI | public to protected |
| 0x00CB16A0 | CBaseList::AddBeforeI | public to protected |
| 0x00CB1540 | CBaseList::AddTail(CBaseList*) | keeps its name |
| 0x00CAAFC0 | CEnumPins::Next | keeps its name; calls FindI and AddTailI |

**0x00CB1380 and 0x00CB13A0 are include rows (Option S, OPTION_S.tsv).** 0x00CB1380 includes the source of 0x00CB1540, 0x00CB13A0 that of 0x00CB13C0. The homes stay strong. Evidence that each pair is one unit:
- 0x00CB1540 has GetNextI expanded and 0x00CB13C0 has GetI expanded, although neither is an inline function: cl can do that only when the body stands in the same source file.
- vendor_signatures.tsv gives all of them to one object, BaseClasses/wxlist.cpp.
- That file defines GetNextI, GetI, FindI, RemoveI, AddTailI, AddHeadI and AddTail in this order, and retail has them in the same order: 0x00CB1380, 0x00CB13A0, 0x00CB13C0, 0x00CB13F0, 0x00CB1460, 0x00CB14D0, 0x00CB1540.

**0x00CB0F10 is not in the kit.** It is on account A's list (NE3). It keeps its made-up binding to 0x00CB1380.

## All parts

**Shared headers.** Three landed headers, add-only opt-ins, off by default, and the new one:
- engine/CBaseList.h: FABLE_RETAIL_CBASELIST_POSITIONS (0x00CB13C0, 0x00CB1460, 0x00CB14D0, 0x00CB1540, 0x00CB15D0, 0x00CB16A0, and every user of engine/CCmdQueue.h).
- engine/CBaseVideoRenderer.h: FABLE_RETAIL_CREFTIME_ADD (users of engine/CCmdQueue.h).
- engine/CBasePin.h: IsConnected, under the existing FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS (0x00CAAB30, 0x00CAABE0). This opt-in has two other users, 0x00CAB770 and 0x00CAC300. Compiled with the old and the new header their objects are equal: every section, relocation and symbol, apart from the running numbers of cl's own labels.
- engine/CCmdQueue.h: the ten rows of part 2.

The asserts of engine/CBasePin.h and engine/CBaseList.h keep their HEAD line numbers (84 and 75, FABLE_STATIC_ASSERT_AT).
Include rows and funclet rows set what their parent sets.

**Funclet rows.** The 19 rows only include their parent. They get a `// Leaf:` and a `// Flags:` line and the parent's name in the first comment line. Their selves follow the parent (SELF_SYMBOLS.tsv, SELF_MULTI_OK.tsv, written by the builder). What each one calls was read against retail: the lock destructor in all of them is ~CAutoLock 0x00CA48C0, except in the four of 0x00CAF580 (~CCritSec 0x00CA4870, twice ~CGenericList<CDeferredCommand> 0x00CAEEA0, ~CAMEvent 0x00CB01B0) and in 0x012172A8 (operator delete 0x00BFE9BC).

**Copies.** No home goes from strong to pick-any. No row of the kit has a differing (NEQ) copy, neither at HEAD nor now. 0x00CAAFC0 defines its own strong copy of CEnumPins::Refresh, as at HEAD.

**Compiler flags.** No change. CATALOG_EDITS.tsv changes the module label of eleven rows.

**Link order.** On the open list are 0x00CAAB30, 0x00CAABE0, 0x00CADC10, 0x00CAF750, 0x00CB0BC0, 0x00CB1380, 0x00CB13A0, 0x00CB1460, 0x00CB1540 and 0x00CB16A0. The others are here because they call one of these under a made-up or public name, because they are declared in the same class and change with it (0x00CB13C0, 0x00CB14D0, 0x00CB15D0), or because of a wrong reference (0x00CADD00, 0x00CB1030).

**Tests.** Nine rows have new tests that link with the row's object: 0x00CAAB30, 0x00CAABE0, 0x00CADC10, 0x00CAF680, 0x00CAF820, 0x00CAF890, 0x00CAFE90, 0x00CAFF70, 0x00CB0040. Their pass lines are unchanged. The other rows keep their landed tests.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_DSHOW_3, the command queue, the list and two filter functions of the DirectShow base classes take their SDK names
- Body: 47 rows. CCmdQueue has a shared header and its functions their names; CBaseList's internal functions are protected, as in the library; 0x00CADD00 uses the GUID TIME_FORMAT_MEDIA_TIME instead of a string.
