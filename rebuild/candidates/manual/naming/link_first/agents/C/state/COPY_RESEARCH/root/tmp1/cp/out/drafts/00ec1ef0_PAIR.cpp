// NScript::CV_RandomPopulationSimScript::CRandomPopulationCreature::Main() -- a randomly populated creature: register an alive-filter over Me; the first time through, attach Me to its village ("PopulationVillageEvil" for type 2, "PopulationVillageGood" for types 0/1) when that village is alive; make Me non-persistent, take it under scripted control and walk it to its exit point until within 2 units; then (non-evil types) lower the current region's population scale by 0.05 clamped to [0,1], remove Me and idle
// Leaf: ?Main@CRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EC1EF0, length 836 bytes, plain `ret`.
// Callees: CIsThingAlive (vtable 0x012C32F0) over the CScriptThing copy ctor 0x004ABE90, ~CIsThingAlive 0x00E241B0,
// RegisterFilter 0x00F35B10, IsActiveThreadTerminating 0x00F35B30; CScriptThing::IsAlive 0x004AB130 (devirtualised on a
// local), ~CScriptThing 0x004AA840 (village exits) and its inline expansion (the GetScriptThing temporary: vtable
// 0x01238C8C, counted-pointer release, operator delete 0x00BFE9BC, ~CBaseClass 0x0099A2E0); scripted-thing handle (vtable
// 0x0127094C) over CBaseObject 0x0099A380, IsValid 0x00CD23B9, Release 0x00CD2770, MoveToPosition 0x007E72F0,
// IsPerformingScriptTask 0x007E7450, GetScriptThing 0x007E7490, dtor 0x007E74D0; IsDistanceFromThingToPositionOver
// 0x00CBE45C (__fastcall); CCharString 0x0099EBF0 / 0x0099EAE0; CGameScriptInterface slots 7 NewScriptFrame,
// 8 StartScriptingEntity, 72 GetThingWithScriptName, 108 RemoveThing, 477 SetThingPersistent, 492 EntityAttachToVillage.
// Literals "PopulationVillageEvil" 0x012F13DC, "PopulationVillageGood" 0x012F13C4; floats 0.05f 0x0125A15C, 0.0f
// 0x0122DEDC, 1.0f 0x0122DED8.
// Layout: Ego_r.pdb CRandomPopulationCreature (48 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
// PMasterData +0x18, Exit +0x1c, MyType +0x28, AttachedToVillage +0x2c; CV_RandomPopulationSimScript is retail = PDB
// - 0x14: CurrentPopulationScale[4] +0x48, CurrentPopulationRegion +0x5c.
// Shape: the two village arms are identical apart from the literal and VC7.1 cross-jumps them; the landed
// CHTG_FreedomFighter::Main 0x00D701C0 walk loop; the village ~CScriptThing exits call it out of line by VC7.1's per-site frequency rule (docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Naming wave 35: identity reg 00ec1959 "RandomPopulationVillager" in 00ec1910; Alloc 00ec1b70; vtable 012f1390 slot 1; PDB ?Main@CRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CRandomPopulationCreature::Main (wave3/labels_alloc.tsv); PDB ?Main@CRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CRandomPopulationCreature@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CV_RandomPopulationSimScript moved into NScript); same bytes.
namespace NScript { class CPredicateBase; }
#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
struct CCountBlock { long References; void (__fastcall* DeleteFunc)(void* data); void* Data; };
struct CCountedPointer {                                // CCountedPointer<CScriptThing>: {Data, Info}
    void* Data;
    CCountBlock* Info;
    ~CCountedPointer()
    {
        if (Info) {
            --Info->References;
            if (Info->References == 0) {
                Info->DeleteFunc(Info->Data);
                delete Info;
            }
        }
        Data = 0;
        Info = 0;
    }
};
#define VPAD1(a) virtual void a() const;
#define VPAD2(a) VPAD1(a##0) VPAD1(a##1)
#define VPAD4(a) VPAD2(a##0) VPAD2(a##1)
#define VPAD8(a) VPAD4(a##0) VPAD4(a##1)
#define VPAD16(a) VPAD8(a##0) VPAD8(a##1)
#define VPAD32(a) VPAD16(a##0) VPAD16(a##1)
#define VPAD64(a) VPAD32(a##0) VPAD32(a##1)
#define VPAD128(a) VPAD64(a##0) VPAD64(a##1)
#define VPAD256(a) VPAD128(a##0) VPAD128(a##1)
#include "engine/fable_slot_types.h"
class CScriptThing : public CBaseClass { public:                      // 12 bytes, vtable 0x01238C8C {vptr, PImp}
    
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 78
#include "engine/CScriptThingSlots.h"
                                 // slots 1..5
                                // slots 7..74
    CCountedPointer PImp;
    CScriptThing(const CScriptThing& other);            // 0x004ABE90
    ~CScriptThing() { }                   // out of line 0x004AA840
};
#define FABLE_RETAIL_NSCRIPT
#include "engine/CPredicateBase.h"
#undef FABLE_RETAIL_NSCRIPT
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                                  // vtable 0x012C32F0
    CScriptThing Thing;
    CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const;
    virtual ~CIsThingAlive() { }                                   // 0x00E241B0
};
}
using NScript::CIsThingAlive;
struct CCountedPointerWords { void* Data; void* Info; };
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
enum EScriptEntityMoveType;
class CScriptGameResourceObjectScriptedThingBase : public CBaseObject { public:   // vtable 0x0127094C
    CCountedPointerWords PImp;
    CScriptGameResourceObjectScriptedThingBase() { PImp.Data = 0; PImp.Info = 0; }
    virtual ~CScriptGameResourceObjectScriptedThingBase();   // 0x007E74D0
    bool IsValid() const;                                 // 0x00CD23B9
    void Release();                                     // 0x00CD2770
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 29
#include "engine/CScriptGameResourceObjectScriptedThingBaseSlots.h"
};
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
bool __fastcall IsDistanceFromThingToPositionOver(const CScriptThing& thing, const C3DVector& pos, float distance);   // 0x00CBE45C
class CGameScriptInterface { public:
    VPAD4(pa) VPAD2(pb) VPAD1(pc)                                                    // slots 0..6
    virtual void NewScriptFrame() const;                                             // slot 7 (+0x1c)
    virtual bool StartScriptingEntity(const CScriptThing& thing, CScriptGameResourceObjectScriptedThingBase& object, EScriptAIPriority priority);   // slot 8 (+0x20)
    VPAD32(qa) VPAD16(qb) VPAD8(qc) VPAD4(qd) VPAD2(qe) VPAD1(qf)                    // slots 9..71
    virtual CScriptThing GetThingWithScriptName(const CCharString& name) const;      // slot 72 (+0x120)
    VPAD32(ra) VPAD2(rb) VPAD1(rc)                                                   // slots 73..107
    virtual void RemoveThing(const CScriptThing& thing, bool a, bool b) const;       // slot 108 (+0x1b0)
    VPAD256(sa) VPAD64(sb) VPAD32(sc) VPAD16(sd)                           // slots 109..476
    virtual void SetThingPersistent(const CScriptThing& thing, bool persistent) const;   // slot 477 (+0x774)
    VPAD8(ua) VPAD4(ub) VPAD2(uc)                                                    // slots 478..491
    virtual void EntityAttachToVillage(const CScriptThing& thing, const CScriptThing& village) const;   // slot 492 (+0x7b0)
};
namespace NScript {
class CV_RandomPopulationSimScript {
public:
    unsigned char _pad00[0x48];
    float CurrentPopulationScale[4];                    // +0x48
    bool  HighDetailSimulationActive;                   // +0x58
    long  CurrentPopulationRegion;                      // +0x5c
public:
    class CRandomPopulationCreature; // the entity class below (naming wave 35)
};
}
using NScript::CV_RandomPopulationSimScript;
class CScriptBase;
class CPersistContext;
class CGameScriptInterface;
class CEntityScriptBase
{
public:
    virtual ~CEntityScriptBase();     // 0x00F35B40; the seven slots of the class table 0x012C3224
    virtual void Main() = 0;
    virtual void Init();
    virtual CScriptBase* GetParentScript() const = 0;
    virtual void OnPersist(CPersistContext&);
    virtual void OnPredicateFail();
    virtual void OnInterrupted();

       // retail slot 0 (the stand-in is polymorphic, as retail: the vptr moves here)

public:
    bool IsActiveThreadTerminating() const;   // 0x00F35B30
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
public:
    CGameScriptInterface* Game;
    CScriptThing Me;
};

namespace NScript {
class CV_RandomPopulationSimScript::CRandomPopulationCreature : public CEntityScriptBase {
public:
                                            // +0x08
    CV_RandomPopulationSimScript* ParentClass;          // +0x14
    void* PMasterData;                                  // +0x18 CQ_SunnyvaleMasterData*
    CScriptThing Exit;                                  // +0x1c
    long MyType;                                        // +0x28
    bool AttachedToVillage;                             // +0x2c
private:
    virtual void Main();                          // PDB ?Main@CRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@EAEXXZ
    virtual void Init();
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
};
}

// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_RandomPopulationSimScript::CRandomPopulationCreature::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    if (!AttachedToVillage) {
        if (IsActiveThreadTerminating())
            return;
        AttachedToVillage = true;
        if (MyType == 2) {
            if (IsActiveThreadTerminating())
                return;
            CScriptThing village = Game->GetThingWithScriptName("PopulationVillageEvil");
            if (village.IsAlive()) {
                if (IsActiveThreadTerminating())
                    return;
                Game->EntityAttachToVillage(Me, village);
            }
        } else if (MyType == 0 || MyType == 1) {
            if (IsActiveThreadTerminating())
                return;
            CScriptThing village = Game->GetThingWithScriptName("PopulationVillageGood");
            if (village.IsAlive()) {
                if (IsActiveThreadTerminating())
                    return;
                Game->EntityAttachToVillage(Me, village);
            }
        }
    }
    Game->SetThingPersistent(Me, false);
    CScriptGameResourceObjectScriptedThingBase handle;
    if (handle.IsValid())
        handle.Release();
    while (!Game->StartScriptingEntity(Me, handle, (EScriptAIPriority)1)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    {
    C3DVector exitPos = Exit.GetPos();
    while (IsDistanceFromThingToPositionOver(handle.GetScriptThing(), exitPos, 2.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        handle.MoveToPosition(exitPos, 0.0f, (EScriptEntityMoveType)0, false, true);
        while (handle.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
    }
    }
    if (IsActiveThreadTerminating())
        return;
    if (MyType != 2) {
        if (IsActiveThreadTerminating())
            return;
        ParentClass->CurrentPopulationScale[ParentClass->CurrentPopulationRegion] -= 0.05f;
        if (ParentClass->CurrentPopulationScale[ParentClass->CurrentPopulationRegion] < 0.0f)
            ParentClass->CurrentPopulationScale[ParentClass->CurrentPopulationRegion] = 0.0f;
        else if (ParentClass->CurrentPopulationScale[ParentClass->CurrentPopulationRegion] > 1.0f)
            ParentClass->CurrentPopulationScale[ParentClass->CurrentPopulationRegion] = 1.0f;
    }
    Game->RemoveThing(Me, false, true);
    do
        Game->NewScriptFrame();
    while (!IsActiveThreadTerminating());
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_RandomPopulationSimScript::CRandomPopulationCreature& other) { return new NScript::CV_RandomPopulationSimScript::CRandomPopulationCreature(other); }
}
