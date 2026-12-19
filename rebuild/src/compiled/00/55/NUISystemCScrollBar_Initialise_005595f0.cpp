// NUISystem::CScrollBar::Initialise() -- nothing of its own to set up: forwards to the base CDraggable::Initialise (a tail jump)
// Leaf: ?Initialise@CScrollBar@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005595F0, `jmp` 0x0055A3D0.
// Identity: Ego_r.pdb / FableWin.pdb ?Initialise@CScrollBar@NUISystem@@UAEXXZ; the callee 0x0055A3D0 is
//   ?Initialise@CDraggable@NUISystem@@UAEXXZ (CScrollBar's base in engine/NUISystem_CScrollBar.h).
#include "engine/NUISystem_CScrollBar.h"

namespace NUISystem {

void CScrollBar::Initialise()
{
    CDraggable::Initialise();
}

}
