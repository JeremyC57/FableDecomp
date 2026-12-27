// NUISystem::CUIInterface::`scalar deleting destructor'(unsigned int) -- stores the class table, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCUIInterface@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052E360; slot 0 of the class table 0x01246044 (slots 1 and 2 are pure). Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// The class is abstract and its destructor inline and empty; NUISystem::CComponent derives from it.
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#include "engine/NUISystem_CComponent.h"

namespace {
void DestroyOne(NUISystem::CUIInterface& ui)   // Fidelity: scaffolding, not retail; the use of the destructor that makes the compiler write the class table
{
    ui.NUISystem::CUIInterface::~CUIInterface();
}
}
