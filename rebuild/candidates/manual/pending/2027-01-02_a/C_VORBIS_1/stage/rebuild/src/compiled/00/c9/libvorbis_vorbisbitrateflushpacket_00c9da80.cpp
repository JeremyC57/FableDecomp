// libvorbis::vorbis_bitrate_flushpacket(vorbis_dsp_state* vd, ogg_packet* op) -- bitrate.c: hand the encoder's next finished packet to the caller: in unmanaged mode the single parked packet (copied out, the queue emptied); in managed mode nothing (0) while the flush pointer has caught up with last_to_flush, else the packet at next_to_flush with its bytes trimmed to the chosen bitrate bin (the bin from queue_actual, the byte count summed from the packet's bin sizes), advancing the pointer round the queue; 1 when a packet was returned
// Vendor-proof: libvorbis-1.0.1(lib/bitrate.c) @vorbis_bitrate_flushpacket@8 -- 184 bytes verified against Fable.exe 0x00C9DA80
// Leaf: @vorbis_bitrate_flushpacket@8
// Flags: /TC /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9DA80, 184 bytes, LTCG `extern "C" __fastcall` (vd in ecx, op in edx, plain `ret`). No callees;
//   the two ogg_packet copies are the memcpy intrinsic (`rep movsd` of 8 dwords). Uncatalogued start: it sits inside the catalogued
//   2888-byte extent of vorbis_bitrate_addblock 0x00C9CFF0 (2700 bytes + int3 pad; trim_oracle.tsv splits it). Caller: vorbis_analysis /
//   vorbis_bitrate_flushpacket API users in libpk's encoder path (vorbis_analysis 0x00C90CB0 landed).
// Identity (two sources): (1) the body is Xiph libvorbis 1.0.1 lib/bitrate.c vorbis_bitrate_flushpacket verbatim -- vd->backend_state
//   (+0x68) -> bms (+0x50), the queue_binned test, the unmanaged single-packet path (queue_head +0x0C), next_to_flush (+0x50) ==
//   last_to_flush (+0x54) -> 0, queue_actual bin & 0x7fffffff, the bins-long byte sum, packetno fix-up; (2) bitrate.c file order: it is the
//   last function of the file, right after vorbis_bitrate_addblock 0x00C9CFF0.
// Option S thin row (owner ruling 2026-11-24) of 0x00C9CC60: both functions belong to libvorbis 1.0.1, lib/bitrate.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /TC /Gr).
#include "../src/compiled/00/c9/libvorbis_limitsum_00c9cc60.cpp"
