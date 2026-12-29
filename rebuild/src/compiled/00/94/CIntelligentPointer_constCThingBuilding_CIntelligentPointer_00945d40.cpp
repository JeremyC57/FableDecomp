// CIntelligentPointer<const CThingBuilding>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@$$CBVCThingBuilding@@@@QAE@PBVCThingBuilding@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/94/CIntelligentPointer_CIntelligentPointer_00945d40.cpp: the constructor stores vtable 0x01292CFC, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@$$CBVCThingBuilding@@@@` = CIntelligentPointer<const CThingBuilding>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00945D40, 32 bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<const CThingBuilding>::CIntelligentPointer(const CThingBuilding*);
