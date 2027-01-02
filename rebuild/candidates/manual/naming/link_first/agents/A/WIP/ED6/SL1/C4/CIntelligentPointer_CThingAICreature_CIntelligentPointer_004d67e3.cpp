// CIntelligentPointer<CThingAICreature>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCThingAICreature@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/4d/CIntelligentPointer_CIntelligentPointer_004d67e3.cpp: the constructor stores vtable 0x0123E7E0, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingAICreature@@@@` = CIntelligentPointer<CThingAICreature>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D67E3, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)   // the deleting destructor beside the class table is compiled for size in Fable.exe (0x004D6931)
class CThingAICreature;
template CIntelligentPointer<CThingAICreature>::CIntelligentPointer();
