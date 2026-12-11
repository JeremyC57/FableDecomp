#ifndef FABLE_ENGINE_CQS_SCYTHEINFOSCRIPT_H
#define FABLE_ENGINE_CQS_SCYTHEINFOSCRIPT_H
#ifdef FABLE_RETAIL_SCYTHE_INFO_PASS30
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"

namespace NScript {
class CQ_SunnyvaleMasterData;
class CQS_ScytheInfoScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQS_ScytheInfoScript(CScriptDataBase*, CGameScriptInterfaceBase&);
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
#ifdef FABLE_RETAIL_SCYTHE_INFO_CUTSCENE_MEMBER_PASS32
    void PlayCutscene(CCharString, bool);
#endif
    bool MissionSucceeded;
    std::map<CCharString,CCharString> cs_args;
    std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> cs_chars;
    class CScytheMarker;
    class CScytheNearOracle;
#ifdef FABLE_RETAIL_CQS_SCYTHEINFOSCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00E2AB00 NScript::CQS_ScytheInfoScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the script
    // factory ?Alloc@CQS_ScytheInfoScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb +
    // FableWin.pdb; public static __fastcall), defined in the class so that a row taking its address emits it pick-any. Its constructor
    // 0x00E299F0 ??0CQS_ScytheInfoScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb) is
    // declared above. In-class Alloc body only, no layout change.
public:
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CQS_ScytheInfoScript(data, game); }
#endif
};
class CQS_ScytheInfoScript::CScytheMarker : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQS_ScytheInfoScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
protected:
    CQS_ScytheInfoScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    virtual void Main();
};
class CQS_ScytheInfoScript::CScytheNearOracle : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQS_ScytheInfoScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
protected:
    CQS_ScytheInfoScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    virtual void Init();
    virtual void Main();
};
}
// Layout: the original constructor places its map members after the byte at +48h.
// The two PDBs identify both nested entities' parent reference and master-data pointer.
FABLE_STATIC_ASSERT_AT(48, sizeof(NScript::CQS_ScytheInfoScript)==0x64);
FABLE_STATIC_ASSERT_AT(49, sizeof(NScript::CQS_ScytheInfoScript::CScytheMarker)==0x1c);
FABLE_STATIC_ASSERT_AT(50, sizeof(NScript::CQS_ScytheInfoScript::CScytheNearOracle)==0x1c);
#endif
#endif
