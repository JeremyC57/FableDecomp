// Leaf: ??0CScrollingViewport@NUISystem@@QAE@J@Z
// NUISystem::CScrollingViewport::~CScrollingViewport() -- unregisters the viewport from the UI manager and clears the mouse-listener global
// 
// Retail 0x0053E950, 66 bytes (vtable 0x012468D4 slot 0 reaches it through ??_G 0x0053FC30). Stores the three
// CScrollingViewport vtables (primary 0x012468D4, CObserver base +4 0x012468AC, CActionParam base +0x18 0x012468A4),
// calls CManager::GetInstance 0x0041E5F2 and its RemoveObserver (vtable slot 5, +0x14) with the CObserver subobject
// (`lea edi,[esi+4]`, no null test: `this` is never null in a destructor), clears the global
// g_pActiveScrollingViewport 0x013B8AAC when it points at this viewport (the inline static
// Get/SetPViewportListeningToMouse accessors; FableWin.pdb has both), then tail-jumps to the base destructor
// ~CViewport 0x0054EAC0.
// Shape: the vtable stores are the compiler's; the user body is the RemoveObserver call and the compare-and-clear.
// Header: engine/NUISystem_CScrollingViewport.h (new, PDB layout with the retail offsets: CViewport 0x174, this 0x19C).
// PRIORITY def8 (DEF18, 0x013B8AAC campaign run 2): the listening viewport is the Ego_d protected static
//   ?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A (one PDB set; FableWin.pdb accessors Get/SetPViewportListeningToMouse)
//   through engine/NUISystem_CScrollingViewport.h FABLE_RETAIL_NUISYSTEM_CSCROLLINGVIEWPORT_PVIEWPORTLISTENINGTOMOUSE (was the made-up
//   NUISystem::g_pActiveScrollingViewport).
#define FABLE_RETAIL_NUISYSTEM_CSCROLLINGVIEWPORT_PVIEWPORTLISTENINGTOMOUSE
#include "engine/NUISystem_CScrollingViewport.h"
#include "engine/NUISystem_CManager.h"
NUISystem::CScrollingViewport::~CScrollingViewport()
{
    CManager::GetInstance()->RemoveObserver(this);
    if (GetPViewportListeningToMouse() == this)
        SetPViewportListeningToMouse(0);
}

// 0x0053F120, the constructor from a def: it stands in this file because its object needs the destructor's body for the deleting destructor 0x0053FC30
NUISystem::CScrollingViewport::CScrollingViewport(long def)
    : CViewport(def)
    , PScrollBar(0)
    , PScrollBarOutside(0)
    , Changed(true)
    , OffsetToUseAbove(0.0f)
    , OffsetToUseUnder(0.0f)
{
    GetDataFromDef();
}
