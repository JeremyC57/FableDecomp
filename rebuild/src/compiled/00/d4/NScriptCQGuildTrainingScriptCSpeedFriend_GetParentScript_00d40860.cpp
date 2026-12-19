// NScript::CQ_GuildTrainingScript::CSpeedFriend::GetParentScript -- returns the owning level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CSpeedFriend@CQ_GuildTrainingScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D40860, 4 bytes, thiscall. Slot 3 of the entity vtable 0x012CDF28 (read from retail .rdata).
// Identity: PDB ?GetParentScript@CSpeedFriend@CQ_GuildTrainingScript@NScript@@UBEPAVCScriptBase@@XZ (the header declares the override); the slot is in LEFT_SMALL (data-referenced only).
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CQ_GuildTrainingScript.h.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_SPEEDFRIEND
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_GuildTrainingScript.h"
CScriptBase* NScript::CQ_GuildTrainingScript::CSpeedFriend::GetParentScript() const
{
    return ParentClass;
}
