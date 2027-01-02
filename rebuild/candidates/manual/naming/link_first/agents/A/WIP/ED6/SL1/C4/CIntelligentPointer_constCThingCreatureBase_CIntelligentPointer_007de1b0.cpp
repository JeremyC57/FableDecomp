// CIntelligentPointer<const CThingCreatureBase>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/7d/CIntelligentPointer_CIntelligentPointer_007de1b0.cpp: the constructor stores vtable 0x0125AAEC, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@` = CIntelligentPointer<const CThingCreatureBase>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x007DE1B0, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
template CIntelligentPointer<const CThingCreatureBase>::CIntelligentPointer();
