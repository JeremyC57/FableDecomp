# PKCTR_ROTATE: PKCTRRedblackTree: the two rotations and InsertFixup under one class name

## Names
- 00c18a80 ?RotateLeft@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@@Z. DESCRIPTIVE (libpk is in no PDB). The class is libpk/PKCTRRedblackTree.h; landed 00c18c00 binds both rotations under these names.
- 00c18ad0 ?RotateRight@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@@Z. DESCRIPTIVE (libpk is in no PDB). The class is libpk/PKCTRRedblackTree.h; landed 00c18c00 binds both rotations under these names.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00c18a80 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PKCTR_ROTATE/src/00c18a80.cpp): drop the address suffixes (class, node, allocator, method); new self.
- 00c18ad0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PKCTR_ROTATE/src/00c18ad0.cpp): the same; new self.
- 00c18b20 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PKCTR_ROTATE/src/00c18b20.cpp): the same; new self. Its visible rotation bodies stay.

## Settled: do not decide again
- Token rename only: the code does not change. The two strong copies in 00c18b20 then have the names of the homes: they must be the same bytes, or the row becomes an Option S unit (owner 00c18a80, thin 00c18ad0 and 00c18b20).

## Read or inferred
- Read: the three rows, the header.

STATUS: WAITS (00c18a80 and 00c18ad0 are in flight at A: give A this sheet, or build it when they have landed)
