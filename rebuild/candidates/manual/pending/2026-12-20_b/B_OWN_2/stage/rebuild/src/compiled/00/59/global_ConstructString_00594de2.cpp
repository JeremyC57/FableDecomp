// std::partial_sort(first, middle, last, comp) over pair<long, CDefPointer<const CContextSensitiveItemDef> >* -- STLport 4.6 front end of __partial_sort
// Flags: /Gr
// Leaf: ??$partial_sort@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@VCContextSensitivePriorityCompare@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@00VCContextSensitivePriorityCompare@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594DE2, 20 bytes, `__fastcall`, `ret 8` (size TU: unaligned entry): first and middle pass through in ecx / edx.
// Type: the only caller is the landed __introsort_loop 0x00594E4D of this element; the callee is the landed __partial_sort 0x00594C77 of the same element.
// Name: STLport 4.6 _algo.h; a plain std:: instance. Was the shared stand-in ?fn_00594de2@@YGHHH@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CContextSensitivePriorityCompare.h"
class CContextSensitiveItemDef;
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CPriorityDefPair;
template void std::partial_sort(CPriorityDefPair*, CPriorityDefPair*, CPriorityDefPair*, CContextSensitivePriorityCompare);
