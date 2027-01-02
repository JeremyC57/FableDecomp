// libogg::ogg_stream_reset(ogg_stream_state* os) -- Xiph libogg framing.c: rewind a 0x168-byte ogg_stream_state: clear its fill and lacing counters, header fill, e_o_s/b_o_s, pageno = -1, packetno and granulepos = 0; returns 0
// Vendor-proof: libogg-1.1.1(src/framing.c) @ogg_stream_reset@4 -- 70 bytes verified against Fable.exe 0x00C8D970
// Leaf: @ogg_stream_reset@4
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8D970, LTCG `__fastcall` (the Xiph API takes ecx/edx under the libpk link).
// Identity (sweep1, 2026-10-25; FINDINGS chunk 446 "renames only" list): the Xiph Ogg Vorbis decoder libpk links statically
//   ("Xiph.Org libVorbis I 20030909", agent446 NOTES.md); its thirteen stores are exactly the ogg_stream_state fields framing.c's ogg_stream_reset clears (body_fill +8, body_returned +0xc, lacing_fill/packet/returned +0x1c..+0x24, header_fill +0x144, e_o_s +0x148, b_o_s +0x14c, pageno = -1 +0x154, packetno +0x158, granulepos +0x160) over the 0x168-byte record ogg_stream_init 0x00C8CE20 zero-fills; returns 0 in eax.
//   Real source name (the Xiph API), not a descriptive one.
// Label correction: the landed row was SBufferedStreamState00c8d970::Reset, a propagated game-side name over an invented model.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8D9C0: both functions belong to libogg, src/framing.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /Gr).
#include "../src/compiled/00/c8/global_oggstreamresetserialno_00c8d9c0.cpp"
