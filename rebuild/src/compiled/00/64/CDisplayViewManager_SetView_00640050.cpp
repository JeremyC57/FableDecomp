#pragma optimize("s", on)
// CDisplayViewManager::SetView(NDisplayView::CViewBase* view) -- add a reference to the new view (virtual slot 1), then reseat the current-view counted pointer on it
// Leaf: ?SetView@CDisplayViewManager@@QAEXPAVCViewBase@NDisplayView@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00640050, length 28 bytes.
// Callees: the view's virtual slot 1, CCountedPointer<NDisplayView::CViewBase>::Reset(CViewBase*) @ 0x006400B0 (on `this`: the counted
// pointer PCurrentView is the only member, +0x00). Shape: the view stays in esi for both uses, `this` in edi.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CDISPLAYVIEWMANAGER_SETVIEW
#include "engine/CDisplayViewManager.h"
namespace NDisplayView {
class CViewBase { public:
    virtual void v00();
    virtual void AddRef();                         // slot 1; descriptive name
};
}
void CDisplayViewManager::SetView(NDisplayView::CViewBase* view)
{
    view->AddRef();
    reinterpret_cast<CCountedPointer<NDisplayView::CViewBase>*>(&PCurrentView_Data)->Reset(view);
}
