# CODA3DSOURCE_DTOR: the deleting destructor of CCoda3DSource

## Names
- 00c3d0e0 ??1CCoda3DSource@@UAE@XZ (right at HEAD). Right at HEAD: GameCODA SDK 2.10 CodaContext.obj; landed by CX1_CODADTOR_1 with its descriptive line. Twin of sheet CODA2DSOURCE_DTOR.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 00c3d910 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CODA3DSOURCE_DTOR/src/00c3d910.cpp): the same array-new anchor, with the real class from the shared header; new self.

## Settled: do not decide again
- The define must not be FABLE_RETAIL_CCODA3DSOURCE_IMPLICIT_DTOR here: declared, the destructor stays a call and the anchor emits no copy of the home.
- Build it with CODA2DSOURCE_DTOR: one experiment settles both.

## Read or inferred
- Read: both rows, the header, the twin sheet.

STATUS: READY TO TRY (00c3d910: 87 bytes from the shared header class)
