// CIntelligentPointer<CThingPhysical>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCThingPhysical@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/52/CIntelligentPointer_CIntelligentPointer_00525f10.cpp: the constructor stores vtable 0x01244DCC, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingPhysical@@@@` = CIntelligentPointer<CThingPhysical>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00525F10, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingPhysical;
template CIntelligentPointer<CThingPhysical>::CIntelligentPointer();
