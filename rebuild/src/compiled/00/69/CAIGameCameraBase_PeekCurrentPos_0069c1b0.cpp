// CAIGameCameraBase::PeekCurrentPos() const -- the world position of the render camera at full interpolation
// Leaf: ?PeekCurrentPos@CAIGameCameraBase@@UBE?BVC3DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069C1B0, 46 bytes, `ret 4` (hidden result); vtable 0x0125C1F4 slot 11.
// NF562 (2026-12-01, NF554 slot-named row): was the non-virtual ?PeekCurrentPos@CAIGameCameraBase@@QAE?AVC3DVector@@XZ on a row-local
//   model with a stand-in slot-1 "Evaluate"; now the override of engine/CAIGameCameraBase.h (FABLE_RETAIL_CAIGAMECAMERABASE): slot 1 is
//   GetRenderCamera(float) (header), and FableWin.pdb's twin 0x021FC8B0 calls GetRenderCamera, ?PeekWorldPos@CCamera@@QBEABVC3DVector@@XZ
//   and the C3DVector copy; Ego_r 0x006C3080 makes the one indirect call (slot +4) and copies 12 bytes, as retail.
#include "engine/C3DVector.h"
#include "engine/CCamera.h"
#define FABLE_RETAIL_CAIGAMECAMERABASE
#include "engine/CAIGameCameraBase.h"

const C3DVector CAIGameCameraBase::PeekCurrentPos() const
{
    return GetRenderCamera(1.0f).PeekWorldPos();
}
