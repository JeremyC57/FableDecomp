// CBaseInputPin::QueryInterface(REFIID riid, void** ppv) -- combase.h DECLARE_IUNKNOWN: forwarded to the pin's owner
// Leaf: ?QueryInterface@CBaseInputPin@@UAGJABU_GUID@@PAPAX@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA53C0, 15 bytes, __stdcall: `this` is the IPin part (+0x0C), the owner (CUnknown::m_pUnknown) is read at [this-8].
// Name: slot 0 of CRendererInputPin's IPin table 0x012BF3C0, where the vendor object renbase.obj has this symbol; the thunks 0x00CA6170 .. 0x00CA6190
//   and 0x00CA61A0 .. 0x00CA61C0 of the same class jump here. CDynamicOutputPin has its own three at 0x00CA96F0 .. 0x00CA9710.
// TU: inline in amfilter.h, so VC7.1 emits it with the vftable that holds it, in the unit of the constructor 0x00CA4F40, included below with no code of its own (Option S).
#include "../src/compiled/00/ca/CEnginePrimitiveTypeInfoDerived00ca4f40_CEnginePrimitiveTypeInfoDerived00ca4f40_00ca4f40.cpp"
