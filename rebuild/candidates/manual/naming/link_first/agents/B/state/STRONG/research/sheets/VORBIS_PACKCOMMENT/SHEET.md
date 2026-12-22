# VORBIS_PACKCOMMENT: libvorbis info.c: the static _vorbis_pack_comment and its caller in one unit

## Names
- 00c8e790 __vorbis_pack_comment@8 (right at HEAD). Right at HEAD: libvorbis 1.0.1 lib/info.c (vendor source, Vendor-proof line). A static cannot be bound from another object, so the caller 00c8ea70 has a member stand-in. In info.c both stand in this order.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00c8e790 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VORBIS_PACKCOMMENT/src/00c8e790.cpp): owner: the ungraded cdecl caller at the end is replaced by the real caller. Self unchanged.
- 00c8ea70 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VORBIS_PACKCOMMENT/src/00c8ea70.cpp): thin row of 00c8e790. Self unchanged (@vorbis_commentheader_out@8).

## Settled: do not decide again
- oggpack_buffer holds no array: /GS adds no cookie to 00c8ea70.
- libvorbis 1.0.1 of this build leaks the packer buffer here (no oggpack_writeclear): keep the text of the landed row.

## Read or inferred
- Read: both rows in full.
- Inferred: the static keeps its convention (opb in ecx, vc on the stack) with this caller: it did with the cdecl one.

STATUS: READY TO TRY (both rows; if the static changes, keep both callers in the owner file)
