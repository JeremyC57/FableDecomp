// CIntelligentPointer<C3DAnimation2>::CIntelligentPointer(const CIntelligentPointer<T>&) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VC3DAnimation2@@@@QAE@ABV0@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/a5/CIntelligentPointer_CIntelligentPointer_00a51d60.cpp: the constructor stores vtable 0x0129D50C, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VC3DAnimation2@@@@` = CIntelligentPointer<C3DAnimation2>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(other.GetPItem()) @ 0x00A01B50/0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A51D60, 37 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"
class C3DAnimation2;
template CIntelligentPointer<C3DAnimation2>::CIntelligentPointer(const CIntelligentPointer<C3DAnimation2>&);
