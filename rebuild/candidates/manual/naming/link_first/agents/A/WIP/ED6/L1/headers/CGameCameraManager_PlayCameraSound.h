#ifndef FABLE_ENGINE_CGAMECAMERAMANAGER_PLAYCAMERASOUND_H
#define FABLE_ENGINE_CGAMECAMERAMANAGER_PLAYCAMERASOUND_H
// The one body of ?PlayCameraSoundThroughObservedThing@CGameCameraManager@@QBEXABVCCharString@@@Z 0x00698B20. In retail it is an ordinary function of
// game_camera_manager.cpp, lines 158-160 in FableWin.pdb. PushUpManualCameraList 0x00698B50 of the same file has it in place (0x00698C07..0x00698C18).
// The two rows are units of their own here, so the body stands in this header; it is an ordinary function again when the rows of the file are one unit.
// FABLE_FORCEINLINE: with plain inline VC7.1 calls it in 0x00698B50 (221 bytes, Fable.exe 218).
#if !defined(FABLE_RETAIL_CGAMECAMERAMANAGER_FULL) || !defined(FABLE_RETAIL_CGAMECAMERAMANAGER_OBSERVEDTHINGSOUND)
#error engine/CGameCameraManager_PlayCameraSound.h needs FABLE_RETAIL_CGAMECAMERAMANAGER_FULL and _OBSERVEDTHINGSOUND
#endif
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CThingGameObject.h"
#include "engine/CGameCameraManager.h"
namespace { void FABLE_FASTCALL PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound); }   // 0x00698A30
FABLE_FORCEINLINE void CGameCameraManager::PlayCameraSoundThroughObservedThing(const CCharString& name) const
{
    ::PlayCameraSoundThroughObservedThing(PObservedThing.Get(), *PDef, name);
}
#endif
