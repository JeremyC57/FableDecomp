// CIntelligentPointer<CThingGameObject>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingGameObject@@@@QAE@PAVCThingGameObject@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/8b/CIntelligentPointer_CIntelligentPointer_008bd550.cpp: the constructor stores vtable 0x0127B4D8, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingGameObject@@@@` = CIntelligentPointer<CThingGameObject>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x008BD550, 32 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/CIntelligentPointer.h"
class CThingGameObject;
template <class T> CIntelligentPointer<T>::CIntelligentPointer(T* pointer) { SetPItem((CBaseObject*)pointer); }
template CIntelligentPointer<CThingGameObject>::CIntelligentPointer(CThingGameObject*);
