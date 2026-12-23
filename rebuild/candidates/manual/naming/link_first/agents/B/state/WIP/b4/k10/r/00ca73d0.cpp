// CBaseVideoRenderer::`scalar deleting destructor'(unsigned int) -- ~CBaseVideoRenderer 0x00CA7310, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCBaseVideoRenderer@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA73D0, 30 bytes, thiscall, `ret 4`; slot 3 of CBaseVideoRenderer's primary vftable 0x012BF5D8.
// Name: DirectShow BaseClasses (dxsdk-sum2004) renbase.cpp; the vendor object renbase.obj holds this function with these bytes, and the only
//   destructor it calls here is ??1CBaseVideoRenderer@@UAE@XZ.
// TU: VC7.1 emits it beside the vftable, in the unit that stores the vftable: ~CBaseVideoRenderer 0x00CA7310, included below with no code of its
//   own (Option S, the landed form of 0x00C3CB00 and 0x00C08790).
#include "../src/compiled/00/ca/CBaseVideoRenderer_CBaseVideoRenderer_00ca7310.cpp"
