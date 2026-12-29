// CIntelligentPointer<CVillageTaskSecuritySweep>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCVillageTaskSecuritySweep@@@@QAE@PAVCVillageTaskSecuritySweep@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/93/CIntelligentPointer_CIntelligentPointer_0093fa30.cpp: the constructor stores vtable 0x0128B098, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCVillageTaskSecuritySweep@@@@` = CIntelligentPointer<CVillageTaskSecuritySweep>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093FA30, 32 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/CIntelligentPointer.h"
class CVillageTaskSecuritySweep;
// Written as an explicit specialisation, so that the constructor keeps the speed setting of its unit; the deleting destructor that
// the class table brings along is size-optimised, as its home 0x008FEA95.
template <> CIntelligentPointer<CVillageTaskSecuritySweep>::CIntelligentPointer(CVillageTaskSecuritySweep* pointer) { SetPItem((CBaseObject*)pointer); }
#pragma optimize("s", on)
