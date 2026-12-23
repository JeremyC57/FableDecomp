// NScript::CV_BanditTollScript::CSafeTrader::OnPredicateFail() -- the safe trader is gone: tell the script
// Leaf: ?OnPredicateFail@CSafeTrader@CV_BanditTollScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CV_BanditTollScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E4A250, oracle length 8 bytes.
// Retail bytes:  mov eax,[ecx+0x14] ; mov byte ptr [eax+0x4d],1 ; ret
// +0x4d. Class and member names are descriptive (vtable-slot label for the class when there is
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_BANDITTOLLSCRIPT_CSAFETRADER_VIRTUALS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_BanditTollScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_BanditTollScript::CSafeTrader::OnPredicateFail()
{
    ParentClass.SafeTraderAppeared = true;
}
