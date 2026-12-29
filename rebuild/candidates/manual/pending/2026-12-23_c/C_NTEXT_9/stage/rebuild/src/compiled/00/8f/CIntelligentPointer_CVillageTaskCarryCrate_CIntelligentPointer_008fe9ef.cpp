// CIntelligentPointer<CVillageTaskCarryCrate>::CIntelligentPointer() -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable
// Leaf: ??0?$CIntelligentPointer@VCVillageTaskCarryCrate@@@@QAE@XZ
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/8f/CIntelligentPointer_CIntelligentPointer_008fe9ef.cpp: the constructor stores vtable 0x0128B0B0, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCVillageTaskCarryCrate@@@@` = CIntelligentPointer<CVillageTaskCarryCrate>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FE9EF, 18 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)   // size-optimised TU, as the scalar deleting destructor that the table asks for
class CVillageTaskCarryCrate;
template CIntelligentPointer<CVillageTaskCarryCrate>::CIntelligentPointer();
