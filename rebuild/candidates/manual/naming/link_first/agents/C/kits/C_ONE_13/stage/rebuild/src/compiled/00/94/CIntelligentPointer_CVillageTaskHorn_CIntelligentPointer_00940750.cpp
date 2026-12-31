// CIntelligentPointer<CVillageTaskHorn>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCVillageTaskHorn@@@@QAE@PAVCVillageTaskHorn@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/94/CIntelligentPointer_CIntelligentPointer_00940750.cpp: the constructor stores vtable 0x0128B0A8, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCVillageTaskHorn@@@@` = CIntelligentPointer<CVillageTaskHorn>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00940750, 32 bytes.
// Written as the template's own constructor (an explicit instantiation, pick-any in the object as every template member); the deleting
// destructor that the class table brings along is size-optimised by the scaffolding header, as its home.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CVILLAGETASKHORN
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CVillageTaskHorn
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"
#include "engine/CVillageTaskHorn.h"
template CIntelligentPointer<CVillageTaskHorn>::CIntelligentPointer(CVillageTaskHorn*);
