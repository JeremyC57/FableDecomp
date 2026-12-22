// NUISystem::CHoverable::`dynamic atexit destructor for 'GAlreadyHovered'' (0x013B8AD4) -- at exit destroy the list of hovered components
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01228E50, 10 bytes: `mov ecx,0x013B8AD4 ; jmp 0x0055C300`.
// Name: Ego_r.pdb 0x0101BC70 and FableWin.pdb 0x0400F360. The compiler emits this function from the definition of the static, as in the landed 0x01228E44.
// Callee: std::_List_base<NUISystem::CHoverable*>::~_List_base 0x0055C300, declared only here (~list is expanded).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CScrollBar.h"   // class NUISystem::CHoverable stands in engine/NUISystem_CClickable.h; landed 0x0055A660 includes it this way
std::list<NUISystem::CHoverable*> NUISystem::CHoverable::GAlreadyHovered;   // 0x013B8AD4
