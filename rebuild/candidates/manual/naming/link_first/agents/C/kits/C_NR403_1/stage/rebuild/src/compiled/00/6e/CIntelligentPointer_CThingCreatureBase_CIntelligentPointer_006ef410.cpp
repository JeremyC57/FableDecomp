// CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(const CIntelligentPointer<T>&) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@ABV0@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/6e/CIntelligentPointer_CIntelligentPointer_006ef410.cpp: the constructor stores vtable 0x0123E7D8, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingCreatureBase@@@@` = CIntelligentPointer<CThingCreatureBase>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(other.GetPItem()) @ 0x00A01B50/0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EF410, 37 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // the deleting destructor as in its home 0x004D6915, built for size
class CThingCreatureBase;
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(const CIntelligentPointer<CThingCreatureBase>&);
