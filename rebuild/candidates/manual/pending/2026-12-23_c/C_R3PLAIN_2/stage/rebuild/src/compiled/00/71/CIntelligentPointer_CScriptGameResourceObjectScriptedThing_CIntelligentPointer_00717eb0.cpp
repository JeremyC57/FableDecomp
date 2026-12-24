// CIntelligentPointer<CScriptGameResourceObjectScriptedThing>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCScriptGameResourceObjectScriptedThing@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/71/CIntelligentPointer_CIntelligentPointer_00717eb0.cpp: the constructor stores vtable 0x0126552C, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCScriptGameResourceObjectScriptedThing@@@@` = CIntelligentPointer<CScriptGameResourceObjectScriptedThing>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00717EB0, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CScriptGameResourceObjectScriptedThing;
template CIntelligentPointer<CScriptGameResourceObjectScriptedThing>::CIntelligentPointer();
