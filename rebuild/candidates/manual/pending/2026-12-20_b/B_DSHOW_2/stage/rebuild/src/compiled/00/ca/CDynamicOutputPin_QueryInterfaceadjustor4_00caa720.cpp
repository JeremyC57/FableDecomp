// CDynamicOutputPin::QueryInterface`adjustor{4}'() -- compiler-generated `[thunk]` in the IQualityControl vtable: move `this` from the IQualityControl sub-object (+0x10) to the IPin sub-object (+0x0C) and jump to the DECLARE_IUNKNOWN QueryInterface
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?QueryInterface@CDynamicOutputPin@@W3AGJABU_GUID@@PAPAX@Z -- 10 bytes verified against Fable.exe 0x00CAA720
// Leaf: ?QueryInterface@CDynamicOutputPin@@W3AGJABU_GUID@@PAPAX@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAA720, 10 bytes: `sub dword ptr [esp+4],4 ; jmp CDynamicOutputPin::QueryInterface (0x00CA96F0)`.
// Library: DirectShow BaseClasses (strmbase, DX9 SDK Summer 2004, BaseClasses/amfilter.cpp): vendor code. The vendor build of amfilter.cpp emits this
//   thunk as its own /Gy COMDAT, referenced only from ??_7CDynamicOutputPin@@6BIQualityControl@@@ slot 0 (the
//   table retail places at 0x012BF748); lib_verify.py proves the claim above (agent900 NOTES.md). The hand-written model now stands in
//   engine/CDynamicOutputPin.h, engine/CBaseOutputPin.h, engine/CBasePin.h and engine/CBaseVideoRenderer.h, with the destructor in the row 0x00CA9690 (owner: "Keep, label as library").
// Identity: IQualityControl slot 0 (cell 0x012BF748) of CDynamicOutputPin's IQualityControl table 0x012BF748 (slots 3/4 Notify / SetSink);
//   IQualityControl sits at +0x10 and IPin at +0x0C, so the DECLARE_IUNKNOWN QueryInterface (whose `this` is the IPin sub-object) is
//   reached through a `this -= 4` thunk. Its siblings 0x00CAA750..0x00CAA770 are the IPinFlowControl (-0x94) thunks (landed).
// Shape: as the landed 0x00CAA770: this TU defines the destructor 0x00CA9690, so the vftables, and with them the thunk COMDATs, are emitted (amfilter.cpp).
// TU: the destructor's unit is included below with no code of its own (Option S).
#include "../src/compiled/00/ca/CDynamicOutputPin_CDynamicOutputPin_00ca9690.cpp"
