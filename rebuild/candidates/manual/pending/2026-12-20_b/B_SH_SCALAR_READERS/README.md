# B_SH_SCALAR_READERS: every landed copy of CPersistTraits<long>::TransferBinaryIn equals its home 0x0040FE60

Account B link-first kit (B4, sheet scalar_readers, the `long` reader). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_SH_SCALAR_READERS.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). It follows B_BINARYIN_1, which did the same for `unsigned long`.
Built at 80bda05478. Gated at 84ebea3f79.

**Problem.** The home of the `long` reader is landed under a made-up name (`TransferBinaryIn_0040fe60`) with row-local stream classes. 41 landed rows use the real name: 13 only call it, and
28 emit a copy of their own, one of which a link would take. Fourteen of the 28 copies are size code (99 bytes, retail 129), one (0x006DCFA0) has two exits swapped, and fourteen are strong, so a link reports duplicate definitions.

**Fix.** The home is an explicit instantiation of the shared engine/CPersistTraits.h body and carries its name ?TransferBinaryIn@?$CPersistTraits@J@@QAEXAAVCMemoryDataInputStream@@AAJ@Z (FableWin.pdb 0x018981E0). The 20 other rows change so that their copy is pick-any and identical to it, and 0x004EC8C2 gets one word.
No function changes and no shared header is edited.

| Rows | Edit |
|---|---|
| 0x00469381 0x00472896 0x004E50C0 0x004E5A76 | the two optimize pragmas move after the last include, and FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES is on. A template copy takes the optimize state at the end of the file, an inline specialisation the state at its definition |
| 0x004E9642 | the pragmas move after the last include; FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION is added |
| 0x00463D18 0x0046FA94 0x004E52F0 0x004E5673 0x004E62CA 0x004E7A9F 0x004E9393 | the row-local stream, traits and map models go; each row is an explicit instantiation of GFSerialiseMapBinaryIn in engine/CPersistTraits.h, as the landed 0x0045C95A |
| 0x00632830 0x008008B0 | the strong specialisation (LONG_BINARY_BODY) is replaced by the inline one (SPEED_COPIES); READ_ISVALIDPOSITION is added |
| 0x00B22670 | LONG_BINARY_BODY is replaced by the generic template body (BINARYIN_BODY); SPEED_COPIES cannot be used beside this row's own `CPersistTraits<float>` class |
| 0x006DCFA0 | READ_ISVALIDPOSITION is added: its copy had the right size and two exits swapped |
| 0x0045C95A 0x00520670 0x00521620 | the row's own `<long>` specialisation becomes `inline`; in 0x0045C95A it moves before the size pragmas, next to the `<unsigned long>` one |
| 0x00466AA7 | keeps its row-local model. Its `<long>` specialisation becomes `inline` and speed code, and its Read tests the position through the shared header's IsValidPosition. The shared vector template would leave a differing copy of vector<long>::resize 0x004433F0 in this object |
| 0x004EC8C2 | holds no `long` reader. 0x004E9393 now emits CPersistTraits<EObjectAugmentationType>::TransferBinaryIn (home 0x00452D8E) pick-any, and this row held it strong; its specialisation becomes `inline`, and the copy is identical to the home |

**Copies of the home.** `logs/copies.txt`: the 20 copies in the kit's rows. `logs/definers.txt`: the eight other landed definers (0x0043151D 0x00524290 0x00524EC0 0x00614DA0 0x00762620 0x00B079B0 0x00B0D360 0x00B1A870), compiled and compared: all identical, no edit needed.

**Still open.** Five rows call the home through row-local stream classes and emit their copy under another symbol: 0x00463732 0x0046C3B9 0x00475AA6 0x006C9E40 0x006DBA50. They need ports of their own.
The list sizes 0x0042B636 and 0x0042B677 (sheet LISTSIZE_1) are left out: 0x0041E6D3 holds differing copies of both under the names they would take, and its code refers to them.
The float reader 0x0040EFB0 and the CDefIndex reader 0x00452335 follow in later kits (same sheet).

**Link order.** 0x0040FE60 is in LINK_BREAKING_OPEN, 0x00466AA7 and 0x00632830 are too. The other rows are in the kit because each emits a copy of the home: once the home is pick-any, gate step 6b stops on a strong or a differing copy.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Tests.** `logs/kit_tests.log`. The landed tests are unchanged. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SH_SCALAR_READERS, 22 rows, every copy of the long persist reader equals its home
- Body: 22 rows. CPersistTraits<long>::TransferBinaryIn 0x0040FE60 takes its FableWin.pdb name, and every landed copy of it is pick-any and equal to retail.
