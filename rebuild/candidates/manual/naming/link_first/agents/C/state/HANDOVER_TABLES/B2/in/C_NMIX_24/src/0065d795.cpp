// CIntelligentPointer<CThingObject>::CIntelligentPointer(const CIntelligentPointer<T>&) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingObject@@@@QAE@ABV0@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/65/CIntelligentPointer_CIntelligentPointer_0065d795.cpp: the constructor stores vtable 0x0125A858, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingObject@@@@` = CIntelligentPointer<CThingObject>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(other.GetPItem()) @ 0x00A01B50/0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065D795, 37 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
class CThingObject;
template CIntelligentPointer<CThingObject>::CIntelligentPointer(const CIntelligentPointer<CThingObject>&);
#pragma optimize("s", on)   // for the deleting destructor of the pointer that VC7.1 writes at the end of the unit: its home 0x0065D7BA is size code
