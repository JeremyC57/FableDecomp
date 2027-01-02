// CIntelligentPointer<CThingAICreature>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingAICreature@@@@QAE@PAVCThingAICreature@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/50/CIntelligentPointer_CIntelligentPointer_0050f3f0.cpp: the constructor stores vtable 0x0123E7E0, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingAICreature@@@@` = CIntelligentPointer<CThingAICreature>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0050F3F0, 32 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32     // the deleting destructor 0x004D6931 is compiled for size
#include "engine/CIntelligentPointer.h"
class CThingAICreature;
template CIntelligentPointer<CThingAICreature>::CIntelligentPointer(CThingAICreature*);
