// NDisplayView::CView3DThirdPerson::CView3DThirdPerson() -- the base constructor stands expanded: no camera movement yet, the 3D engine of the display engine
// Leaf: ??0CView3DThirdPerson@NDisplayView@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E940, 50 bytes. Class tables: 0x0125C7E0 (CView3DBase), then 0x0125C7F8 (CView3DThirdPerson).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: NDisplayView::CViewBase::GetDisplayEngine 0x00640030.
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#include "engine/NDisplayView_CView3DThirdPerson.h"
#include "engine/CDisplayEngine.h"

// The base constructor 0x0069E910, written in the same file (display_view_3d.cpp, lines 25 to 27 by FableWin.pdb) and expanded here. inline: its own row is still missing.
inline NDisplayView::CView3DBase::CView3DBase()
{
    PEngine = &GetDisplayEngine().Get3DEngine();
}

NDisplayView::CView3DThirdPerson::CView3DThirdPerson()
{
}
