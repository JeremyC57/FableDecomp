// CIntelligentPointer<CThingObject>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCThingObject@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/71/CIntelligentPointer_CIntelligentPointer_00717f90.cpp: the constructor stores vtable 0x0125A858, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingObject@@@@` = CIntelligentPointer<CThingObject>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00717F90, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingObject;
template CIntelligentPointer<CThingObject>::CIntelligentPointer();
#pragma optimize("s", on)   // for the deleting destructor of the pointer that VC7.1 writes at the end of the unit: its home 0x0065D7BA is size code
