# ISANALLY_FILTER: CThingFilter_IsAnAlly::operator(): the wrong caller of CTCEnemy::AreThingsAllies

## Names
- 0076d4f0 ?AreThingsAllies@CTCEnemy@@SI_NABVCThing@@0@Z (right at HEAD). Both PDBs.
- 006a7a40 ??RCThingFilter_IsAnAlly@@QBE_NABVCThing@@@Z. Both PDBs, and landed 00937420 and 00937690 bind it. Its 14 bytes are `AreThingsAllies(this->Thing, thing)`. Was the stand-in Cons_val. Claim it.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 006a7a40 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ISANALLY_FILTER/src/006a7a40.cpp): its real identity, over the shared engine/CTCEnemy.h spelling of the callee; new self.

## Settled: do not decide again
- CTCEnemy is a bodiless declaration, as in landed 0090f110; engine/CTCEnemy.h can be used instead if the checker warns.

## Read or inferred
- Read: the row, both binders, retail bytes.

STATUS: READY
