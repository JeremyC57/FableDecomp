// CQ_DragonBossFightScript::Main() -- the dragon boss fight quest's main: bind the "Dragon", "DBMinion" and "DBSummoner" entity scripts, finish adding scripted entities (locally and in the game), then spawn the DoMission thread
// Leaf: ?Main@CQ_DragonBossFightScript@NScript@@UAEXXZ
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D255E0, 468 bytes (480 with padding), plain `ret` (vtable slot at 0x012CB714).
// Callees: operator new 0x00BFEA1A, CCharString(const char*, long) 0x0099EBF0 / CCharString(const CCharString&)
//   0x0099EC30 / ~CCharString 0x0099EAE0, CScriptBase::AddEntityScriptBinding 0x00CB8230, CScriptBase::
//   PostAddScriptedEntities 0x00CB8930 (manifest "CTCVillage::OnInitialActivate" is propagated), CSpawnedFuncBase
//   0x00CDD450 (CSpawnedFunc vtable 0x012CB720), CScriptBase::AddSpawnedFunction 0x00CB7E50; the nested entity scripts'
//   static __fastcall Alloc functions CDragon 0x00D257D0, CDBMinion 0x00D25C60, CDBSummoner 0x00D25E30 (manifest
//   "CTriangleList" labels are propagated), DoMission 0x00D26190; the game script interface's PostAddScriptedEntities
//   (slot 64, +0x100). Strings: "Dragon" 0x012CB768, "DBMinion" 0x012CB754, "DBSummoner" 0x012CB748, "DoMission"
//   0x012CB73C, "" 0x0122D70E.
// Layout: CEntityScriptBinding<CQ_DragonBossFightScript> (0x1C bytes, vtable 0x012CB760) as the landed
//   CQ_CinemaTestScript::Main 0x00F018B0: EntityScriptName +4, PParentScript +8, Func +0xC (left unset),
//   ClassAllocFunc +0x10, ClassAllocValid +0x14, Flags +0x18.
// Shape: each name string is a temporary guarded by its own bit of one flag word (ebx: 1, 2, 4, 8); the first
//   ClassAllocValid store reuses the 1 just loaded into ebx.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (struct->class; already NScript). Same bytes.
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
};
void* __cdecl operator new(unsigned int size);          // 0x00BFEA1A
// Layout: CSpawnedFuncBase is the retail polymorphic suspendable-process chain from the shared headers
//   (FABLE_RETAIL_SUSPENDABLE_PROCESS opt-in: CSpawnedFuncBase : CSuspendableProcessMicrothread : CASuspendableProcess :
//   CBaseClassNonCopyable : CBaseClass, 0x34 bytes, vtable 0x012C2F9C; ctor 0x00CDD450).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CCountedPointer.h"                     // CCountedPointer<T> for CSpawnedFuncBase::PPredicate (header contract)
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"                         // vtable per instantiation; ctor inline, slot 4 SuspendableProcess

class CScriptThing;
class CScriptDataBase;
class CEntityScriptBase;
class CActiveEntityScriptBase;
#include "engine/CCountedPointer.h"

class __declspec(novtable) CEntityScriptBindingBase { public:
    virtual const CCharString& GetEntityScriptName() const = 0;
};
template <class T> struct CEntityScriptBinding : CEntityScriptBindingBase {
    typedef CCountedPointer<CEntityScriptBase> (__fastcall *TAllocFunc)(T& parent, CScriptDataBase* data, const CScriptThing& thing);
    CCharString     EntityScriptName;                   // +0x04
    T*              PParentScript;                      // +0x08
    void (T::*Func)();                                  // +0x0c
    TAllocFunc      ClassAllocFunc;                     // +0x10
    bool            ClassAllocValid;                    // +0x14
    unsigned long   Flags;                              // +0x18
    CEntityScriptBinding(const CCharString& name, T* parent, TAllocFunc alloc, unsigned long flags)
        : EntityScriptName(name), PParentScript(parent), ClassAllocFunc(alloc), ClassAllocValid(true), Flags(flags) {}
    virtual const CCharString& GetEntityScriptName() const { return EntityScriptName; }
};

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

namespace NScript {
}   // namespace NScript (CScriptBase is global in retail)
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
namespace NScript {
class CQ_DragonBossFightScript : public CScriptBase {
public:
    struct CDragon {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_DragonBossFightScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00D257D0
    };
    struct CDBMinion {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_DragonBossFightScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00D25C60
    };
    struct CDBSummoner {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_DragonBossFightScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00D25E30
    };
    CGameScriptInterface* GSI;                          // +0x40
    void*                 Data;                         // +0x44
    void Main();
    void DoMission();                                   // 0x00D26190
};
void CQ_DragonBossFightScript::Main()
{
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_DragonBossFightScript>("Dragon", this, &CDragon::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_DragonBossFightScript>("DBMinion", this, &CDBMinion::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_DragonBossFightScript>("DBSummoner", this, &CDBSummoner::Alloc, 0));
    PostAddScriptedEntities();
    GSI->PostAddScriptedEntities();
    AddSpawnedFunction(new CSpawnedFunc<CQ_DragonBossFightScript>("DoMission", 0, this, &CQ_DragonBossFightScript::DoMission), CCharString(""));
}
}