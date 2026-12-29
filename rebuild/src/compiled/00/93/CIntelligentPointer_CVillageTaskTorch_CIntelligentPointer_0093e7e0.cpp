// CIntelligentPointer<CVillageTaskTorch>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCVillageTaskTorch@@@@QAE@PAVCVillageTaskTorch@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/93/CIntelligentPointer_CIntelligentPointer_0093e7e0.cpp: the constructor stores vtable 0x0128B088, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCVillageTaskTorch@@@@` = CIntelligentPointer<CVillageTaskTorch>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093E7E0, 32 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGETASKTORCH
#include "engine/CVillageTaskTorch.h"
#define FABLE_SIZE_OWNER_POINTEE CVillageTaskTorch
#include "engine/CIntelligentPointer_SizeOwner.inl"   // the scalar deleting destructor that the table asks for is compiled for size
template CIntelligentPointer<CVillageTaskTorch>::CIntelligentPointer(CVillageTaskTorch*);
