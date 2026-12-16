// CPlayerGui::UpdateMouseCursor(const C2DVector& movement) -- the mouse-cursor drawer's MoveCursor (the forward through PDrawMouseCursor +0x240)
// Leaf: ?UpdateMouseCursor@CPlayerGui@@QAEXABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004379C0, 11 bytes (`mov ecx,[ecx+240h] ; jmp 0x00657470`). Names: Ego_r.pdb 0x0044A6A0 / FableWin.pdb 0x01A80900
//   ?UpdateMouseCursor@CPlayerGui@@QAEXABVC2DVector@@@Z (player_gui.obj: Ego_r proc 46 after OnEventAttack 45 = landed 0x004379B0; FableWin proc 131)
//   and the callee 0x00657470 ?MoveCursor@CDrawMouseCursor@NPlayerGui@@QAEXABVC2DVector@@@Z (both PDBs). The only caller is
//   CInputProcessMain::ProcessInput 0x00687FD0 (call 0x0068815F).
// Naming kit N1_FWD1 (N1 round 12): was the flat stand-in T::Run (Sub* at +0x240); the class now comes from engine/CPlayerGui.h (_MEMBERS:
//   PDrawMouseCursor +0x240), as the sibling forwards 0x004379A0 / 0x004379B0. NPlayerGui::CDrawMouseCursor has no shared header: it is completed
//   here with the one member this row calls (declaration only).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPLAYERGUI_UPDATEMOUSECURSOR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CPlayerGui.h"

namespace NPlayerGui {
class CDrawMouseCursor { public:
    void MoveCursor(const C2DVector& delta);                             // 0x00657470
};
}

void CPlayerGui::UpdateMouseCursor(const C2DVector& movement)
{
    PDrawMouseCursor->MoveCursor(movement);
}
