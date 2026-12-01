# laymove.py: the R484-1 / NF565-1 layout gate for class-move rows

The original `laymove548.py` (NF548) was lost with a scratchpad. This is HP37's re-implementation (r2, 2026-12-01), accepted by the
coordinator under RHP37-2 (BRIEF_NF_BATCH.md) after a line-for-line calibration against saved laymove548 outputs: NF566 R1 23 / 23,
NF566 R2 2 / 2, HP36 u1 1 / 1 (specs: the `spec.tsv` / `spec_u1.tsv` files in `pending/2026-12-01_{nf566,hp36}_partial`, with their
source paths pointed at copies of those runs' orig / rows).

usage: `python3 laymove.py <spec.tsv> <out.tsv> <dumpdir> [--new-inc DIR] [--head-inc DIR]` (lane env sourced: it needs the VC7.1
include path). Members resolve through base subobjects; `-fdump-record-layouts-complete` is tried first and, when clang 18 crashes or
a record is missing, a forcing copy of the source is dumped with `-fdump-record-layouts` (mode written to `<dump>/<stem>_<key>.mode`).
A line counts only with numeric offsets: NO_FIELD / NO_RECORD means the gate is not met. Any change to this tool must re-pass the
calibration set before use.

r3 (RHP38-2, 2026-12-01): a member whose clang line ends in ` (empty)` (an empty-class member) is named like any member; before, it read
NO_FIELD. Calibration: r1 / r2 / u1 26 / 26 identical to the accepted r2 outputs, plus a 27th line (HP38's 0x004E284B `CFlammableDef
m_member`, an empty-class member): committed r2 NO_FIELD, r3 56 / 56 SAME_OFFSET. A base printed `(base) (empty)` still reads as a base.
