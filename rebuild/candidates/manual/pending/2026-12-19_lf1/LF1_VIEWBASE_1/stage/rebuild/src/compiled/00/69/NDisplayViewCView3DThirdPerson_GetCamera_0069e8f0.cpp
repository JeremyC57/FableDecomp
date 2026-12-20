// NDisplayView::CView3DThirdPerson::GetCamera(const CInterpolationInfo& info) -- vtable slot 4: the third-person view's camera is the world's current render camera for that interpolation info
// Leaf: ?GetCamera@CView3DThirdPerson@NDisplayView@@UAE?AVCCamera@@ABVCInterpolationInfo@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069E8F0, 29 bytes.
// Name: FableWin.pdb ?GetCamera@CView3DThirdPerson@NDisplayView@@UAE?AVCCamera@@ABVCInterpolationInfo@@@Z; slot 4 of
// Callees: NDisplayView::CViewBase::PeekWorld() @ 0x00640010 (Ego_r ?PeekWorld@CViewBase@NDisplayView@@IBEABVCWorld@@XZ, the protected view
// accessor returning the main game component's world), then CWorld vtable slot 5 (`call [edx+14h]`) GetCurrentRenderCamera(const CInterpolationInfo&)
// const (Ego_r 0x0049DA00), a CCamera by hidden pointer.
// Shape: the CCamera result is returned straight through the caller's hidden pointer (esi, reused as the callee's hidden pointer);
// `info` is reloaded after the call. `ret 8`.
// Class: no shared NDisplayView::CViewBase / CView3DThirdPerson header yet; local views with the PDB access and signatures
// (CViewBase's accessors as in rows 0x00640000..0x00640030). CWorld / CCamera / CInterpolationInfo are the shared headers.
#define FABLE_RETAIL_CWORLD
#include "engine/CCamera.h"
#include "engine/CInterpolationInfo.h"
#include "engine/CWorld.h"

namespace NDisplayView {

class CViewBase {
public:
    virtual ~CViewBase();
protected:
    CWorld& GetWorld();
    const CWorld& PeekWorld() const;
    const CDisplayEngine& PeekDisplayEngine() const;
    CDisplayEngine& GetDisplayEngine();
};

class CView3DThirdPerson : public CViewBase {
public:
    virtual CCamera GetCamera(const CInterpolationInfo& info);
};

CCamera CView3DThirdPerson::GetCamera(const CInterpolationInfo& info)
{
    return PeekWorld().GetCurrentRenderCamera(info);
}

} // namespace NDisplayView
