# LIBPK_RETURNEVENT: CSoundEventSet::ReturnEvent

## Names
- 00c21f30 ?ReturnEvent@CSoundEventSet@@QAEXPAVCSoundEvent@@@Z. Landed 00c21620 (the 30-method CSoundEvent unit) binds this spelling; libpk/CSoundEventSet.h declares it (FABLE_RETAIL_STATE_OWNER_PASS33) and has the event pool at +0x30. Callee 00c22820 calls the pool's virtual slot 0 (Return, libpk/PKCFrallocStatic.h) with the pointer and clears it. libpk has no PDB: descriptive.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 00c21f30 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_RETURNEVENT/src/00c21f30.cpp): the shared class; new self.

## Settled: do not decide again
- If the opt-in set does not compile (nested classes of the header), keep the pool define and drop FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32 together with FABLE_RETAIL_LIBPK_ACQUIRE_EVENT_PASS33: the pool model is then 0x14 bytes and the opt-in goes into that branch.

## Read or inferred
- Read: both bodies, the two headers.
- Inferred: the opt-in set.

STATUS: READY TO TRY (header opt-in set)
