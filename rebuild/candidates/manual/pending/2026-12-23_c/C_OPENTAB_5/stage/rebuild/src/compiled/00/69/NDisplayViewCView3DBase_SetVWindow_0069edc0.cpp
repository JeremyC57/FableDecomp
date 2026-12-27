// NDisplayView::CView3DBase::SetVWindow(const C2DBoxF&) -- keeps the window of the view
// Leaf: ?SetVWindow@CView3DBase@NDisplayView@@UAEXABVC2DBoxF@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069EDC0, 32 bytes, `ret 4`, slot 2 of the class table 0x0125C7E0.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#include "engine/NDisplayView_CView3DBase.h"

void NDisplayView::CView3DBase::SetVWindow(const C2DBoxF& window)
{
    Window = window;
}
