// NScript::CV_HiddenBootyScript::CM_HiddenBooty::OnPredicateFail() -- ends the quest later, by the name of the booty thing
// Leaf: ?OnPredicateFail@CM_HiddenBooty@CV_HiddenBootyScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CV_HiddenBootyScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E93020, length 31 bytes.
// Callees: CScriptThing virtual slot 1 (+0x4, on the thing at +8 with 0), the quest interface's virtual slot 281 (+0x464). Shape: the nested call form (the quest's vtable in edi fetched before the inner call), `ret`.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_HIDDENBOOTYSCRIPT_CM_HIDDENBOOTY_VIRTUALS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_HiddenBootyScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_HiddenBootyScript::CM_HiddenBooty::OnPredicateFail()
{
    Game->DeactivateQuestLater(Me.GetName(), 0);
}
