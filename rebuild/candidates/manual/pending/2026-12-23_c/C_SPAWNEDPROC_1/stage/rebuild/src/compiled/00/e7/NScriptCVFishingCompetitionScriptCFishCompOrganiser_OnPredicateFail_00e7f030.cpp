// NScript::CV_FishingCompetitionScript::CFishCompOrganiser::OnPredicateFail() -- when the organiser was killed by the hero, fail the competition and spawn the parent script's EndCompetition thread
// Leaf: ?OnPredicateFail@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first).
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E7F030, length 266 bytes, plain `ret`.
// Identity: Ego_r.pdb ?OnPredicateFail@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@EAEXXZ.
// Callees: CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, operator+(const CCharString&, const
//   CCharString&) @ 0x0099F570 (__fastcall, hidden result in ecx, left in edx), operator new @ 0x00BFEA1A (0x3c bytes),
//   CSpawnedFuncBase::CSpawnedFuncBase(const CCharString&, unsigned long) @ 0x00CDD450, CScriptBase::AddSpawnedFunction(
//   CSpawnedFuncBase*, const CCharString&) @ 0x00CB7E50 (catalog "CGuiVarTransferStruct::Add" is propagated); Me's
//   CGameScriptThing slot 18 MsgIsKilledBy; CV_FishingCompetitionScript::EndCompetition @ 0x00E7F140 (the thread's
//   member-function pointer). Vtable: CSpawnedFunc<CV_FishingCompetitionScript> 0x012EA48C.
// Strings: "SCRIPT_NAME_HERO" @ 0x0125D1C8, "EndCompetition" @ 0x012EA63C, "ParentClass." @ 0x012C9934, "" @ 0x0122D70E.
// Layout: CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}, ParentClass +0x14; the retail quest base (landed
//   CheckCompletion 0x00D3AD60): MissionFailed +0x4a; CSpawnedFunc 0x3c bytes (base 0x34, Func +0x34, PClass +0x38).
// Shape: the killed test is an implicit conversion temporary whose result is parked in a frame byte across its
//   destructor; the thread name `CCharString("ParentClass.") + CCharString("EndCompetition")` exists only when the
//   new succeeded, so VC guards its three temporaries with the folded flag mask `mov ebx,7`; the empty region name is an
//   explicit temporary (the landed CheckCompletion shape).
// Identity: slot 5 of the class table 0x012EA620, which the class's own constructor 0x00E7EF70 stores; virtual and private in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_ENDCOMPETITION
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/NScript_CV_FishingCompetitionScript.h"
using NScript::CV_FishingCompetitionScript;

void NScript::CV_FishingCompetitionScript::CFishCompOrganiser::OnPredicateFail()
{
    bool killed = Me.MsgIsKilledBy("SCRIPT_NAME_HERO");
    if (killed) {
        ParentClass->OrganiserKilled = true;
        ParentClass->AddSpawnedFunction(
            new CSpawnedFunc<CV_FishingCompetitionScript>(CCharString("ParentClass.") + CCharString("EndCompetition"), 0,
                                                           ParentClass, &CV_FishingCompetitionScript::EndCompetition),
            CCharString("", -1));
    }
}
