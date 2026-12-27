#ifndef FABLE_ENGINE_NDISPLAYVIEW_CVIEW3DTHIRDPERSON_H
#define FABLE_ENGINE_NDISPLAYVIEW_CVIEW3DTHIRDPERSON_H
// NDisplayView::CView3DThirdPerson, the view through the world's own camera (RTTI .?AVCView3DThirdPerson@NDisplayView@@ : CView3DBase : CViewBase). Class record:
// Ego_r.pdb and FableWin.pdb, the same in both; no data of its own. Class table of Fable.exe: 0x0125C7F8, 5 slots.
#include "rebuild_abi.h"
#include "engine/NDisplayView_CView3DBase.h"
namespace NDisplayView {
class CView3DThirdPerson : public CView3DBase {
public:
    CView3DThirdPerson();                                                // 0x0069E940
    virtual CCamera GetCamera(const CInterpolationInfo& info);           // slot 4, 0x0069E8F0
};
}
FABLE_STATIC_ASSERT(sizeof(NDisplayView::CView3DThirdPerson) == 0x9c);
#endif // FABLE_ENGINE_NDISPLAYVIEW_CVIEW3DTHIRDPERSON_H
