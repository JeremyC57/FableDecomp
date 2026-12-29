// CIntelligentPointer<CThingMarker>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingMarker@@@@QAE@PAVCThingMarker@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/65/CIntelligentPointer_CIntelligentPointer_0065e21e.cpp: the constructor stores vtable 0x0125A860, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingMarker@@@@` = CIntelligentPointer<CThingMarker>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065E21E, 31 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "engine/CThingMarker.h"
#pragma optimize("s", on)   // size-optimised TU, as the scalar deleting destructor that the table asks for
template CIntelligentPointer<CThingMarker>::CIntelligentPointer(CThingMarker*);
