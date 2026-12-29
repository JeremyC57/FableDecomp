// CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/4d/CIntelligentPointer_CIntelligentPointer_004d67a6.cpp: the constructor stores vtable 0x0123E7D8, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingCreatureBase@@@@` = CIntelligentPointer<CThingCreatureBase>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D67A6, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThingCreatureBase;
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)

template CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer();
