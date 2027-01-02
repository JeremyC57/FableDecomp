// libogg::ogg_stream_packetpeek(ogg_stream_state* os, ogg_packet* op) -- Xiph framing.c: look at the next packet without consuming it (_packetout with adv = 0)
// Vendor-proof: libogg-1.1.1(src/framing.c) @ogg_stream_packetpeek@8 -- 12 bytes verified against Fable.exe 0x00C8DB20
// Leaf: @ogg_stream_packetpeek@8
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8DB20, 12 bytes, a TU-local static (or API) of the same library file as the landed
//   row 0x00C8DB10. Shape (retry1): parked as an "LTCG custom register convention" gap; the landed host TU already holds this
//   function's real body inside `extern "C" { static __declspec(noinline) }` beside its real caller, and graded with this
//   leaf it matches retail as is (VC7.1 /O2 picks the private convention itself). The source is the host TU verbatim.
// Retail: Fable.exe 0x00C8DB10, 12 bytes (`mov eax,ecx; push 1; mov ecx,edx; call 0x00C8D9D0; ret`).
// Library: libpk statically links Xiph libogg 1.1 / libvorbis (post-1.0.1 CVS), compiled as C with /Gr (extern "C" __fastcall).
// Identity: framing.c `int ogg_stream_packetout(os,op){ return _packetout(os,op,1); }` and its twin ogg_stream_packetpeek
//   0x00C8DB20 (`push 0`) right after it, both forwarding to the file-static _packetout 0x00C8D9D0 (lacing_returned +0x24 vs
//   lacing_packet +0x20, the 0x400 gap bit, packetno +0x158, granule_vals +0x14 -- framing.c's body). Callers: vorbisfile
//   _fetch_and_process_packet etc. (`lea ecx,[vf+0x78]` = &vf->os). The catalog label `std::_Dest_val<...CFlash>` is propagated.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8D9D0: both functions belong to libogg, src/framing.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /Gr).
#include "../src/compiled/00/c8/libogg_packetout_00c8d9d0.cpp"
