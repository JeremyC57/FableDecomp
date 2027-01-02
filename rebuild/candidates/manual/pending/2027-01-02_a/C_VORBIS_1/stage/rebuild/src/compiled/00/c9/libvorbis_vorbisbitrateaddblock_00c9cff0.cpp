// libvorbis::vorbis_bitrate_addblock(vorbis_block* vb) -- bitrate.c: queue one encoded block for bitrate management: without binned queueing just park the single packet (swapping oggpack buffers); otherwise add the packet and its PACKETBLOBS bin sizes at the queue head, update the average tracker (per-bin byte accumulators, the floating average bin chosen by floater_interpolate within the slew limits, applied to the centre packets, the tail aged out), then the min/max limiter (stack the recent packets' per-bin bytes, when over/under the hard limits search a new limit with limit_sum and collapse the stack to it, then age the tail out and revise queue_actual), and finally mark what may be flushed; -1 when the queue is full
// Vendor-proof: libvorbis-1.0.1(lib/bitrate.c) @vorbis_bitrate_addblock@4 -- 2700 bytes verified against Fable.exe 0x00C9CFF0
// Leaf: @vorbis_bitrate_addblock@4
// Flags: /TC /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9CFF0, 2888 bytes, LTCG `extern "C" __fastcall` (vb in ecx, plain `ret`), ebp frame with
//   `and esp,-8` for the double locals. Callees: oggpack_get_buffer 0x00C91800 and oggpack_bytes 0x00C917B0 (`__fastcall`), the
//   bitrate.c statics BINBYTES 0x00C9CB40 (bm in eax, bin in edx, pos pushed), LACING_ADJUST 0x00C9CB60 (bytes in ecx),
//   floater_interpolate 0x00C9CB80 and limit_sum 0x00C9CC60 (bm in ebx), floor [0x01440100] (rint), __ftol2 0x00BFEA70, memmove
//   [0x01440144] cached in edi for the three FIFO shifts; the oggpack_buffer swaps are the memcpy intrinsic (`rep movsd`), the stack
//   blank is `rep stosd`. Caller: mapping0_forward 0x00C9EF90 (landed) at the end of a managed block.
// Identity (two sources): (1) the body is Xiph libvorbis 1.0.1 lib/bitrate.c vorbis_bitrate_addblock verbatim -- vb->vd (+0x40) ->
//   backend_state (+0x68) -> bms (+0x50), ci->bi (+0xD20), the 0x80000000 W flag in queue_actual, PACKETBLOBS/2 = 7.0, the
//   packetblob_markers deltas, the avgfloat slew clamp, the hardmax/hardmin limit searches and the 0x7fffffff actual masks; (2) the
//   landed mapping0_forward binds `@vorbis_bitrate_addblock@4` here and bitrate.c file order places it after vorbis_bitrate_managed
//   0x00C9CFD0 (landed) and before vorbis_bitrate_flushpacket. The catalog label "CLandscapeBackgroundDynamicBuildTemplate::
//   UpdateTerrainGrid" is a propagated error (libpk's Xiph block has no game classes).
// Extent note: the catalogued 2888-byte extent 0x00C9CFF0 holds TWO functions: vorbis_bitrate_addblock (2700 bytes, `ret` at 0x00C9DA7B)
//   and, after the int3 pad, bitrate.c's vorbis_bitrate_flushpacket 0x00C9DA80 (184 bytes), the last function of the file. Both are in
//   this TU; graded against the split extents (trim_oracle.tsv); the chunk oracle's row needs splitting at landing.
// Original libvorbis bitrate.c (libvorbis 1.0.1, unmodified function bodies); BSD-style terms in reference COPYING.
// Option S thin row (owner ruling 2026-11-24) of 0x00C9CC60: both functions belong to libvorbis 1.0.1, lib/bitrate.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /TC /Gr).
#include "../src/compiled/00/c9/libvorbis_limitsum_00c9cc60.cpp"
