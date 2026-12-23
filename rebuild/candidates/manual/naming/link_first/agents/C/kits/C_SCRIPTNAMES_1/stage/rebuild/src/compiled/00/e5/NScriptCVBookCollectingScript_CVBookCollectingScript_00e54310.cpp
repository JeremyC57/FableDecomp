// CV_BookCollectingScript::CV_BookCollectingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script ctor: script base, interface/data pair, vtable 0x012E5EFC, empty BookReactions vector, the Boy/Girl entity handles and three empty book vectors
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the self: ??0CV_BookCollectingScript@NScript@@QAE@PAXPAVCGameScriptInterface@@@Z -> ??0CV_BookCollectingScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r + FableWin)
// Leaf: ??0CV_BookCollectingScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E54310, length 147 bytes (padded to 160), `ret 8`.
// Catalog label "CV_BanditCampPathScript" is wrong: the factory 0x00E57A50 (`push 0B8h`, this ctor) is registered
// at 0x00CD849C under "S_VBC" / "V_BookCollecting", and the PDB CV_BookCollectingScript layout fits the stores.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x0099A380 (x2).
// Layout (retail; PDB -0x14 up to the first vector, retail STLport vectors are 12 bytes): BookReactions +0x4c,
// seh_Boy +0x58, seh_Girl +0x68 (CScriptGameResourceObjectScriptedThingBase, vtable 0x0127094C), bools/longs
// +0x78..+0x93 (not initialised), BookDef +0x94, BookDonated +0xa0, BookOwned +0xac (retail size 0xB8).
// The class, with its virtual functions and members, is the shared engine/CV_BookCollectingScript.h (C_SCRIPTNAMES_1). The row had a class
//   model of its own, whose vectors had no destructor. The empty body is retail's: every store comes from the bases and the members.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_VIRTUALS
#define FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_CTOR
#include "fable_string.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CConversation.h"
#include "engine/CV_BookCollectingScript.h"

namespace NScript {
CV_BookCollectingScript::CV_BookCollectingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
}
