// std::_List_base<CDefPointer<const CAppearanceModifierDef>, std::allocator<CDefPointer<const CAppearanceModifierDef> > >::~_List_base() -- clear (out of line 0x005BB190), then free the sentinel node
// Leaf: ??1?$_List_base@V?$CDefPointer@$$CBVCAppearanceModifierDef@@@@V?$allocator@V?$CDefPointer@$$CBVCAppearanceModifierDef@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BB5AE, 23 bytes, thiscall; size TU
// Identity: the landed caller 0x005B4EBA binds this name; the clear callee 0x005BB190 is the clear of the same list.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
class CAppearanceModifierDef;
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
template std::_List_base<CDefPointer<const CAppearanceModifierDef>, std::allocator<CDefPointer<const CAppearanceModifierDef> > >::~_List_base();
