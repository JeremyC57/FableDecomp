// salFrameFloatToInt(int* pDest, const float* pfSource) -- libpk / GameCODA 2.10 SalFrame.cpp: round the 128 floats of pfSource to
//   nearest 32-bit integers in pDest, with SSE2 (cvtps2dq, 8 x 4 per loop) or SSE+MMX (cvtps2pi, 16 x 4, then emms) under a forced
//   round-to-nearest MXCSR (saved and restored), else the scalar FtoL loop; detects the CPU first when that has not been done.
// Leaf: _salFrameFloatToInt
// Retail-asm: 0x00C6B2B0 `cvtps2dq xmm0,[eax]` .. `movdqa [edx],xmm0` (the SSE2 loop, 0x00C6B27C..0x00C6B2F1) and 0x00C6B330
//   `cvtps2pi mm0,[eax]` .. `movq [edx],mm0` .. 0x00C6B357 `emms` (the SSE loop, 0x00C6B303..0x00C6B36A): the shared
//   libpk/SalFrameFloatToInt.h kernels (byte-matching path + FABLE_PORTABLE twin; their header records the original-asm proof and
//   the attempt tables). No asm in this row.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6B260, 315 bytes, __cdecl, plain `ret` (three epilogues), ebp frame with one local (the MXCSR
//   word at [ebp-4]); globals CSalCpuInfo::m_bInitialized 0x0143BC78, m_bHasSSE2 0x0143BC7D, m_bHasSSE 0x0143BC7C; callees
//   CSalCpuInfo::Initialize 0x00C52E40, FtoL 0x00C6B240.
// Identity: the GameCODA 2.10 SDK names it: CODAApi.lib and CODAApiDbg.lib both define the C symbol _salFrameFloatToInt in
//   SalFrame.obj (Sal\Win32\SalFrame.cpp), and the release member equals retail 0x00C6B260 outside relocations. One source (the
//   SDK; libpk has no PDB): registered in rebuild/oracles/descriptive_names.tsv.
// TU: Option S thin row. Retail's SalFrame.cpp also holds FtoL 0x00C6B240 and 0x00C6B490 (whose landed source this is): the scalar
//   loop keeps edx across `call FtoL`, which needs FtoL's body in the TU. The function is written in that owner source, included
//   below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern).
#include "../src/compiled/00/c6/global_ConvertFloat128BlockToIntInPlace_00c6b490.cpp"