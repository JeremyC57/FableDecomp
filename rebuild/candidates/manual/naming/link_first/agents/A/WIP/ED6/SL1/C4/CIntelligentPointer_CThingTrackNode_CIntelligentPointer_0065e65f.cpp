// CIntelligentPointer<CThingTrackNode>::CIntelligentPointer(const CIntelligentPointer<T>&) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingTrackNode@@@@QAE@ABV0@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/65/CIntelligentPointer_CIntelligentPointer_0065e65f.cpp: the constructor stores vtable 0x0125A89C, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingTrackNode@@@@` = CIntelligentPointer<CThingTrackNode>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(other.GetPItem()) @ 0x00A01B50/0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065E65F, 37 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)   // the deleting destructor beside the class table is compiled for size in Fable.exe (0x0065E17C)
class CThingTrackNode;
template CIntelligentPointer<CThingTrackNode>::CIntelligentPointer(const CIntelligentPointer<CThingTrackNode>&);
