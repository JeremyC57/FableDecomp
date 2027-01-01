// CCodaContext::SetError(int error) -- keep the first error of the sound library in CODA_Error 0x0143BB48 and hand it to the error callback (+0x7c)
// Leaf: ?SetError@CCodaContext@@QAEXH@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3D090, 35 bytes, thiscall, `ret 4`.
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj (one source); every caller passes CODA 0x0143BB58 and an error number.
// Option S thin row: the unit is the row of CCodaContext::Create 0x00C3DFD0.
#include "../src/compiled/00/c3/CCodaContext_Create_00c3dfd0.cpp"
