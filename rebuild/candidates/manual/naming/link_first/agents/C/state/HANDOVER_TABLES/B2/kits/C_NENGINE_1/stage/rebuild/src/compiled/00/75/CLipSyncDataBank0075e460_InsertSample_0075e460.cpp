// CTCCameraPointScriptedSpline::EditUpdateInsert(const CCamera& camera) -- insert a key made from the camera before the selected one, unless none is selected; then rebuild the splines
// Leaf: ?EditUpdateInsert@CTCCameraPointScriptedSpline@@QAEXABVCCamera@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075E460, 91 bytes, `ret 4`. Ego_r.pdb, Ego_d.pdb and FableWin.pdb name it.
// Callees: CKeyCamera constructor 0x0075F180 (position, view direction, the two words +0x1C and +0x24 of the selected key, 1.0f, 2.0f, 0), vector insert
//   0x0075FAE0, ~CCharString 0x0099EAE0 (the temporary's event name), UpdateSplines 0x0075DDF0.
// Layout: KeyCameras +0x68, SelectedKeyCamera +0x74.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR_INSERT_OUTOFLINE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_EDITUPDATEINSERT
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointScriptedSpline.h"

#include "engine/CCamera.h"
void CTCCameraPointScriptedSpline::EditUpdateInsert(const CCamera& camera)
{
    if (SelectedKeyCamera != KeyCameras.end())
        SelectedKeyCamera = KeyCameras.insert(SelectedKeyCamera, CKeyCamera(camera.PeekWorldPos(), camera.PeekViewDirection(), SelectedKeyCamera->FOV, SelectedKeyCamera->ShuttleSpeed, 1.0f, 2.0f, 0.0f));
    UpdateSplines();
}
