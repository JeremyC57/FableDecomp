// CEngineCamera::SetGameCamera(const CCamera*) -- store the game camera the engine camera follows (GameCamera +0x0C)
// Leaf: ?SetGameCamera@CEngineCamera@@QAEXPBVCCamera@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2FBF0: mov eax,[esp+4] ; mov [ecx+0Ch],eax ; ret 4.
// Header port (NF548, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the stand-in C_00b2fbf0::M replaced by the shared
//   engine/CEngineCamera.h: its retail class branch (FABLE_RETAIL_CENGINECAMERA_POSITION: CEngineCamera : CEngineComponent, sizeof 552,
//   GameCamera +0x0C; with the CEngineComponent / CEngineCameraDesc / CMatrix3x4 / C3DVector retail branches it needs, as the landed
//   0x00BBDDD0 includes it) with the Ego_r.pdb / FableWin.pdb declaration under FABLE_RETAIL_ENGINE_LOADSCENE_PASS30 (the opt-in of the landed
//   rows 0x00B24690 / 0x00B23A50). Defined on the real class in the PDB spelling ?SetGameCamera@CEngineCamera@@QAEXPBVCCamera@@@Z,
//   which the table already binds to this address (witness 0x00B23B50). Was ?M@C_00b2fbf0@@QAEXK@Z.
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_ENGINE_LOADSCENE_PASS30
#include "engine/CEngineCamera.h"
void CEngineCamera::SetGameCamera(const CCamera* camera)
{
    GameCamera = camera;
}
