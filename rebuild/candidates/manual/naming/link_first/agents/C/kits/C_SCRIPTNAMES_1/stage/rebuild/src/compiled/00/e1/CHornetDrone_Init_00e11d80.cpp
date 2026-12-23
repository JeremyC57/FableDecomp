// NScript::CQ_WaspBossScript::CHornetDrone::Init() -- a random eating delay of 1 to 200 for the drone
// Leaf: ?Init@CHornetDrone@CQ_WaspBossScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E11D80.
// Name: slot 2 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/NScript_CQ_WaspBossScript.h (C_SCRIPTNAMES_1).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_WASPBOSSSCRIPT_HORNETDRONE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include <cstdlib>
#include "engine/NScript_CQ_WaspBossScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_WaspBossScript::CHornetDrone::Init()
{
    EatNow = (rand() % 200) + 1;
}
