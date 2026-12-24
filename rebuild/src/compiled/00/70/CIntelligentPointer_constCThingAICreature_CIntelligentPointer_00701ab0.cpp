// CIntelligentPointer<const CThingAICreature>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@$$CBVCThingAICreature@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/70/CIntelligentPointer_CIntelligentPointer_00701ab0.cpp: the constructor stores vtable 0x01264BAC, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@$$CBVCThingAICreature@@@@` = CIntelligentPointer<const CThingAICreature>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00701AB0, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingAICreature;
template CIntelligentPointer<const CThingAICreature>::CIntelligentPointer();
