// NScript::CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine::OnPredicateFail() -- the surprise balverine was killed: tell the script
// Leaf: ?OnPredicateFail@CKGG_SurpriseBalverine@CV_KnotholeGladeGatesScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (FableWin); the class body is the shared engine/CV_KnotholeGladeGatesScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EA0AB0, oracle length 61 bytes.
// Retail bytes:  push ecx ; push ebx ; push esi ; push -1 ; mov esi,ecx ; push offset "" ; lea ecx,[esp+10h] ; call CCharString::CCharString ; mov eax,[esi+0x8] ; lea ecx,[esi+0x8] ; lea edx,[esp+8] ; push edx ; call [eax+0x48] ; lea ecx,[esp+8] ; mov bl,al ; call CCharString::~CCharString ; test bl,bl ; je E ; mov eax,[esi+0x14] ; mov byte ptr [eax+0x68],1 ; E: pop esi ; pop ebx ; pop ecx ; ret
// Builds a scoped CCharString from the literal (constructor @ 0x0099EBF0, destructor
// @ 0x0099EAE0, labels propagated), calls virtual slot 18 (vtable offset 0x48) of the
// polymorphic member embedded at +0x8 with it, keeps the bool result in bl across the
// string's destructor, and on success sets the byte flag at +0x68 of the object at
// +0x14. Unnamed in the manifest (gap scan). One of 12 bodies of this shape.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_KNOTHOLEGLADEGATESSCRIPT_CKGG_SURPRISEBALVERINE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_KnotholeGladeGatesScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine::OnPredicateFail()
{
    if (Me.MsgIsKilledBy(""))
        ParentClass.FirstBalvDead = true;
}
