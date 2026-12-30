// CIntelligentPointer<CThingObject>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingObject@@@@QAE@PAVCThingObject@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/65/CIntelligentPointer_CIntelligentPointer_0065e133.cpp: the constructor stores vtable 0x0125A858, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingObject@@@@` = CIntelligentPointer<CThingObject>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065E133, 31 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
class CThingObject;
#pragma optimize("s", on)   // size-optimised TU: push dword ptr [esp+8]
template CIntelligentPointer<CThingObject>::CIntelligentPointer(CThingObject*);
