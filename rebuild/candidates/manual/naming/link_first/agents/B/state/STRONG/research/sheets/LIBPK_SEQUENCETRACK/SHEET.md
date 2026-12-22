# LIBPK_SEQUENCETRACK: CSequenceTrack::Finish and its tail callee

## Names
- 00c36490 ?Finish@CSequenceTrack@@QAEXK@Z. Landed 00c36ea0 binds this spelling; libpk/CGridCursorOwners.h declares it. The body is a bare jump to 00c363e0 with the same this and argument. libpk has no PDB: descriptive. In B's claim of today.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00c36490 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_SEQUENCETRACK/src/00c36490.cpp): the shared class; new self.
- 00c363e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_SEQUENCETRACK/src/00c363e0.cpp): a member of the same class (its only reference is the jump from Finish); new self.

## Settled: do not decide again
- The header class ends at +0x14 and the receiver starts there: the cast in 00c363e0 avoids a new member. Adding the member to the header would change the size for the three landed includers.

## Read or inferred
- Read: both bodies, the header, the caller.

STATUS: READY TO TRY (00c363e0 must keep its 77 bytes with the cast)
