// NScript::CQ_HobbeCaveScript::CHobbeRoaming::OnPredicateFail() -- the roaming hobbe is gone: no hobbes close by
// Leaf: ?OnPredicateFail@CHobbeRoaming@CQ_HobbeCaveScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (FableWin); the class body is the shared engine/CQ_HobbeCaveScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D8F5B0, oracle length 8 bytes.
// Retail bytes:  mov eax,[ecx+0x14] ; mov byte ptr [eax+0x6b],0 ; ret
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_HOBBEROAMING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_HobbeCaveScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_HobbeCaveScript::CHobbeRoaming::OnPredicateFail()
{
    ParentClass->HobbesCloseby = false;
}
