// sal_levelToGain(int level) -- GameCODA: 0 at or below -10000 mB (silence), else 10^(level / 2000)
// Leaf: ?sal_levelToGain@@YAMH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5C130, 109 bytes, __cdecl, float in st(0).
// Retail-asm: 0x00C5C165..0x00C5C194 `fld [esp+4] ; fmul [esp] ; frndint ; fst [esp+8] ; wait ; fld1 ; fscale ; fxch st(1) ; fstp [esp+10h] ; fld [esp+4] ; fmul [esp] ; fsub [esp+8] ; f2xm1 ; fadd [esp+18h] ; fmulp st(1),st ; fstp [esp+0Ch] ; wait` -- libpk's inline-assembly 2^x block (the landed retail_asm twin 0x00C40EE0, byte-identical); frndint, fscale and f2xm1 have no VC7.1 intrinsic form and the `wait`s are asm-only; the prologue test, the exponent and the two constants are C++.
// Name: GameCODA SDK 2.10, CODAApi.lib SalSw2DVoice.obj: a file static (one source; no PDB covers libpk). 0x00C54AE0 is the 3D voice file's own copy of
//   the same static.
// Callers: CSalSw2DVoice::Create 0x00C5C1B0 and CalcParams 0x00C5CA60 (twice), both of this file.
// TU: the unit of 0x00C5CA60 (thin row): a file static has no home outside its file.
#include "../src/compiled/00/c5/CSalSw2DVoice_CalcParams_00c5ca60.cpp"
