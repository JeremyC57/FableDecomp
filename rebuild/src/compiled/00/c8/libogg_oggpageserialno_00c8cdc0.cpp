// libogg::ogg_page_serialno(ogg_page* og) -- Xiph libogg framing.c: the page serial number, header bytes 14..17 little-endian
// Vendor-proof: libogg-1.1.1(src/framing.c) @ogg_page_serialno@4 -- 29 bytes verified against Fable.exe 0x00C8CDC0
// Leaf: @ogg_page_serialno@4
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8CDC0, LTCG `__fastcall` (the Xiph API takes ecx/edx under the libpk link).
// Identity (sweep1, 2026-10-25; FINDINGS chunk 446 "renames only" list): the Xiph Ogg Vorbis decoder libpk links statically
//   ("Xiph.Org libVorbis I 20030909", agent446 NOTES.md); it assembles og->header[14..17] (+0xe..+0x11) little-endian; it sits between ogg_page_bos/eos/granulepos 0x00C8CD00..0x00C8CD30 and ogg_page_pageno 0x00C8CDE0 (agent446, MATCH), the framing.c order.
//   Real source name (the Xiph API), not a descriptive one.
// Label correction: the landed row was global CEngineWeatherRenderer::SetDebugBoxColour1, a propagated game-side name over an invented model.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8D690: both functions belong to libogg, src/framing.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c8/libogg_oggstreampagein_00c8d690.cpp"
