# B_BINARYIN_1: every landed copy of CPersistTraits<unsigned long>::TransferBinaryIn equals its home

Account B link-first kit (B4, strong-copy rows; sheet scalar_readers, kit U). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_BINARYIN_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at c3e6f4f488. Gated at b74ed83542.

**Problem.** Six map, vector and thing readers define the unsigned long reader (home 0x0040F8A0, 129 bytes) strongly under its right name, four of them with other bytes (99, compiled for size). A seventh, 0x00632B90,
calls a pick-any copy that differs. In a link these are duplicate symbols, or the wrong body is taken.

**Fix (7 rows).**

| Rows | Change |
|---|---|
| 0x004312B4, 0x0046461D, 0x004648A1 | The shared templates of engine/CPersistTraits.h instead of a local model. The opt-in FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES gives the reader the settings of its home. |
| 0x0045C95A | The same shared templates. The unsigned long reader is inline and stands before the size pragmas. The long reader stays a strong copy, as at HEAD. |
| 0x00520670, 0x00521620 | The unsigned long reader is declared inline, so the copy is pick-any. |
| 0x00632B90 | The existing opt-in FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION, with which the inline Read has the form the home has. |

The home 0x0040F8A0 is pick-any already and is not edited. No header edit, no name changes.

**Not done here.** The long reader (home 0x0040FE60) has the same problem in about 25 landed rows, among them 0x0045C95A, 0x00520670 and 0x00521620. It needs one kit over all of them.

**Link order.** 0x0040F8A0 (wrong binding, strong copies elsewhere) and 0x00632B90 are listed in LINK_BREAKING_OPEN. The other six rows are not listed: each holds one of the strong copies that 0x0040F8A0 is listed for.

**Follow-up.** 0x004FDE80 still calls 0x0040F8A0 with pointer arguments (`...QAEXPAVCMemoryDataInputStream@@PAK@Z`); 0x005079C0 has the same spelling. They are not in this kit.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, and the pick-any copies that differ from retail (NEQ) at HEAD and now. Every row grades as at HEAD.
**Copies.** `logs/copies.txt`: comdat_cmp of the copy of 0x0040F8A0 in every row of this kit against the home's own object.

**Tests.** `logs/kit_tests.log`. The test texts are the landed ones.
**Moves.** None expected.

## Landing

- Queue subject: land: B_BINARYIN_1, seven readers share one copy of the unsigned long persist reader
- Body: 7 rows. The strong or differing copies of CPersistTraits<unsigned long>::TransferBinaryIn become pick-any copies equal to 0x0040F8A0, so a link has one body for it.
