// libvorbis::_ve_envelope_search(vorbis_dsp_state* v) -- envelope.c encoder: run _ve_amp over every new search step of every channel, mark pre/post-echo triggers, then scan the marks from the cursor to decide whether the next block must be short (1), long (0) or needs more data (-1)
// Vendor-proof: libvorbis-1.0.1(lib/envelope.c) @_ve_envelope_search@4 -- 541 bytes verified against Fable.exe 0x00C9E280
// Leaf: @_ve_envelope_search@4
// Flags: /TC /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9E280, 541 bytes, LTCG __fastcall (v in ecx, plain `ret`).
// Identity (two sources): (1) bound `@_ve_envelope_search@4` already; it calls realloc (import 0x01440054) for ve->mark and
//   _ve_amp 0x00C9DD60 per channel; (2) the body: first = current/searchstep, last = pcm_current/searchstep - VE_WIN(4),
//   storage = last+VE_WIN+VE_POST(2), stretch clamped to VE_MAXSTRETCH*2 (24), mark[j+VE_POST]=0 and the ret&1/2/4 marks,
//   testW = centerW + blocksizes[W]/4 + blocksizes[1]/2 + blocksizes[0]/4, the cursor scan returning 1 / 0 / -1 --
//   envelope.c _ve_envelope_search verbatim, followed by _ve_envelope_mark 0x00C9E4A0. Catalog label "Mesh_ResizeDetail" is junk.
// Library: libvorbis 1.0.1 ("Xiph.Org libVorbis I 20030909") lib/envelope.c compiled as C (/TC /Gr) inside libpk; no
//   PDB/RTTI, so the names are the libvorbis ones. Bodies are the 1.0.1 envelope.c / envelope.h / scales.h text verbatim
//   (gitlab.xiph.org xiph/vorbis tag v1.0.1); min/max are VC <stdlib.h>'s macros, realloc the MSVCR71 import 0x01440054.
// Option S thin row (owner ruling 2026-11-24) of 0x00C9DD60: both functions belong to libvorbis 1.0.1, lib/envelope.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /TC /Gr).
#include "../src/compiled/00/c9/libvorbis_veamp_00c9dd60.cpp"
