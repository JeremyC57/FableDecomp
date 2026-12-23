// CEnginePrimitiveOcclusionManager::CEnginePrimitiveOcclusionManager() -- engine component base; occlusion invalidation and new-scene flags
//   cleared, occlude delay 4 frames, last camera direction +X, last camera position cleared, step limits 1/6 and 4
// Leaf: ??0CEnginePrimitiveOcclusionManager@@QAE@XZ
// Grade: RELOCATION_MATCH (fg f1, stock flags): FableWin body order + C3DVector::Clear() on the shared header (existing opt-ins)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2F760, 95 bytes, thiscall, plain `ret`, returns this. Name: Ego_r.pdb / FableWin.pdb.
// Identity (proven): stores vtable 0x012A124C (RTTI .?AVCEnginePrimitiveOcclusionManager@@ : CEngineComponent); callee
//   CEngineComponent::CEngineComponent 0x00B59710.
// FableWin 0x02DC4B70: base ctor, vptr, C3DVector() for both vectors, then the body in this order: InvalidateOcclusion,
//   NewSceneFlag, PrimitiveOccludeDelay, LastCameraDirection = C3DVector(1,0,0) (frame temporary, implicit operator=),
//   LastCameraPosition.Clear() (?Clear@C3DVector@@QAEXXZ: retail's Z/Y/X zero stores), MaxCameraAngleStep, MaxCameraPositionStep.
#ifndef FABLE_RETAIL_VT_CENGINEPRIMITIVEOCCLUSIONMANAGER
#define FABLE_RETAIL_VT_CENGINEPRIMITIVEOCCLUSIONMANAGER
#endif
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER_SET
#define FABLE_RETAIL_C3DVECTOR_CLEAR
#include "engine/CEnginePrimitiveOcclusionManager.h"

CEnginePrimitiveOcclusionManager::CEnginePrimitiveOcclusionManager()
{
    InvalidateOcclusion = false;
    NewSceneFlag = false;
    PrimitiveOccludeDelay = 4;
    LastCameraDirection = C3DVector(1.0f, 0.0f, 0.0f);
    LastCameraPosition.Clear();
    MaxCameraAngleStep = 1.0f / 6.0f;
    MaxCameraPositionStep = 4.0f;
}