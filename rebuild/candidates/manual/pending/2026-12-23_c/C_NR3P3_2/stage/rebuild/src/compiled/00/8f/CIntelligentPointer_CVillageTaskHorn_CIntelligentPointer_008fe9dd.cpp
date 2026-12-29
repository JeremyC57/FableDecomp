// CIntelligentPointer<CVillageTaskHorn>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCVillageTaskHorn@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/8f/CIntelligentPointer_CIntelligentPointer_008fe9dd.cpp: the constructor stores vtable 0x0128B0A8, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCVillageTaskHorn@@@@` = CIntelligentPointer<CVillageTaskHorn>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FE9DD, 18 bytes.
#pragma optimize("s", on)   // size-optimised TU, as the home of this instantiation's ??_G
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CVillageTaskHorn;
template CIntelligentPointer<CVillageTaskHorn>::CIntelligentPointer();
