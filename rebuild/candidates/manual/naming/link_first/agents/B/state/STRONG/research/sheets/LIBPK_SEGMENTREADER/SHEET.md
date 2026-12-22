# LIBPK_SEGMENTREADER: libpk CBufferedRangeReader / CSegmentFile members that were `_Forward` rows

## Names
- 00c3a9d0 ??1CBufferedRangeReader@@QAE@XZ. libpk/CSegmentFile.h declares the classes and members (libpk has no PDB: descriptive names); landed 00c3aa50 (SetRange) binds the same class, 00c16f00 and 00c30f60 bind ?GetPosition@CSegmentFile@@QAEKXZ at 00c2da10. 00c3aa40 reads +0x70 / +0x78, members of the range reader, and 00c2da10 tail-calls it. 00c3aa40 is not in the 586 list: claim it. The other three are in B's claim of today.
- 00c3aa30 ?GetCount@CBufferedRangeReader@@QBEKXZ. libpk/CSegmentFile.h declares the classes and members (libpk has no PDB: descriptive names); landed 00c3aa50 (SetRange) binds the same class, 00c16f00 and 00c30f60 bind ?GetPosition@CSegmentFile@@QAEKXZ at 00c2da10. 00c3aa40 reads +0x70 / +0x78, members of the range reader, and 00c2da10 tail-calls it. 00c3aa40 is not in the 586 list: claim it. The other three are in B's claim of today.
- 00c3aa40 ?GetPosition@CBufferedRangeReader@@QBEKXZ. libpk/CSegmentFile.h declares the classes and members (libpk has no PDB: descriptive names); landed 00c3aa50 (SetRange) binds the same class, 00c16f00 and 00c30f60 bind ?GetPosition@CSegmentFile@@QAEKXZ at 00c2da10. 00c3aa40 reads +0x70 / +0x78, members of the range reader, and 00c2da10 tail-calls it. 00c3aa40 is not in the 586 list: claim it. The other three are in B's claim of today.
- 00c2da10 ?GetPosition@CSegmentFile@@QAEKXZ. libpk/CSegmentFile.h declares the classes and members (libpk has no PDB: descriptive names); landed 00c3aa50 (SetRange) binds the same class, 00c16f00 and 00c30f60 bind ?GetPosition@CSegmentFile@@QAEKXZ at 00c2da10. 00c3aa40 reads +0x70 / +0x78, members of the range reader, and 00c2da10 tail-calls it. 00c3aa40 is not in the 586 list: claim it. The other three are in B's claim of today.

## Rows to edit (4; symbols and opt-ins: rows.tsv)
- 00c3a9d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_SEGMENTREADER/src/00c3a9d0.cpp): the range reader's destructor (its one member is destroyed); new self.
- 00c3aa30 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_SEGMENTREADER/src/00c3aa30.cpp): the shared member; new self.
- 00c3aa40 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_SEGMENTREADER/src/00c3aa40.cpp): port from the local CSegmentFile model to the shared class; new self.
- 00c2da10 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_SEGMENTREADER/src/00c2da10.cpp): the shared member; new self.

## Settled: do not decide again
- ~PKCBufferedReader stands in libpk/PKCBufferedReader.h line 24; if it is under another opt-in than the one in the draft of 00c3a9d0, take that one.

## Read or inferred
- Read: the four bodies, the two headers, the binders.

## Check against the present HEAD (SR26)
- No source or table line changed since; no row is held. All callers of the four rows bind the final names already.
- FABLE_RETAIL_CBUFFEREDRANGEREADER_GETPOSITION is not in libpk/CSegmentFile.h yet: the kit writes it (text in tables.tsv).
- Build in one kit with LIBPK_REGIONKEY (5) and LIBPK_SEQUENCETRACK (2).

STATUS: READY TO TRY (compile all four)
CHECKED AT 5af3fec296
