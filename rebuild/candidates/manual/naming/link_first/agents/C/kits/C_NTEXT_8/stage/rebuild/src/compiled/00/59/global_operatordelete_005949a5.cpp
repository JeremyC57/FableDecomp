// void std::make_heap<std::pair<long, CDefPointer<CContextSensitiveItemDef const>>*, CContextSensitivePriorityCompare>(std::pair<long, CDefPointer<CContextSensitiveItemDef const>> *, std::pair<long, CDefPointer<CContextSensitiveItemDef const>> *, CContextSensitivePriorityCompare)
// Leaf: ??$make_heap@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@VCContextSensitivePriorityCompare@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@0VCContextSensitivePriorityCompare@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005949A5.
// Name: the STLport 4.6 form of this body on its real element types (this instance stands in Ego_r.pdb, FableWin.pdb and Ego_d.pdb).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CContextSensitivePriorityCompare.h"
namespace std {
template <class I, class C, class T, class D> void __fastcall __make_heap(I first, I last, C comp, T*, D*);   // 0x00594706
typedef pair<long, CDefPointer<const CContextSensitiveItemDef> > TItem;
template <class I, class C> void __fastcall make_heap(I first, I last, C comp) { __make_heap(first, last, comp, (TItem*)0, (int*)0); }
template void __fastcall make_heap(TItem*, TItem*, CContextSensitivePriorityCompare);
}
