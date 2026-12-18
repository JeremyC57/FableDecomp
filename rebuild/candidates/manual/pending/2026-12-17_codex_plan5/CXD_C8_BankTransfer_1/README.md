# CXD_C8_BankTransfer_1

Base: ba029e26313eaf0b70acb744ba082ee798e1d442

## Scope

The three typed lists, their visitors and records, and the shared parser account for 39 rows. The pending check accepted 28 decisions against 48 ledger lines. The reservation check returned RESERVED_OK. Ten unwind rows inherit their parent spelling under RP-1. LEFT.tsv records one unresolved alias. No staged moves or header changes.

## Transfer paths

The retail call at 00c2ee8c invokes 00c31d40 and tests AL. The subsequent calls at 00c2ee98, 00c2eea5 and 00c2eeb2 invoke the three list transfers in the order shown below. Each tests AL. Both the read path and the visitor check the record transfer's AL result, including the driver record whose current self uses int for the full register write. Preserve the struct tag of PKSerialiseCParser from the bank metadata callers.

| Record | List transfer | Allocation | CString | Constructor | Record transfer | Write visitor table | Slots 0 and 1 |
|---|---|---|---|---|---|---|---|
| SSampleHeader | 00c2f7d0 | 20h | +04h | 00c3b930 | 00c3b850 | 012b497c | 00c2ed90, 00c2f3c0 |
| SDriverRecord | 00c2fa20 | 30h | +08h | 00c3baf0 | 00c3b970 | 012b4984 | 00c2edc0, 00c2f3f0 |
| CEventRecord | 00c2fc70 | 0ch | +00h | 00c3b690 | 00c3b7a0 | 012b498c | 00c2edf0, 00c2f420 |

The outer CRecordList owners follow 00c2eed0 and 00c2ef30. Their embedded CBankRecordList instances use the typed containers in libpk/CBankProcessor.h. The name CRecordTransferVisitor describes the parser pointer and failure state captured by each visitor. In each case the deleting wrapper's relative call at +3 identifies the ordinary destructor. An isolated VC71 declaration probe confirmed the template spellings.

## Application boundary

Coordinate parser declarations with the bank metadata work at 00c2ee80 and 00c31990. The three deleting wrappers are parked in D4 and 00c31b60, 00c31b70 and 00c31b80 include lane C bindings to the parser helper. Recheck the full caller set and register widths before landing.

Carry 01213ce0, 01213ceb and 01213cf3 with 00c2f7d0. Carry 01213d30, 01213d3b and 01213d43 with 00c2fa20. Carry 01213d80, 01213d8b and 01213d93 with 00c2fc70. Carry 01214e30 with 00c3b6b0. The 00c31b90 TransferString spelling collided with its own unwind at 01214154 under ONE_ADDRESS. Preserve it pending coordinator review of FuncInfo 0136deec.

## Additional address references

- 00c2ee20  `??0?$CRecordTransferVisitor@USSampleHeader@@@@QAE@PAUPKSerialiseCParser@@@Z`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. The write path at 00c2f935 creates this visitor for SSampleHeader. It installs 012b497c, stores the PKSerialiseCParser pointer and clears the failure word.
- 00c2ee40  `??0?$CRecordTransferVisitor@USDriverRecord@@@@QAE@PAUPKSerialiseCParser@@@Z`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. The write path at 00c2fb85 creates this visitor for SDriverRecord. It installs 012b4984, stores the PKSerialiseCParser pointer and clears the failure word.
- 00c2ee60  `??0?$CRecordTransferVisitor@UCEventRecord@@@@QAE@PAUPKSerialiseCParser@@@Z`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. The write path at 00c2fdd5 creates this visitor for CEventRecord. It installs 012b498c, stores the PKSerialiseCParser pointer and clears the failure word.
- 00c2f3b0  `??1?$CRecordTransferVisitor@USSampleHeader@@@@UAE@XZ`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. Table 012b497c slot 1 points to 00c2f3c0, whose +3 call reaches this destructor. It restores the abstract SSampleHeader visitor table 012b4964.
- 00c2f3e0  `??1?$CRecordTransferVisitor@USDriverRecord@@@@UAE@XZ`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. Table 012b4984 slot 1 points to 00c2f3f0, whose +3 call reaches this destructor. It restores the abstract SDriverRecord visitor table 012b496c.
- 00c2f410  `??1?$CRecordTransferVisitor@UCEventRecord@@@@UAE@XZ`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. Table 012b498c slot 1 points to 00c2f420, whose +3 call reaches this destructor. It restores the abstract CEventRecord visitor table 012b4974.
- 00c31960  `?IsReading@PKSerialiseCParser@@QAE_NXZ`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. The three list transfers test whether parser +0 holds a reader. Their nonzero branch allocates and reads records. Keep the canonical self.
- 00c31b30  `?Transfer@PKSerialiseCParser@@QAE_NPAXK@Z`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. The reader at +0 handles the data and size through slot 0. Otherwise ValidateWriter at 00c31a70 provides the writer for the same virtual operation. Preserve the existing member and replace the unrelated helper declarations in C's callers.
- 00c31b50  `?TransferSize@PKSerialiseCParser@@QAE_NPAK@Z`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. The fixed-size parser helper forwards its argument and 4 to Transfer. The list count path at 00c2f806 and version check at 00c31d40 both use it.
- 00c3b840  `??1SSampleHeader@@QAE@XZ`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. The failure path of 00c2f7d0 destroys the 20h-byte SSampleHeader allocated for the call at 00c2f860. It releases the CString at +04h.
- 00c3b960  `??1SDriverRecord@@QAE@XZ`  
  one-source:libpk/CBankProcessor.h and CBankData::Transfer at 00c2ee80. The failure path of 00c2fa20 destroys the 30h-byte SDriverRecord allocated for the call at 00c2fab0. It releases the CString at +08h.
