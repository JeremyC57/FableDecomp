# CXD_C8_WideCopy_1

Base: 48e4c0771ecf15f3ddc9fa3602aafd1fa610593f

Nine decisions and one dependent unwind. The tracker reports eight split_unknown and two standin. The pending check passed against 826 ledger lines, including AudioStorage, and both reservation checks passed for the kit and 15 physical records. No source changes, header claims, builds or measured moves.

## Evidence and limits

The typed assignment at 00c16970 takes an unsigned-short string and returns a class PKCWideString reference. Use that class tag for both copy signatures. Some AudioStorage helper declarations currently use a struct tag where the tag does not enter the decorated name. The copy constructor initializes both words and has unwind 01211d52. Assignment operates on an already constructed object. Both use the source buffer at 00c16800 before the same 00c16820 Assign. The SThemeRequest at 00c161a0 stores its wide name at +4. Its 00c2d260 reader still has a narrow declaration, to be aligned with the wide Setup decision in StreamInstance.

00c167e0 and 00c16800 each check the element count at +4 and call 00c16b10 with index zero. Both return null for empty storage. GetData and GetBuffer are descriptive spellings for the decoder and copy paths respectively. The machine code alone cannot distinguish the historical names. Preserve the separate 00c168a0 const Get and 00c16890 GetString forwarders as modeled by the two typed callers. No PDB or RTTI name found for these private implementations. Insufficient naming evidence for proven private spellings.

The 40h-byte queue element is SDecoderMessage in 00c49010 and 00c48e00. The consumer at 00c47f10 uses SDecoderRequest as its view of the same layout. The 1ch-byte SOpenArgs at +4 carries a file manager, a three-word reader descriptor, an eight-byte name and a reply mailbox. Compare 00c48d90's zero writes and construction at +10h with the inlined initialization at 00c48f30. Pop constructs its return record via 00c48770, including 00c16900. Push assigns an existing slot through 00c49100, including 00c16950. Keep the queue spelling consistent with PKCQueues and the open arguments consistent with DecoderRequests.

## Integration order

CX_C8_AudioStorage_1 owns binder work at 00c167e0, 00c16800, 00c16900, 00c16950 and 01211d52. This proposal follows those edits and leaves that proof intact. Refresh tracker, reservations and pending decisions after it lands. Coordinate 00c167b0 with AudioInterfaces, the 00c167c0 destructor with lane B, 00c2d260 and 00c2d5e0 with StreamInstance and the landed CASyncDecoder caller 00c47f10. Preserve the existing 00c2d5e0 self pending unwind disposition. Recheck both queue callers together with these copies.
