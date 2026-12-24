// NScript::CQ_GuildTrainingWillScript::Alloc(CScriptDataBase* data,CGameScriptInterfaceBase& game) -- Allocate the original typed script object.
// Leaf: ?Alloc@CQ_GuildTrainingWillScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Grade: RELOCATION_MATCH (wave-2 sec6: length from the retail bytes, BOUNDS_FIX/oracle_extra; moved onto the shared
//   retail NScript headers CLevelScriptBase.h/CScriptThing.h/CCountedPointer.h, bytes unchanged)
// Identity: own script-info registration00cd62fe literalQ_GuildTrainingWill -> factory -> constructor00d5dc50/vtable012d1038; exact original PDB signature.
// Layout: Ego_r.pdb fields at retail offsets, 108 bytes (the size 0x00D61BB0 allocates).
// Headers: the class with its implicit destructor from engine/CQ_GuildTrainingWillScript.h (over engine/CLevelScriptBase.h, CScriptBase 0x40, Game +0x40,
//   MasterScriptData +0x44); the vector from stlport/fable_containers.h, its destructor 0x008AC970 called out of line as in retail.
#define FABLE_RETAIL_CQ_GUILDTRAININGWILLSCRIPT_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CQ_GUILDTRAININGWILLSCRIPT_ALLOC
#include "engine/CQ_GuildTrainingWillScript.h"
inline NScript::CQ_GuildTrainingWillScript::CQ_GuildTrainingWillScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
CScriptBase* FABLE_FASTCALL NScript::CQ_GuildTrainingWillScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_GuildTrainingWillScript(data, game);
}
