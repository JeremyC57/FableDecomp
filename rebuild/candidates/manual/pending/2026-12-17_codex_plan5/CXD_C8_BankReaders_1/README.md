# CXD_C8_BankReaders_1

Base: 3fdab94f5526af1e5fe08b7206902af35131a240

## Scope

The load log, bank callbacks and parser cover 40 records. The pending check accepted 26 decisions against 275 ledger lines, including 17 split_unknown and nine standin records. The reservation check returned RESERVED_OK. Twelve more standin cleanups inherit their parent under RP-1. The detached string destructor and the memory stream's inherited alias remain in LEFT.tsv. No staged changes or header claims.

## Log and visitor

The 34h-byte log at 00c172f0 and 00c17640 follows libpk/CScriptHost.h. Its default constructor sets Valid at +30h. Its destructor drains CLoadMessage records, destroying each string at +4. The lower-level allocator constructor and destructor at 00c30dd0 and 00c30e20 only manage the tree. The two lifetimes mirror the driver and sample map owners and their concrete indexes at 00c3abf0 and 00c3b180. The proposed name CLoadMessageList identifies that inner lifetime. The allocator constructor receives PKCTRAllocator and the tree-only destructor is reached through slot 4 of 012b4cc0 at 00c30e73.

The table is shared. Its slot 10 is the typed traversal at 00c30be0. Slot 16 at 00c30ca0 was proposed as CLoadLog::TransferAllFrom. The flat CLoadLog declaration currently exposes those virtuals directly. Keep the existing transfer spelling and coordinate the list and owner declarations before applying this distinction. The decision does not claim a second vtable.

The two loaders call 00c308a0 at 00c17382 and 00c176b5. The helper checks slot 15 before it constructs a visitor with 012b4c28 at 00c308c2 and calls slot 10 at 00c308db. The visitor's callback 00c307d0 does nothing. Its slot 1 wrapper 00c30a50 calls the destructor at 00c30a40 which restores the pure 012b4c20. These two tables are separate from the typed forwarding adapter 012b4c70.

## Record factories

ReadBankData at 00c30f60 gives the same CBankData pointer to all three callbacks. The bank lists begin at +0, +10h and +20h according to libpk/CBankProcessor.h. Their outer CRecordList names follow BankTransfer. The first two local key operands retain the opaque pointer model at the reader and factory boundary. Neither constructor dereferences the key.

| Offset | Callback | Factory | Record constructor | Identifying fields |
| --- | --- | --- | --- | --- |
| +0 | 00c31230 | 00c312c0 | 00c3b900 | SSampleHeader, 20h bytes with filename, byte length, data offset, channels, format, rate and loop bounds |
| +10h | 00c313c0 | 00c31560 | 00c3baa0 | SDriverRecord, 30h bytes with sample, grouping, gain, pitch, flags, distance range and frequency divisor |
| +20h | 00c31660 | 00c31710 | 00c3b670 | CEventRecord, 0ch bytes with CString and two-word criteria array |

The last callback is registered through LoadCriteria. It looks up the key through slot 17, calls the factory on a miss at 00c316af, resizes storage at 00c316d1 and writes through checked indexing at 00c316e3. The constructor copy-constructs the key at 00c3b678. This agrees with the name and unsigned value array serialized at 00c3b7a0. VC71 reproduced all three keyed constructor and all three factory spellings.

## Application boundary and cleanups

The file wrapper follows libpk/PKCAutoFile.h. The parser and stream signatures follow 00c17940. The pure read and deleting slots of IDataStream at 012b4e00 correspond to the concrete slots 00c31eb0 and 00c32040 in 012b4e08. Application intersects the already reviewed metadata, typed list, transfer and record declarations. Coordinate those binders and the stream unwind alias before any source change.

| Parent | RP-1 cleanups |
| --- | --- |
| 00c30940 | 01213fb4, 01213fbc |
| 00c30dd0 | 01213ff0 |
| 00c30e20 | 01214010 |
| 00c312c0 | 01214090, 0121409b |
| 00c31560 | 012140b0, 012140bb |
| 00c31660 | 012140d0 |
| 00c31710 | 012140f0, 012140fb |
| 00c31810 | 01214110 |

## Additional address references

- 00c30840  `?AddError@CLoadLog@@QAEAAVCString@@XZ`  
  one-source:libpk/CScriptHost.h and 00c17260 metadata errors. The log allocates a 12-byte CLoadMessage, writes Error true, initializes Text at +4 and Sequence at +8, then adds it to the list. The returned string reference receives the error text.
- 00c308f0  `??0CLoadLog@@QAE@XZ`  
  one-source:libpk/CScriptHost.h and 00c172f0 local log. The default constructor initializes the embedded tree with no allocator, installs 012b4cc0 and marks Valid at +30h. The header specifies the 34h-byte owner.
- 00c30a70  `??_GCLoadMessageVisitor@@UAEPAXI@Z`  
  compiler. Base table 012b4c20 pairs the pure callback with this wrapper. It restores that table, tests the deletion mask and optionally frees the receiver. The concrete null visitor destructor resets the same base table.
- 00c31970  `??0PKSerialiseCParser@@QAE@PAUIDataStream@@@Z`  
  one-source:00c17940 CMemoryStream and 00c31960 IsReading. The reader constructor stores the supplied stream in the first word and clears the writer. The bank loader passes its local CMemoryStream as the IDataStream base. IsReading tests the same first word.
- 00c31d80  `??0PKCAutoFile@@QAE@PAVCAudioFile@@@Z`  
  one-source:libpk/PKCAutoFile.h and 00c172f0 metadata extraction. The one-word file owner is constructed from CAudioFile before the checked access. The header and caller agree on the typed pointer.
- 00c31d90  `??1PKCAutoFile@@QAE@XZ`  
  one-source:libpk/PKCAutoFile.h and 00c172f0 automatic cleanup. The same file owner releases its held object on exit. Its paired constructor and checked access identify the single pointer member.
- 00c31db0  `?GetChecked@PKCAutoFile@@QAEPAVCAudioFile@@XZ`  
  string:PKCAutoFile.cpp. The assertion path names the file owner. The caller at 00c172f0 and libpk/PKCAutoFile.h agree on the CAudioFile pointer returned to the metadata reader.
- 00c31e80  `??1IDataStream@@UAE@XZ`  
  one-source:00c17940 IDataStream declaration and 012b4e00. The body restores the pure read interface. The wrapper at 00c31e90 repeats the same store before optional deletion. CMemoryStream destruction restores this base after releasing its buffer.
- 00c31e90  `??_GIDataStream@@UAEPAXI@Z`  
  compiler. The second slot of 012b4e00 restores the interface table at 00c31e98 and conditionally frees the stream. The first slot is pure. These match the virtual destructor and abstract read in 00c17940.
- 012b4d40  `??_7CBankCriteriaReader@@6B@`  
  one-source:00c30f60 LoadCriteria and callback 00c31660. The stack reader holds CBankData and this single callback. The target keys the third list by name and copies unsigned values, distinct from the wave and sample record readers at 012b4d3c and 012b4d34.
