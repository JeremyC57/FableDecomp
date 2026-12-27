#ifndef FABLE_ENGINE_NDISPLAYVIEW_CVIEW3DBASE_H
#define FABLE_ENGINE_NDISPLAYVIEW_CVIEW3DBASE_H
// NDisplayView::CView3DBase, a view with a camera (RTTI .?AVCView3DBase@NDisplayView@@ : CViewBase). Class record and data: Ego_r.pdb and FableWin.pdb, the same in
// both. Class table of Fable.exe: 0x0125C7E0, 5 slots, slot 4 pure. The constructor has no copy of its own in Fable.exe: it stands expanded in 0x0069E940.
// CView3DBase() needs the flag constructor of CCamera (FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR) and Get3DEngine (FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE).
#include "rebuild_abi.h"
#include "engine/NDisplayView_CViewBase.h"
#include "engine/C2DBoxF.h"
#include "engine/C3DVector.h"
#include "engine/CCamera.h"
#ifdef FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#include "engine/CDisplayEngine.h"
#endif
class CIEngine;
namespace NDisplayView {
class CView3DBase : public CViewBase {
public:
#ifdef FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
    CView3DBase() { PEngine = &GetDisplayEngine().Get3DEngine(); }
#endif
    virtual CCamera GetCamera(const CInterpolationInfo& info) = 0;       // slot 4
    virtual void Render(const CInterpolationInfo& info, bool);           // slot 3, 0x0069E980
    virtual void SetVWindow(const C2DBoxF& window);                      // slot 2, 0x0069EDC0
protected:
    struct CCameraMovementInfo {
#ifdef FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
        CCameraMovementInfo() : NoUpdates(0), MovementVectorValid(false) { }
#endif
        long      NoUpdates;                                             // +0x00
        bool      MovementVectorValid;                                   // +0x04
        CCamera   CurrentCam;                                            // +0x08
        CCamera   LastCam;                                               // +0x40
        C3DVector MovementVector;                                        // +0x78
    };
    void UpdateCameraMovementInfo(const CCamera& camera);                // 0x0069E870
    const CCameraMovementInfo& GetCameraMovementInfo() const { return CameraMovementInfo; }
    CIEngine*           PEngine;                                         // +0x04
    C2DBoxF             Window;                                          // +0x08
    CCameraMovementInfo CameraMovementInfo;                              // +0x18
};
}
FABLE_STATIC_ASSERT(sizeof(NDisplayView::CView3DBase) == 0x9c);
#endif // FABLE_ENGINE_NDISPLAYVIEW_CVIEW3DBASE_H
