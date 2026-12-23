// CDynamicOutputPin::Release`adjustor{148}'() -- compiler-generated `[thunk]` in CDynamicOutputPin's IPinFlowControl vtable: move `this` from the IPinFlowControl sub-object (+0xA0) to the IPin sub-object (+0x0C) and jump to the DECLARE_IUNKNOWN Release
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?Release@CDynamicOutputPin@@WJE@AGKXZ -- 13 bytes verified against Fable.exe 0x00CAA770
// Leaf: ?Release@CDynamicOutputPin@@WJE@AGKXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAA770, 13 bytes: `sub dword ptr [esp+4],94h ; jmp CDynamicOutputPin::Release (0x00CA9710)`.
// Identity: IPinFlowControl slot 2 (cell 0x012BF740) of CDynamicOutputPin's IPinFlowControl table 0x012BF738 (slot 3 is the
//   landed CDynamicOutputPin::Block 0x00CAC920); 0xA0 - 0x0C = 0x94 is the distance between the two bases. Its siblings
//   0x00CAA750 / 0x00CAA760 are the QueryInterface / AddRef thunks; 0x00CAA720..0x00CAA740 are the IQualityControl (-4) ones.
// Shape: VC7.1 emits the adjustor thunks with the class's vftable; this TU defines the destructor 0x00CA9690, so the vftables, and with them the thunk
//   COMDATs, are emitted. The hand-written model now stands in engine/CDynamicOutputPin.h, engine/CBaseOutputPin.h, engine/CBasePin.h and engine/CBaseVideoRenderer.h, with the destructor in the row 0x00CA9690.
// TU: the destructor's unit is included below with no code of its own (Option S).
#include "../src/compiled/00/ca/CDynamicOutputPin_CDynamicOutputPin_00ca9690.cpp"
