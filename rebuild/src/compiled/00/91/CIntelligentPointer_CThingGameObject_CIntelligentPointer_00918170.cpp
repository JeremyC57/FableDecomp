// CIntelligentPointer<CThingGameObject>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCThingGameObject@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/91/CIntelligentPointer_CIntelligentPointer_00918170.cpp: the constructor stores vtable 0x0127B4D8, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingGameObject@@@@` = CIntelligentPointer<CThingGameObject>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00918170, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingGameObject;
template CIntelligentPointer<CThingGameObject>::CIntelligentPointer();
