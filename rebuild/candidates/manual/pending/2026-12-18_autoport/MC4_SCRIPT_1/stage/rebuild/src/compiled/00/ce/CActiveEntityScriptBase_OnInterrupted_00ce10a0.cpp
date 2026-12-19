// CActiveEntityScriptBase::OnInterrupted() -- forward the interruption to the bound entity script (PEntityScript, slot 6 OnInterrupted), if one is bound
// Leaf: ?OnInterrupted@CActiveEntityScriptBase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE10A0, 13 bytes: `mov ecx,[ecx+34h] ; test ; je ; mov eax,[ecx] ; jmp [eax+18h] ; ret`.
// Identity: slot 6 of the CActiveEntityScriptBase vtable 0x012C3594 (and of every CActiveEntityScript<T> vtable, e.g. 0x012C35AC / 0x012C6974 /
// 0x012C7DB8), after its sibling slot 5 OnPredicateFail 0x00CE1090 (landed); Ego_r.pdb 0x00CC45B0 ?OnInterrupted@CActiveEntityScriptBase@@UAEXXZ.
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"                                   // CCharString for CSpawnedFuncBase (header contract)
#include "engine/CActiveEntityScriptBase.h"
#include "engine/CEntityScriptBase.h"

void CActiveEntityScriptBase::OnInterrupted()
{
    if (PEntityScript.Get())
        PEntityScript->OnInterrupted();
}
