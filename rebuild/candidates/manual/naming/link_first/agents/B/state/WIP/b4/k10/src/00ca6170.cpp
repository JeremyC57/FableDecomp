// CBaseInputPin::QueryInterface`adjustor{4}'() -- compiler-generated `[thunk]` in the IQualityControl vtable: move `this` from the IQualityControl sub-object (+0x10) to the IPin sub-object (+0x0C) and jump to the DECLARE_IUNKNOWN QueryInterface
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ?QueryInterface@CBaseInputPin@@W3AGJABU_GUID@@PAPAX@Z -- 10 bytes verified against Fable.exe 0x00CA6170
// Leaf: ?QueryInterface@CBaseInputPin@@W3AGJABU_GUID@@PAPAX@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA6170, 10 bytes: `sub dword ptr [esp+4],4 ; jmp CBaseInputPin::QueryInterface (0x00CA53C0)`.
// Library: DirectShow BaseClasses (strmbase, DX9 SDK Summer 2004, BaseClasses/renbase.cpp): vendor code. The vendor build of renbase.cpp emits this
//   thunk as its own /Gy COMDAT, referenced only from ??_7CRendererInputPin@@6BIQualityControl@@@ slot 0 (the
//   table retail places at 0x012BF3AC); lib_verify.py proves the claim above (agent900 NOTES.md). The hand-written model now stands in
//   engine/CRendererInputPin.h, engine/CBasePin.h and engine/CBaseVideoRenderer.h, with the constructor in the row 0x00CA4F40 (owner: "Keep, label as library").
// Identity: IQualityControl slot 0 (cell 0x012BF3AC) of CRendererInputPin's IQualityControl table 0x012BF3AC (slots 3/4 Notify 0x00CA8E70 /
//   SetSink 0x00CA8560); its IPin table 0x012BF3C0 starts with the same three targets (0x00CA53C0 / 0x00CA53F0 / 0x00CA5510) and
//   its IMemInputPin table 0x012BF388 with the landed `adjustor{140}` thunks 0x00CA61A0..0x00CA61C0 of the same CBaseInputPin
//   DECLARE_IUNKNOWN members. IQualityControl sits at +0x10 and IPin at +0x0C: a `this -= 4` thunk.
// Shape: CRendererInputPin (renbase.h: `class CRendererInputPin : public CBaseInputPin`) with its constructor 0x00CA4F40 defined in this TU, so its
//   vftables, and with them the thunk COMDATs, are emitted (renbase.cpp).
// TU: the constructor's unit is included below with no code of its own (Option S).
#include "../src/compiled/00/ca/CEnginePrimitiveTypeInfoDerived00ca4f40_CEnginePrimitiveTypeInfoDerived00ca4f40_00ca4f40.cpp"
