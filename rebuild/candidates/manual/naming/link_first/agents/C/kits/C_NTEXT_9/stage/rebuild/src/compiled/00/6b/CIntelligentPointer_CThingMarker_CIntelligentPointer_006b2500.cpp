// CIntelligentPointer<CThingMarker>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCThingMarker@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/6b/CIntelligentPointer_CIntelligentPointer_006b2500.cpp: the constructor stores vtable 0x0125A860, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingMarker@@@@` = CIntelligentPointer<CThingMarker>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B2500, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingMarker;
// Order as in engine/CIntelligentPointer_SizeOwner.inl: the constructor keeps the command-line mode (a filler byte before 0x006B2500 shows its alignment of 16),
// the scalar deleting destructor that its table asks for takes the mode of the next declaration, size, as 0x0065D863. Fidelity: scaffolding, not retail.
template<> inline CIntelligentPointer<CThingMarker>::CIntelligentPointer() {}
#pragma optimize("s", on)
class CBaseObject;
#pragma optimize("", on)
template CIntelligentPointer<CThingMarker>::CIntelligentPointer();
