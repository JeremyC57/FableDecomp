// CTCCameraPointScriptedSpline::EditUpdateInsert(const CCamera& camera) -- insert a key with the camera's position and direction before the selected key
// Leaf: ?EditUpdateInsert@CTCCameraPointScriptedSpline@@QAEXABVCCamera@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075E460, 96 bytes, `ret 4`; unreferenced in Fable.exe. Ego_r.pdb and FableWin.pdb have the name. Callees: CKeyCamera(...) 0x0075F180, vector::insert
//   0x0075FAE0, ~CCharString 0x0099EAE0, UpdateSplines 0x0075DDF0. Retail hands the selected key's FOV (+0x1C) and
//   ShuttleSpeed (+0x24) as fov and roll of the new key.
// Model: the shared engine/CTCCameraPointScriptedSpline.h (CKeyCamera, 56 bytes, Ego_r.pdb); the element is the nested class, as in both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_EDITINSERT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_INSERT_OUTOFLINE
#include "engine/CCamera.h"
#include "engine/CTCCameraPointScriptedSpline.h"

void CTCCameraPointScriptedSpline::EditUpdateInsert(const CCamera& camera)
{
    if (SelectedKeyCamera != KeyCameras.end())
        SelectedKeyCamera = KeyCameras.insert(SelectedKeyCamera, CKeyCamera(camera.PeekWorldPos(), camera.PeekViewDirection(), SelectedKeyCamera->FOV,
            SelectedKeyCamera->ShuttleSpeed, 1.0f, 2.0f, 0.0f));
    UpdateSplines();
}
