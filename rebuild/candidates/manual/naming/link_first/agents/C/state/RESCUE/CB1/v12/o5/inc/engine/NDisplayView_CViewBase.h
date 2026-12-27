#ifndef FABLE_ENGINE_NDISPLAYVIEW_CVIEWBASE_H
#define FABLE_ENGINE_NDISPLAYVIEW_CVIEWBASE_H
// NDisplayView::CViewBase, the base of the views that CDisplayViewManager shows (RTTI .?AVCViewBase@NDisplayView@@, no base class). Class record: Ego_r.pdb and
// FableWin.pdb, the same in both: no data, four virtuals and no destructor, so slot 0 is OnUninit. Class table of Fable.exe: 0x0125C7CC, 4 slots.
// The constructor, the copy constructor and the assignment are the compiler's own.
#include "rebuild_abi.h"
class CWorld;
class CDisplayEngine;
class C2DBoxF;
class CInterpolationInfo;
namespace NDisplayView {
class CViewBase {
public:
    virtual void OnUninit();                                             // slot 0, 0x0069E830
    virtual void OnInit();                                               // slot 1, 0x0069E840
    virtual void SetVWindow(const C2DBoxF& window);                      // slot 2, 0x0069E850
    virtual void Render(const CInterpolationInfo& info, bool);           // slot 3, 0x0069E860
protected:
    CWorld& GetWorld();                                                  // 0x00640000
    const CWorld& PeekWorld() const;                                     // 0x00640010
    const CDisplayEngine& PeekDisplayEngine() const;                     // 0x00640020
    CDisplayEngine& GetDisplayEngine();                                  // 0x00640030
};
}
FABLE_STATIC_ASSERT(sizeof(NDisplayView::CViewBase) == 0x4);
#endif // FABLE_ENGINE_NDISPLAYVIEW_CVIEWBASE_H
