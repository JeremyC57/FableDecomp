// std::list<NScreenEffect::CScreenEffectPriorityStack::CRadialBlurEntry, std::allocator<...> >::~list() -- STLport 4.6 list destructor: the base destructor inline (clear 0x00882B80 out of line, then the
//   sentinel node freed, free 0x00BFEA14)
// Leaf: ??1?$list@UCRadialBlurEntry@CScreenEffectPriorityStack@NScreenEffect@@V?$allocator@UCRadialBlurEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00883C00, 25-byte shape, speed TU; unreferenced.
// Identity (LF21, LF21_LISTDTOR_1; EXTRA_RULES "~list / ~_List_base twins" with the LF21 order amendment): the element type is the proven
//   callee's: 0x00882B80 is STLport _List_base<NScreenEffect::CScreenEffectPriorityStack::CRadialBlurEntry>::clear (landed; GEN3 AGENT_ROWS callee_fixes_T). A twin scan over every rel32 call to it
//   finds exactly two bodies with the same bytes but the call displacements, 0x008832A0 and 0x00883C00: ~_List_base<T> and the list's own ~list<T>
//   (the base destructor inlined), byte-identical. Order (ruling): lower = ~_List_base, higher = ~list, fixed by the one caller-bound pair
//   (0x006C2CE0 / 0x006C2D20, CLevelLoader::ObjectList). Best-evidence name (descriptive_names.tsv line, basis one-source:callee-list).
// Name: spelling also in FableWin.pdb; address placement by the ~_List_base / ~list order rule.
// Was a stand-in over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
#include "stlport/fable_containers.h"

template std::list<NScreenEffect::CScreenEffectPriorityStack::CRadialBlurEntry, std::allocator<NScreenEffect::CScreenEffectPriorityStack::CRadialBlurEntry> >::~list();
