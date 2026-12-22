# LIBPK_REGIONKEY: equality of the region lookup key, and the four comparators that call the key operators

## Names
- 00c466b0 ??8@YI_NABUSRegionLookupKey@@0@Z. Landed 00c466c0 is ??M@YI_NABUSRegionLookupKey@@0@Z and the constructor 00c46550 builds the same 12-byte key; 00c46c40 / 00c46c80 call 00c466b0 where 00c46c60 / 00c46ca0 call 00c466c0. libpk has no PDB: descriptive. In B's claim of today.

## Rows to edit (5; symbols and opt-ins: rows.tsv)
- 00c466b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_REGIONKEY/src/00c466b0.cpp): compare the positions (tail call of ??8@YI_NABVC2DVector@@0@Z 0x00C46DC0); new self.
- 00c46c40 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_REGIONKEY/src/00c46c40.cpp): the key is SRegionLookupKey.
- 00c46c60 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_REGIONKEY/src/00c46c60.cpp): the key is SRegionLookupKey.
- 00c46c80 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_REGIONKEY/src/00c46c80.cpp): the key is SRegionLookupKey. New self (the key is a parameter).
- 00c46ca0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LIBPK_REGIONKEY/src/00c46ca0.cpp): the key is SRegionLookupKey. New self (the key is a parameter).

## Settled: do not decide again
- The key stays a local model as in landed 00c466c0: no libpk header holds it.

## Read or inferred
- Read: all six bodies.

STATUS: READY
