// Leaf: ??_GCQ_GuildTrainingWillScript@NScript@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CQ_GUILDTRAININGWILLSCRIPT_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CQ_GuildTrainingWillScript.h"

inline NScript::CQ_GuildTrainingWillScript::CQ_GuildTrainingWillScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}

namespace {
// Fidelity: scaffolding, not retail. Instantiate the class to emit its vtable.
CScriptBase* NewGuildTrainingWillScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new NScript::CQ_GuildTrainingWillScript(data, game);
}
}
