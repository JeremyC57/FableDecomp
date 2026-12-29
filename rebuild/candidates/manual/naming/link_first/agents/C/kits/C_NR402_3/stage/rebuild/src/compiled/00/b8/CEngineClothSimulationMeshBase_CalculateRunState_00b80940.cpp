// CEngineClothSimulationMeshBase::CalculateRunState(const C3DVector& position, float radius) const -- decide whether a cloth simulation sphere should run: out of the simulation radius (SimRadius scaled by the zoom), outside the camera's near/far depth range, or outside any of the four frustum side planes gives run state 1, otherwise 0
// Leaf: ?CalculateRunState@CEngineClothSimulationMeshBase@@IBE?AW4ERunState@CEngineSimulationBase@@ABVC3DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B80940, length 388 bytes, `ret 8`; `this` is never read. Callers: the landed
//   CalcAndSetRunState overrides 0x00B81180 (static mesh) and 0x00B81230 (animated mesh).
// Name: Ego_r.pdb + FableWin.pdb `?CalculateRunState@CEngineClothSimulationMeshBase@@IBE?AW4ERunState@CEngineSimulationBase@@ABVC3DVector@@M@Z`
//   (protected const, returns CEngineSimulationBase::ERunState); the landed callers bind
//   `?CalculateRunState@CEngineSimulationBase@@QAEJABVC3DVector@@M@Z` (NAME_FIXES.tsv).
// Globals: NEngineInternal::GPCamera 0x01436EA0 (CEngineCamera: CameraDesc.WorldPosition +0x54, CameraDesc.NearZPlane +0x6C,
//   CameraDesc.FarZPlane +0x70, LookVector +0x1B4, FrustrumPlanes[4] +0x1C0 -- Ego_r.pdb names, engine/CEngineCamera.h offsets);
//   NEngineInternal::GPSimulationManager 0x01436E68 (SimRadius +0x1060, Zoom +0x1068 -- engine/CEngineSimulationManager.h offsets).
// Shape: the radius test is written `!(distance^2 < range^2)` (x87 `test ah,41h ; jne`); the depth and plane tests are the inline CEngineCamera::ClipSphere
//   (planes in the order 2, 3, 0, 1). The squared distance is Dot of the vector with itself: GetSquaredMagnitude adds the terms in another order.
// Classes: all from the shared headers.
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_CLIPSPHERE
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_DOT_ORDERED_ZYX
#include "engine/CEngineCamera.h"
#include "engine/CEngineSimulationManager.h"
#include "engine/CEngineClothSimulationMeshBase.h"

namespace NEngineInternal { extern CEngineCamera* GPCamera; }                        // 0x01436EA0
namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }  // 0x01436E68

CEngineSimulationBase::ERunState CEngineClothSimulationMeshBase::CalculateRunState(const C3DVector& position, float radius) const
{
    const CEngineCamera* camera = NEngineInternal::GPCamera;
    C3DVector to_camera = camera->PeekCameraPos() - position;
    float sim_radius = NEngineInternal::GPSimulationManager->SimRadius * NEngineInternal::GPSimulationManager->Zoom;
    if (!(to_camera.Dot(to_camera) < sim_radius * sim_radius))
        return RUNSTATE_STOPPED;
    if (!camera->ClipSphere(position, radius))
        return RUNSTATE_STOPPED;
    return RUNSTATE_RUNNING;
}
