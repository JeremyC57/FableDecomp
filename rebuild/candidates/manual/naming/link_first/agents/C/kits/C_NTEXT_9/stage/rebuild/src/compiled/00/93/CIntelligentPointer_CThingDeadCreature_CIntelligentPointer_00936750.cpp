// CIntelligentPointer<CThingDeadCreature>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingDeadCreature@@@@QAE@PAVCThingDeadCreature@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/93/CIntelligentPointer_CIntelligentPointer_00936750.cpp: the constructor stores vtable 0x0128B080, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingDeadCreature@@@@` = CIntelligentPointer<CThingDeadCreature>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00936750, 32 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "engine/CThingDeadCreature.h"
#define FABLE_SIZE_OWNER_POINTEE CThingDeadCreature
#include "engine/CIntelligentPointer_SizeOwner.inl"   // the scalar deleting destructor that the table asks for is compiled for size
template CIntelligentPointer<CThingDeadCreature>::CIntelligentPointer(CThingDeadCreature*);
