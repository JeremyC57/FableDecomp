//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Naming wave 28 (family sfb): the base destructor is ??1CSpawnedFuncBase@@UAE@XZ 0x00CDD4C0 (chunk 696: the ctor 0x00CDD450 stores vtable
//   0x012C2F9C, whose ??_G 0x00CDD4A0 calls it; Ego_r.pdb + FableWin.pdb), called qualified. Was the free
//   __fastcall ?AutoTinyCompositeDestructor@@YIXPAX@Z stand-in.
//   Naming (NF423, 2026-11-25): the member release 0x00CE1000 now binds its PDB spelling ??1?$CCountedPointer@VCEntityScriptBase@@@@QAE@XZ
//   (FableWin.pdb name set; the self row's Leaf; retail calls 0x00CE1000 here), called on the +0x34 member through the shared
//   engine/CCountedPointer.h under FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY (declaration only: retail calls the out-of-line COMDAT);
//   was the free stand-in ?AutoTinySecondMemberDestructor@@YIXPAX@Z. Object otherwise unchanged.
//   CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00df9b50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??_G?$CActiveEntityScript@VCQ_TraderConflictEvilScript@NScript@@@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /d2inlS20
// Grade the deleting entry from the 00DF99F0 specialization. Link that unit once.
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
