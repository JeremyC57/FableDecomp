// NCameraModes::CScriptModuleSelfTerminateBase::IsFinished: true once the world frame is past the module's end frame (EndFrame, +0x50).
// Leaf: ?IsFinished@CScriptModuleSelfTerminateBase@NCameraModes@@UBE_NXZ
// Name: Ego_r.pdb and FableWin.pdb; slot 2 of the class table 0x012759CC and of the tables of OpenChest, UseLamp and OpenGate.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/NCameraModes_CScriptModuleBase.h"
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CWorld.h"

bool NCameraModes::CScriptModuleSelfTerminateBase::IsFinished() const
{
    return CWorld::GetFrame() > EndFrame;
}
