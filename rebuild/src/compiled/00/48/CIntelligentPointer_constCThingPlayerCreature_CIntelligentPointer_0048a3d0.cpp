// CIntelligentPointer<const CThingPlayerCreature>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@$$CBVCThingPlayerCreature@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/48/CIntelligentPointer_CIntelligentPointer_0048a3d0.cpp: the constructor stores vtable 0x01237F14, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@$$CBVCThingPlayerCreature@@@@` = CIntelligentPointer<const CThingPlayerCreature>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048A3D0, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingPlayerCreature;
template CIntelligentPointer<const CThingPlayerCreature>::CIntelligentPointer();
