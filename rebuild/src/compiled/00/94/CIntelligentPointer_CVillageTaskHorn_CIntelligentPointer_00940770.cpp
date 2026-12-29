// CIntelligentPointer<CVillageTaskHorn>::CIntelligentPointer(const CIntelligentPointer<T>&) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCVillageTaskHorn@@@@QAE@ABV0@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/94/CIntelligentPointer_CIntelligentPointer_00940770.cpp: the constructor stores vtable 0x0128B0A8, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCVillageTaskHorn@@@@` = CIntelligentPointer<CVillageTaskHorn>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(other.GetPItem()) @ 0x00A01B50/0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00940770, 37 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#include "engine/CIntelligentPointer.h"
class CVillageTaskHorn;
// Written as an explicit specialisation, so that the constructor keeps the speed setting of its unit; the deleting destructor that
// the class table brings along is size-optimised, as its home 0x008FEACD.
template <> CIntelligentPointer<CVillageTaskHorn>::CIntelligentPointer(const CIntelligentPointer<CVillageTaskHorn>& other) { SetPItem(other.GetPItem()); }
#pragma optimize("s", on)
