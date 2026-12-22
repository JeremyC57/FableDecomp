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
- The key class is needed in five files, and C2DVector has a shared header: a local model is refused now (local_models.py). It moves into a NEW header, rebuild/include/libpk/SRegionLookupKey.h = hdr/SRegionLookupKey.h. 00c466c0 (landed, right name) is not edited.
- engine/C2DVector.h is taken without FABLE_RETAIL_C2DVECTOR: that branch has no operator== of its own, so 00c466b0 calls the free one (0x00C46DC0).

## Read or inferred
- Read: all six bodies.


## Check against the present HEAD (SR26)
- No source or table line changed since; no row is held. The callers of the two operators are the four rows 00c46c40, 00c46c60, 00c46c80 and 00c46ca0. The two tables 0x012B7DB0 / 0x012B7DF8 take 00c46c80 and 00c46ca0 under their new names.
- reloc_bindings: the line ??M@YI_NABVCUnprovenKey_00c46c40@@0@Z | 00c466c0 | 00c46c60 goes too (added to tables.tsv).
- Build in one kit with LIBPK_SEGMENTREADER and LIBPK_SEQUENCETRACK (together 11 rows, no common row, all small).
STATUS: READY TO TRY (compile the five)
CHECKED AT 5af3fec296
CHANGED 15:01 (main): edit ONLY the home 00c466b0. A's kit GEN_LIST_6 respells the four callers 00c46c40 00c46c60 00c46c80 00c46ca0 (same name, confirmed by A); they are released to A. Leave their table lines and say so in the README.
The new header libpk/SRegionLookupKey.h: check at build time whether GEN_LIST_6 has landed one for this struct; use that, otherwise bring hdr/SRegionLookupKey.h.
