# CXD_D8_VisitorAdapters_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

## Scope

The common visitor and 22 typed stack adapters account for 46 decisions, with 23 split_unknown and 23 standin addresses. The pending check accepted 46 decisions against 66 ledger lines. The reservation check returned RESERVED_OK. No staged changes, header claims or open records in the listed units.

## Retail evidence

The list operation in each row uses the indicated stack table. I checked the table constant in each retail operation, both table entries, and the relative call at +3 in every deleting wrapper. The first slot is the same 17 bytes in every case. It loads the incoming reference from the stack, loads the typed visitor from this +4, dereferences the item reference, replaces the stack argument and jumps through slot 0 of the typed visitor. The second slot calls the ordinary destructor in the last column, which restores 012b1c90.

| Item type | ForEach | Stack table | Slot 0 | Slot 1 | Destructor |
|---|---|---|---|---|---|
| CAmbientChannel | 00c478e0 | 012b7ef0 | 00c47940 | 00c47960 | 00c47930 |
| CAmbientEmitter | 00c368c0 | 012b5130 | 00c36920 | 00c36940 | 00c36910 |
| CAmbientEvent | 00c45220 | 012b7c08 | 00c45280 | 00c452a0 | 00c45270 |
| CAmbientSource | 00c38070 | 012b52d8 | 00c380d0 | 00c380f0 | 00c380c0 |
| CAmbientTrigger | 00c47830 | 012b7ee8 | 00c47890 | 00c478b0 | 00c47880 |
| CEventRecord | 00c2fe20 | 012b4a68 | 00c2fe80 | 00c2fea0 | 00c2fe70 |
| CGridCursor | 00c2b180 | 012b4260 | 00c2b1e0 | 00c2b200 | 00c2b1d0 |
| CListItem | 00c0a0a0 | 012b1c88 | 00c0a120 | 00c0a140 | 00c0a0f0 |
| CLoadMessage | 00c30be0 | 012b4c70 | 00c30c40 | 00c30c60 | 00c30c30 |
| CPooledResource | 00c24320 | 012b3aac | 00c24380 | 00c243a0 | 00c24370 |
| CResourceEntry | 00c2b0d0 | 012b4258 | 00c2b130 | 00c2b150 | 00c2b120 |
| CSegment | 00c2ddf0 | 012b4780 | 00c2de50 | 00c2de70 | 00c2de40 |
| CSoundControl | 00c243d0 | 012b3ab4 | 00c24430 | 00c24450 | 00c24420 |
| CSoundEmitter | 00c2c0d0 | 012b4508 | 00c2c130 | 00c2c150 | 00c2c120 |
| CSoundEvent | 00c24480 | 012b3abc | 00c244e0 | 00c24500 | 00c244d0 |
| CSoundEventEntry | 00c24940 | 012b3ba0 | 00c249a0 | 00c249c0 | 00c24990 |
| CSoundResource | 00c2b030 | 012b4250 | 00c2b090 | 00c2b0b0 | 00c2b080 |
| CStreamBuffer | 00c24b40 | 012b3bf0 | 00c24ba0 | 00c24bc0 | 00c24b90 |
| SDriverIndexNode | 00c3adf0 | 012b5528 | 00c3ae50 | 00c3ae70 | 00c3ae40 |
| SDriverRecord | 00c2fbd0 | 012b4a60 | 00c2fc30 | 00c2fc50 | 00c2fc20 |
| SSampleHeader | 00c2f980 | 012b4a58 | 00c2f9e0 | 00c2fa00 | 00c2f9d0 |
| SSampleIndexNode | 00c3b380 | 012b5600 | 00c3b3e0 | 00c3b400 | 00c3b3d0 |

The item spellings and tags follow the corresponding PKCTRList ForEach methods in packages 02 through 04. Each type occurs once in the table above. An isolated VC71 declaration probe verified the template destructor and table spellings. libpk/PKCTRList.h describes the visitor that receives an opaque item and the typed callback it holds. The proposed PKCTRVisitorAdapter template represents the stack object between those two interfaces. The common PKCTRVisitor base at 012b1c90 has a pure first slot and the deleting destructor 00c0a100 in slot 1.

## Application boundary

Coordinate with the prior typed ForEach work, the shared header and the full set of T destructor owners. The original T symbol has 175 homes across several lanes. The slot 0 methods include parked rows. The g31 history for 00c2b090 and 00c45280 rejected address-based names. Preserve the typed owner at each site and recheck every emitted copy. This folder proposes no additional methods or virtual slots.
