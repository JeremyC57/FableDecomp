// CIntelligentPointer<CThingDeadCreature>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingDeadCreature@@@@QAE@PAVCThingDeadCreature@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/93/CIntelligentPointer_CIntelligentPointer_00936750.cpp: the constructor stores vtable 0x0128B080, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingDeadCreature@@@@` = CIntelligentPointer<CThingDeadCreature>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00936750, 32 bytes.
// Model: the shared engine/CIntelligentPointer.h (retail branch), as the landed deleting destructor 0x008FEA41 of the same instantiation.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTHINGDEADCREATURE_SIZE_BODY
#include "fable_string.h"
#include "engine/CThingDeadCreature.h"
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<CThingDeadCreature>::CIntelligentPointer(CThingDeadCreature*);
