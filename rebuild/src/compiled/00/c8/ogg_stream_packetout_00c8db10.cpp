// ogg_stream_packetout(ogg_stream_state* os, ogg_packet* op) -- libogg framing.c: take the next whole packet out of the stream (advance)
// Vendor-proof: libogg-1.1.1(src/framing.c) @ogg_stream_packetout@8 -- 12 bytes verified against Fable.exe 0x00C8DB10
// Leaf: @ogg_stream_packetout@8
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe 0x00C8DB10, 12 bytes (`mov eax,ecx; push 1; mov ecx,edx; call 0x00C8D9D0; ret`).
// Library: libpk statically links Xiph libogg 1.1 / libvorbis (post-1.0.1 CVS), compiled as C with /Gr (extern "C" __fastcall).
// Identity: framing.c `int ogg_stream_packetout(os,op){ return _packetout(os,op,1); }` and its twin ogg_stream_packetpeek
//   0x00C8DB20 (`push 0`) right after it, both forwarding to the file-static _packetout 0x00C8D9D0 (lacing_returned +0x24 vs
//   lacing_packet +0x20, the 0x400 gap bit, packetno +0x158, granule_vals +0x14 -- framing.c's body). Callers: vorbisfile
//   _fetch_and_process_packet etc. (`lea ecx,[vf+0x78]` = &vf->os). The catalog label `std::_Dest_val<...CFlash>` is propagated.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8D9D0: both functions belong to libogg, src/framing.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /Gr).
#include "../src/compiled/00/c8/libogg_packetout_00c8d9d0.cpp"
