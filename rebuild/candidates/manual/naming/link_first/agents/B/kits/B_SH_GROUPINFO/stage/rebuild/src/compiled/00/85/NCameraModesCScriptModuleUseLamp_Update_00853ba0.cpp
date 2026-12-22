// NCameraModes::CScriptModuleUseLamp::Update() -- move the camera of the lamp mode around the thing's focal position
// Leaf: ?Update@CScriptModuleUseLamp@NCameraModes@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00853BA0.
// Shape: Height is copied into a z-only offset vector before the angle (retail loads +0x78 first and keeps it on the x87 stack
//   across the sin/cos block); the focal query takes GetPItem() into a local CThing* so the appearance load goes straight to ecx.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_INITIALISE_SCALE
#define FABLE_RETAIL_C3DVECTOR_INITIALISE_ADD
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_VIEWOCCLUDED_INLINE
#define FABLE_RETAIL_PCMOUSELOOK_PASS24
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_LOOKAROUND
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLDHEIGHT_GETTERS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#include <math.h>
#include "fable_compiler.h"
#include <math.h>
#include "engine/C3DVector.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CUserProfileManager.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CRotateAround.h"
#include "engine/ThingAlive.h"
#include "engine/NCameraModes_CScriptModuleUseLamp.h"
#pragma intrinsic(sin,cos)
extern const double TWO_PI;   // 0x0124F2B8
namespace NCameraModes {
void CScriptModuleUseLamp::Update()
{
    if (IS_THING_ALIVE(PLamp) && IS_THING_ALIVE(PCreature)) {
        {
            C3DVector height_offset(0.0f, 0.0f, Height);
            double scale = TWO_PI;
            double angle = Theta * scale;
            C3DVector pos = (AxisX * (float)sin(angle) + AxisY * (float)cos(angle)) * Rad + Origin;
            pos.Z += height_offset.Z;
            Theta = DeltaTheta + Theta;
            Rad = DeltaRad + Rad;
            Height = DeltaHeight + Height;
            GetOwner().SetPosition(pos);
        }
        C3DVector focal_pos = PCreature->GetTCGraphicAppearance()->GetCameraFocalPos(1.0f);
        GetOwner().SetObservedPos(focal_pos);
    }
}
}
