// CIntelligentPointer<const CThingAICreature>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@$$CBVCThingAICreature@@@@QAE@PBVCThingAICreature@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/81/CIntelligentPointer_CIntelligentPointer_00812550.cpp: the constructor stores vtable 0x01264BAC, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@$$CBVCThingAICreature@@@@` = CIntelligentPointer<const CThingAICreature>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00812550, 32 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/CIntelligentPointer.h"
class CThingAICreature;
template <class T> CIntelligentPointer<T>::CIntelligentPointer(T* pointer) { SetPItem((CBaseObject*)pointer); }
template CIntelligentPointer<const CThingAICreature>::CIntelligentPointer(const CThingAICreature*);
