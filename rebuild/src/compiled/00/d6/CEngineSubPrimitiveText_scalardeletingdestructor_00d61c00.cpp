//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF48 (round 7): the +0x60 member is an STLport 4.6.2 std::vector<CScriptThing> (shared stlport/fable_containers.h, included first so
//   the overlay opt-in applies; engine/CScriptThing.h for the element); its destructor is ~vector<CScriptThing> 0x008AC970, called out of
//   line (FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE) where a free __fastcall stand-in named it before.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00d61c00 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
