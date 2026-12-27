// Leaf: ?CheckCompletion@CQ_FireHeartScript@NScript@@QAEXXZ
// NScript::CQ_FireHeartScript::CheckCompletion() -- after a round: when every prophet has been freed or killed play the Fireheart outro and mark the mission succeeded, otherwise spawn the StartRound thread for the next round
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D3AD60, length 212 bytes, plain `ret`.
// Identity: Ego_r.pdb `?CheckCompletion@CQ_FireHeartScript@NScript@@QAEXXZ`.
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; CQ_FireHeartScript::PlayCutscene(CCharString) 0x00D39330
// (Ego_r.pdb `?PlayCutscene@CQ_FireHeartScript@NScript@@QAEXVCCharString@@@Z`; catalog label "Game_InitializeRound" is
// propagated); operator new 0x00BFEA1A; CSpawnedFuncBase::CSpawnedFuncBase(const CCharString&, unsigned long)
// 0x00CDD450; CScriptBase::AddSpawnedFunction(CSpawnedFuncBase*, const CCharString&) 0x00CB7E50 (Ego_r.pdb
// `?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z`; catalog label
// "CGuiVarTransferStruct::Add" is propagated); CQ_FireHeartScript::StartRound 0x00D39960 (stored as the thread's
// member-function pointer); CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0.
// Strings: "CS_FIREHEART_OUTRO" @ 0x012CD418, "StartRound" @ 0x012CD228, "" @ 0x0122D70E.
// Layout: retail quest base 0x48 bytes; MissionSucceeded +0x49, FreedProphets +0x64, KilledProphets +0x68,
// NumberOfProphets +0x78 (Ego_r.pdb less 0x14 and 4 per map); CSpawnedFunc<CQ_FireHeartScript> is 0x3C bytes (the
// 0x34-byte CSpawnedFuncBase, Func +0x34, PClass +0x38; vtable 0x012CCBA4).
// Shape: both arms open with a termination return (VC hoists only `mov ecx,edi`); the cutscene name is built straight
// in PlayCutscene's argument slot (`push ecx ; mov ecx,esp`: a by-value CCharString with a user copy constructor);
// the thread's name is an implicit conversion temporary that exists only when operator new succeeded, so VC guards
// its destructor with a flag bit in ebx; the empty region name is an explicit temporary (the ctor's eax is pushed).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CQ_FIREHEARTSCRIPT_PRISONER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CQ_FireHeartScript.h"
using NScript::CQ_FireHeartScript;

void NScript::CQ_FireHeartScript::CheckCompletion()
{
    if (FreedProphets + KilledProphets == NumberOfProphets) {
        if (IsActiveThreadTerminating())
            return;
        PlayCutscene(CCharString("CS_FIREHEART_OUTRO", -1));
        MissionSucceeded = true;
        return;
    }
    if (IsActiveThreadTerminating())
        return;
    AddSpawnedFunction(new CSpawnedFunc<CQ_FireHeartScript>("StartRound", 0, this, &CQ_FireHeartScript::StartRound),
                       CCharString("", -1));
}
