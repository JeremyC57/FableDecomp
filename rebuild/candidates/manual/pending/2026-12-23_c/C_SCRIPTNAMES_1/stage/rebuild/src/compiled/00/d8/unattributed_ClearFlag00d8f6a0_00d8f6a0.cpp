// NScript::CQ_HobbeCaveScript::CHobbeLarder::OnPredicateFail() -- the larder hobbe is gone: no hobbes close by
// Leaf: ?OnPredicateFail@CHobbeLarder@CQ_HobbeCaveScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_HobbeCaveScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D8F6A0, oracle length 8 bytes.
// Retail bytes:  mov eax,[ecx+0x14] ; mov byte ptr [eax+0x6b],0 ; ret
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBELARDER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_HobbeCaveScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_HobbeCaveScript::CHobbeLarder::OnPredicateFail()
{
    ParentClass.HobbesCloseby = false;
}
