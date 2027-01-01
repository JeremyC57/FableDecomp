// CCodaContext::CreateEnvironment() -- take a free environment or allocate one, create its reverb and put it into the list; an error is reported and the object given back
// Leaf: ?CreateEnvironment@CCodaContext@@QAEPAVCCodaEnvironment@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3DDE0, 291 bytes, thiscall, plain `ret`.
// Identity: works on the list at +0x58 and its limit at +0x78; called by the EAX listener code 0x00C52980. GameCODA 2.10 SDK CODAApi.lib defines the symbol with the same calls in the same order.
// Option S thin row: the unit is the row of CCodaContext::Create 0x00C3DFD0.
#include "../src/compiled/00/c3/CCodaContext_Create_00c3dfd0.cpp"
