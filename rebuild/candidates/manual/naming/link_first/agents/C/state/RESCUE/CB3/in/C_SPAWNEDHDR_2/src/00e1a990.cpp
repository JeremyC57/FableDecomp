// CQ_WizardBattleScript::Main() -- the Hook Coast wizard (Maze) battle main: initialise, bind the screamer / Maze / EndGameBarrier entity scripts, cache music sets 0x33 and 0x34 and spawn WatchForTermination and DoMission
// Leaf: ?Main@CQ_WizardBattleScript@NScript@@UAEXXZ
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E1A990, 0x397 bytes, plain `ret`.
// Label: manifest "CV_MurderTwistScript::Main" is propagated; the class is CQ_WizardBattleScript (vtable 0x012E0F54,
//   object size 0x80 = Ego_r 148 - 0x14, allocated at 0x00E1D9F0; HKC_* / Screamer / Maze binding names match its
//   Maze / NumberOfScreamersAlive members in Ego_r.pdb).
// Callees: InitialiseVariables 0x00E1AD30 (NF345: FableWin.pdb CQ_WizardBattleScript::InitialiseVariables, called first by the
//   debug Main and placed after Main as retail; the body zeroes the script variables +0x48..+0x54; Init is 0x00E1A870), operator new 0x00BFEA1A, CCharString
//   0x0099EBF0 / 0x0099EC30 / ~ 0x0099EAE0, AddEntityScriptBinding 0x00CB8230 (binding vtable 0x012E0FCC),
//   CScriptBase::PostAddScriptedEntities 0x00CB8930, CSpawnedFuncBase 0x00CDD450 (spawn vtable 0x012E0F68),
//   AddSpawnedFunction 0x00CB7E50; threads WatchForTermination 0x00E1AD60, DoMission 0x00E1C0F0;
//   CGameScriptInterface slots 64 PostAddScriptedEntities, 698 CacheMusicSet.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
// NF351 (2026-11-24, T3 nf348 self port, in place): Main is the PDB's public virtual override ?Main@CQ_WizardBattleScript@NScript@@UAEXXZ
//   (Ego_r.pdb + FableWin.pdb; retail vtable 0x012E0F54 slot 2 = 0x00E1A990). The local CScriptBase model declares the five PDB
//   virtuals in retail slot order (declarations only; the pad shrinks by the vptr, Game stays at +0x40), so `void Main();` below
//   overrides slot 2 (NF299 Q3 / NF303 Q1). The TU emits no CScriptBase / CQ_WizardBattleScript vftable or RTTI; same bytes.
#include "fable_compiler.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
};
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

class CGameScriptInterface;
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
class CPersistContext;
class CScriptBase { public:                                     // retail 0x40 bytes
    // NF351 option B (in place, NF299 Q3 / NF303 Q1): the PDB virtuals in retail slot order (vtable 0x012C1648), declarations only,
    //   so the override below is the PDB's public virtual Main (UAE); the pad shrinks by the vptr, every offset is kept.
    virtual ~CScriptBase();                                                           // slot 0
protected:
    virtual void RegisterMain();                                                      // slot 1
    virtual void Main();                                                              // slot 2
    virtual void Init();                                                              // slot 3
public:
    virtual void OnPersist(CPersistContext&);                                         // slot 4
    unsigned char _body[0x3c];
    bool IsActiveThreadTerminating();                                                 // 0x00CB7940
    void AddSpawnedFunction(CSpawnedFuncBase* func, const CCharString& regionName);   // 0x00CB7E50
    void AddEntityScriptBinding(CEntityScriptBindingBase* binding);                   // 0x00CB8230
    void PostAddScriptedEntities();                                                   // 0x00CB8930
    FABLE_FORCEINLINE void SpawnFunction(CSpawnedFuncBase* func, const char* regionName = "") { AddSpawnedFunction(func, CCharString(regionName)); }
};
namespace NScript {
class CQ_WizardBattleScript : public CScriptBase {
public:
    struct CHKC_VillagerScreamer {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_WizardBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00E1B100
    };
    struct CHKC_ScreamerPoint {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_WizardBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00E1B660
    };
    struct CChasingScreamer {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_WizardBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00E1AE50
    };
    struct CInitialScreamerPoint {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_WizardBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00E1BB80
    };
    struct CHKC_Maze {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_WizardBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00E1B950
    };
    struct CEndGameBarrier {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_WizardBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00E1BA60
    };
    CGameScriptInterface* Game;                          // +0x40
    void* PMasterData;                                   // +0x44
    void Main();
    void InitialiseVariables();                          // 0x00E1AD30
    void WatchForTermination();                          // 0x00E1AD60
    void DoMission();                                    // 0x00E1C0F0
};
} // namespace NScript
using NScript::CQ_WizardBattleScript;

void NScript::CQ_WizardBattleScript::Main()
{
    InitialiseVariables();
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_WizardBattleScript>("HKC_VillagerScreamer", this, &CHKC_VillagerScreamer::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_WizardBattleScript>("HKC_ScreamerPoint", this, &CHKC_ScreamerPoint::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_WizardBattleScript>("ChasingScreamer", this, &CChasingScreamer::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_WizardBattleScript>("InitialScreamerPoint", this, &CInitialScreamerPoint::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_WizardBattleScript>("HKC_Maze", this, &CHKC_Maze::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_WizardBattleScript>("EndGameBarrier", this, &CEndGameBarrier::Alloc, 1));
    PostAddScriptedEntities();
    Game->PostAddScriptedEntities();
    Game->CacheMusicSet((EMusicSetType)0x33);
    Game->CacheMusicSet((EMusicSetType)0x34);
    SpawnFunction(new CSpawnedFunc<CQ_WizardBattleScript>("WatchForTermination", 0, this, &NScript::CQ_WizardBattleScript::WatchForTermination));
    SpawnFunction(new CSpawnedFunc<CQ_WizardBattleScript>("DoMission", 0, this, &NScript::CQ_WizardBattleScript::DoMission));
}