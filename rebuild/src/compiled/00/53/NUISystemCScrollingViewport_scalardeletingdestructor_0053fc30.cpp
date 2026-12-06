// NUISystem::CScrollingViewport::`scalar deleting destructor'(unsigned int flags) -- the destructor inlined (three vtables, the viewport removed from the front-end manager's observers, the listening viewport cleared if it is this one, ~CViewport), then the flag-tested delete
// Leaf: ??_GCScrollingViewport@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053FC30, 87 bytes (vtable 0x012468D4 slot 0; the adjustor thunks ??_E 0x0053FC10 / 0x0053FC20
//   jump to it). Callees: CManager::GetInstance @ 0x0041E5F2 (`__fastcall` singleton), the manager's RemoveObserver (slot 5, +0x14)
//   with the CObserver sub-object at +4, CViewport::~CViewport @ 0x0054EAC0, operator delete @ 0x00BFE9BC. Global 0x013B8AAC = the
//   listening viewport.
// Shape: VC7.1 emits ??_G (and both ??_E thunks) in the TU that defines the virtual destructor, with ~CScrollingViewport (0x0053E950)
//   inlined: the vtable stores (the CObserver base pointer `lea edi,[esi+4]` formed once for its vtable store and the RemoveObserver
//   argument), the manager call, the compare-and-clear of the listening viewport, the out-of-line ~CViewport, the flag-tested delete.
//   So this source is the destructor's TU (the 0x0053FC10 / 0x0053FC20 precedent).
// PRIORITY def8 (DEF18, 0x013B8AAC campaign run 2): was a row-local CViewport / CObserver / CManager model over the made-up global
//   NUISystem::g_pActiveScrollingViewport plus a `new` factory to pull the vtables in; now the shared engine/NUISystem_CScrollingViewport.h
//   (FABLE_RETAIL_NUISYSTEM_CSCROLLINGVIEWPORT_PVIEWPORTLISTENINGTOMOUSE: Ego_d's protected static
//   ?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A, one PDB set, through FableWin.pdb's inline accessors).
#define FABLE_RETAIL_NUISYSTEM_CSCROLLINGVIEWPORT_PVIEWPORTLISTENINGTOMOUSE
#include "engine/NUISystem_CScrollingViewport.h"
#include "engine/NUISystem_CManager.h"
NUISystem::CScrollingViewport::~CScrollingViewport()
{
    CManager::GetInstance()->RemoveObserver(this);
    if (GetPViewportListeningToMouse() == this)
        SetPViewportListeningToMouse(0);
}
