// NScript::CQ_BanditCampBossBattleScript::CCROWDBANDITS::GetParentScript -- returns the owning level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CCROWDBANDITS@CQ_BanditCampBossBattleScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D0B370, 4 bytes, thiscall. Slot 3 of the entity vtable 0x012C95F0 (read from retail .rdata).
// Identity: PDB ?GetParentScript@CCROWDBANDITS@CQ_BanditCampBossBattleScript@NScript@@UBEPAVCScriptBase@@XZ (the header declares the override); the slot is in LEFT_SMALL (data-referenced only).
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CQ_BanditCampBossBattleScript.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CROWDBANDITS
#define FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CROWDBANDITS_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_BanditCampBossBattleScript.h"
CScriptBase* NScript::CQ_BanditCampBossBattleScript::CCROWDBANDITS::GetParentScript() const
{
    return &ParentClass;
}
