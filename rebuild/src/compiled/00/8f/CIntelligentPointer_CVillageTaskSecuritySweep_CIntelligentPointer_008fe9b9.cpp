// CIntelligentPointer<CVillageTaskSecuritySweep>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCVillageTaskSecuritySweep@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/8f/CIntelligentPointer_CIntelligentPointer_008fe9b9.cpp: the constructor stores vtable 0x0128B098, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCVillageTaskSecuritySweep@@@@` = CIntelligentPointer<CVillageTaskSecuritySweep>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FE9B9, 18 bytes.
#pragma optimize("s", on)   // size-optimised TU, as the home of this instantiation's ??_G
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CVillageTaskSecuritySweep;
template CIntelligentPointer<CVillageTaskSecuritySweep>::CIntelligentPointer();
