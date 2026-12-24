// CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer(const CIntelligentPointer<T>&) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCVillageTaskBase@@@@QAE@ABV0@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/65/CIntelligentPointer_CIntelligentPointer_0065e37e.cpp: the constructor stores vtable 0x0125A8A4, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCVillageTaskBase@@@@` = CIntelligentPointer<CVillageTaskBase>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(other.GetPItem()) @ 0x00A01B50/0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065E37E, 37 bytes.
#pragma optimize("s", on)   // size-optimised TU, as the home of this instantiation's ??_G
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"
class CVillageTaskBase;
template CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer(const CIntelligentPointer<CVillageTaskBase>&);
