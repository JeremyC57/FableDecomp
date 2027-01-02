// CIntelligentPointer<const CThingGameObject>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@$$CBVCThingGameObject@@@@QAE@PBVCThingGameObject@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/69/CIntelligentPointer_CIntelligentPointer_0069c450.cpp: the constructor stores vtable 0x0125C29C, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@$$CBVCThingGameObject@@@@` = CIntelligentPointer<const CThingGameObject>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069C450, 32 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
class CThingGameObject;
template CIntelligentPointer<const CThingGameObject>::CIntelligentPointer(const CThingGameObject*);
