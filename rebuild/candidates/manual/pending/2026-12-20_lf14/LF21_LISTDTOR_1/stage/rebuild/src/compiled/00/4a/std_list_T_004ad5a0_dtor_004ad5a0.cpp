// std::list<CAtmosCopyInfo, std::allocator<...> >::~list() -- STLport 4.6 list destructor: the base destructor inline (clear 0x004AC270 out of line, then the
//   sentinel node freed, free 0x00BFEA14)
// Leaf: ??1?$list@VCAtmosCopyInfo@@V?$allocator@VCAtmosCopyInfo@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AD5A0, 25-byte shape, speed TU; unreferenced.
// Identity (LF21, LF21_LISTDTOR_1; EXTRA_RULES "~list / ~_List_base twins" with the LF21 order amendment): the element type is the proven
//   callee's: 0x004AC270 is STLport _List_base<CAtmosCopyInfo>::clear (landed; GEN3 AGENT_ROWS callee_fixes_T). A twin scan over every rel32 call to it
//   finds exactly two bodies with the same bytes but the call displacements, 0x004ACA50 and 0x004AD5A0: ~_List_base<T> and the list's own ~list<T>
//   (the base destructor inlined), byte-identical. Order (ruling): lower = ~_List_base, higher = ~list, fixed by the one caller-bound pair
//   (0x006C2CE0 / 0x006C2D20, CLevelLoader::ObjectList). Best-evidence name (descriptive_names.tsv line, basis one-source:callee-list).
// Name: spelling also in FableWin.pdb; address placement by the ~_List_base / ~list order rule.
// Was a stand-in over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
class CAtmosCopyInfo;

template std::list<CAtmosCopyInfo, std::allocator<CAtmosCopyInfo> >::~list();
