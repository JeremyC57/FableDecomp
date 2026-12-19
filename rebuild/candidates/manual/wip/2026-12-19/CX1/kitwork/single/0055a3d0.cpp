// NUISystem::CDraggable::Initialise() -- nothing of its own to set up: forwards to the base CClickable::Initialise (a tail jump)
// Leaf: ?Initialise@CDraggable@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055A3D0, `jmp` 0x0055AC90.
// Identity: Ego_r.pdb / FableWin.pdb ?Initialise@CDraggable@NUISystem@@UAEXXZ; the derived CScrollBar::Initialise (0x005595F0) forwards
//   here and this forwards to NUISystem::CClickable::Initialise (0x0055AC90), the class chain of engine/NUISystem_CScrollBar.h.
#include "engine/NUISystem_CScrollBar.h"

namespace NUISystem {

void CDraggable::Initialise()
{
    CClickable::Initialise();
}

}
