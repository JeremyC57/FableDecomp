// CIntelligentPointer<CThing>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCThing@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/6c/CIntelligentPointer_CIntelligentPointer_006c4ce0.cpp: the constructor stores vtable 0x01238C6C, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThing@@@@` = CIntelligentPointer<CThing>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C4CE0, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThing;

template CIntelligentPointer<CThing>::CIntelligentPointer();
