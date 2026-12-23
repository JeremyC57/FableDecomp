// NScript::CV_BookCollectingScript::`scalar deleting destructor'(unsigned int flags) -- calls the implicit destructor 0x00E57AA0, then frees the object when bit 0 is set
// Leaf: ??_GCV_BookCollectingScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E57A80.
// Name: slot 0 of the script class table (Ego_r+FableWin); the class body is the shared engine/CV_BookCollectingScript.h (C_SCRIPTNAMES_1).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_VIRTUALS
#define FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_EMIT_VFTABLE
#include "fable_string.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CConversation.h"
#include "engine/CV_BookCollectingScript.h"

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CScriptBase* EmitScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new NScript::CV_BookCollectingScript(data, game, 0);
}
}
