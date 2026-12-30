// CIntelligentPointer<CThingObject>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCThingObject@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/71/CIntelligentPointer_CIntelligentPointer_00717f90.cpp: the constructor stores vtable 0x0125A858, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingObject@@@@` = CIntelligentPointer<CThingObject>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00717F90, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingObject;
// Fidelity: scaffolding, not retail. VC7.1 writes the pointer's deleting destructor in the mode that stands behind the constructor: its home 0x0065D7BA is
// size code, while this constructor is speed code at a multiple of 16. The header engine/CIntelligentPointer_SizeDeletingDtor.h would make both size code.
template<> inline CIntelligentPointer<CThingObject>::CIntelligentPointer() {}
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template CIntelligentPointer<CThingObject>::CIntelligentPointer();
