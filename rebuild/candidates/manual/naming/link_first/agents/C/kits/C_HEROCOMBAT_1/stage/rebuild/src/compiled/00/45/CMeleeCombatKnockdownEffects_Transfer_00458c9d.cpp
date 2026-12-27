// CMeleeCombatKnockdownEffects::Transfer(CPersistContext&) -- eleven members, in the order of the class
// Leaf: ?Transfer@CMeleeCombatKnockdownEffects@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458C9D, 134 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb and FableWin.pdb. Slot 18 of the class table 0x01234DC4.
// Callees: CPersistContext::Transfer(long&) 0x00431102, Transfer(bool&) 0x0043314A, Transfer(float&) 0x00431061.
// Members: Ego_r.pdb; every offset that Fable.exe transfers is a member of that type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CMeleeCombatKnockdownEffects.h"
#include "engine/CPersistContext.h"

void CMeleeCombatKnockdownEffects::Transfer(CPersistContext& context)
{
    context.Transfer(BlendInFrames);
    context.Transfer(BlendOutFrames);
    context.Transfer(AttackerLightingChannel);
    context.Transfer(TargetLightingChannel);
    context.Transfer(EnvironmentTheme);
    context.Transfer(CameraFOVChange);
    context.Transfer(CameraPan);
    context.Transfer(AttackerAndTargetSpeedMultiplier);
    context.Transfer(PauseEntities);
    context.Transfer(NonAttackingEntities);
    context.Transfer(AttackerInvulnerable);
}
