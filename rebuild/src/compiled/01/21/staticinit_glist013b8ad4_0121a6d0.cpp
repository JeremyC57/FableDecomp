// `dynamic initializer for 'NUISystem::CHoverable::GAlreadyHovered'' (0x013B8AD4) -- builds the empty STLport list (sentinel node from malloc); registers the exit destructor 0x01228E50 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121A6D0, 31 bytes.
// Name: Ego_r.pdb ui_hoverable.obj and FableWin.pdb have `dynamic initializer for 'NUISystem::CHoverable::GAlreadyHovered''; second source: the landed exit destructor 0x01228E50 and the CHoverable member functions use it (kit E4_STATICS_1).
// Shape: the shared ~_List_base stays out of line (0x0055C300), so the exit destructor only jumps to it; the constructor is inline.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CScrollBar.h"   // class NUISystem::CHoverable stands in engine/NUISystem_CClickable.h

std::list<NUISystem::CHoverable*> NUISystem::CHoverable::GAlreadyHovered;   // 0x013B8AD4
