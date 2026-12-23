// CSalReverb::`scalar deleting destructor'(unsigned int) -- ~CSalReverb 0x00C6AC20, then the GameCODA free hook 0x00C3C370 when bit 0 of the flags is set; returns this
// Leaf: ??_GCSalReverb@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AC30, 30 bytes, thiscall, `ret 4`; slot 0 of the vftable 0x012B95A8.
// Name: GameCODA SDK 2.10 CODAApi.lib SalBaseReverb.obj defines this symbol (one source, descriptive line).
// TU: VC7.1 emits it beside the vftable of CSalReverb, in the unit that constructs the base: the constructor 0x00C6AD70 of CSalBaseReverb, included below with
//   no code of its own (Option S). The destructor is only declared there, so the call to 0x00C6AC20 stays, as in retail.
#include "../src/compiled/00/c6/CSimpleMemoryPool_SetCapacity_00c6ad70.cpp"
