# NE3_CODAFREE_1: a GameCODA destructor frees with CodaFree

Built at 7b69e22e7e with `respell_batch.py prep / build` (hand row edits: `logs/edits.patch`). One row; the function bytes do not change.

**0x00C33120**, the destructor of the class with the table 0x012B4F74. Its object also emits the scalar deleting destructor, which called MSVCR71's `??3@YAXPAX@Z`; retail's (0x00C33170) calls CodaFree 0x00C3C370. The base class now derives from the shared CCodaObject (engine/CCodaObject.h), as in the landed row of 0x00C3C5C0, so its `operator delete` is CodaFree. **This changes behaviour**: memory from CodaMalloc was handed to the CRT's delete if the link took this object's copy.

0x00C3FD20, the second row of LIB_NAMES.tsv with this fault, needs no repair any more: every deleting destructor in the object compiled from the current tree calls CodaFree.

**Tests.** The test includes the row's source and runs it. 3 wrong bodies were tried, the earlier fault among them, and none passes (logs/mutants.log).

**Tracker.** No moves.

The class table 0x012B4F74 keeps one BAD slot, as at HEAD: 0x00C33170 is landed under a stand-in name.

## Landing
- Queue subject: `land: a GameCODA destructor frees with CodaFree (NE3_CODAFREE_1)`
- Body: `The deleting destructor of the row of 0x00C33120 calls CodaFree as retail's does.`
