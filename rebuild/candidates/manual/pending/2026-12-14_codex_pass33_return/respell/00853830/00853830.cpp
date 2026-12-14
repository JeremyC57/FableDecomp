// Leaf: ?Update@CScriptModuleOpenChest@NCameraModes@@UAEXXZ
// Flags: /O2 /Oy /W3
#include "fable_compiler.h"
#define FABLE_RETAIL_C3DVECTOR_ADD_NAMED_RESULT
#include "rebuild_abi.h"
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CAMERAFOCALPOS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CScriptModuleOpenChest.h"

void NCameraModes::CScriptModuleOpenChest::Update()
{
    if (!IS_THING_ALIVE(PChest))
        return;
    if (!IS_THING_ALIVE(PCreature))
        return;

    {
        C3DVector heightOffset(0, 0, Height);
        double angle = Theta * TWO_PI;
        C3DVector pos = (AxisX * (float)sin(angle) + AxisY * (float)cos(angle)) * Rad + Origin;
        pos.Z += heightOffset.Z;
        Theta = DeltaTheta + Theta;
        Rad = DeltaRad + Rad;
        Height = DeltaHeight + Height;
        GetOwner().SetPosition(pos);
    }
    {
        const CThing* creature = PCreature.Get();
        C3DVector focal = creature->GetTCGraphicAppearance()->GetCameraFocalPos(1.0f);
        GetOwner().SetObservedPos(focal);
    }
}
