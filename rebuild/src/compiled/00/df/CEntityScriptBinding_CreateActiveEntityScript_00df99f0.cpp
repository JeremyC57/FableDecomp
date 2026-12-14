// 00df99f0 CEntityScriptBinding<NScript::CQ_TraderConflictEvilScript>::CreateActiveEntityScript
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CCountedPointer<T> / CCPPointerInfo: the retail model from engine/CCountedPointer.h (Naming NF194, 2026-11-20, q5992: replaces the
//   row's global and namespace-local CCountedPointer / CCPPointerInfo models, so ShareData 0x00CE1040 binds the PDB spelling).
//   Per-TU opt-ins: (T*) ctor 0x00CE10B0 and ShareData 0x00CE1040 called out of line (declaration only); dtor 0x00CE1000
//   called but visible (noinline), as the row's models had them.
//   CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
//   CEntityScriptBase: the retail model from engine/CEntityScriptBase.h (vtable 0x012C3224, 7 slots, 0x14: Game +0x04, Me +0x08).
//   Layout: donor CActiveEntityScriptBase size 0x58; PEntityScript +0x34, Flags +0x3c, UID +0x40, Entity +0x48.
//   Layout: partial NScript::CQ_TraderConflictEvilScript view; only observed script-data pointer +0x44 is used. ScriptData is a descriptive member label.
//   Layout: factory retail reads PParentScript +8, Func +0xc, ClassAllocFunc +0x10, ClassAllocValid +0x14, Flags +0x18.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00df99f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_TraderConflictEvilScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z
// Flags: /O2 /Oy /W3 /d2inlS20
// Inline-budget: binding family and deleting destructor as in the Ambush Scam specialization.
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_SHAREDATA_DECL_ONLY
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_TraderConflictEvilScript.h"
#include "engine/CActiveEntityScript.h"
#include "engine/CEntityScriptBinding.h"

template<class T>
CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<T>::CreateActiveEntityScript(
    const CScriptThing& thing, FableNScriptUInt64 uid)
{
    if (ClassAllocValid) {
        CCountedPointer<CEntityScriptBase> script(ClassAllocFunc(*PParentScript, &PParentScript->MasterScriptData, thing));
        script->Init();
        return CCountedPointer<CActiveEntityScriptBase>(new CActiveEntityScript<T>(thing, uid, PParentScript, script, Flags));
    }
    return CCountedPointer<CActiveEntityScriptBase>(new CActiveEntityScript<T>(thing, uid, PParentScript, Func, Flags));
}
template CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<NScript::CQ_TraderConflictEvilScript>::CreateActiveEntityScript(const CScriptThing&, FableNScriptUInt64);
