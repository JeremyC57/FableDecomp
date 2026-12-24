// NScript::CQ_BountyHuntScript::CBH_GangLeader::Init() -- reset the gang leader's hit count, stage flags and health marks, then register the parent bounty-hunt script's WatchForLeaderKilled and WatchForDecapitation callbacks
// Leaf: ?Init@CBH_GangLeader@CQ_BountyHuntScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members References->RefCount are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: two-view-CScriptThing -- byte-exact, but models CScriptThing as two classes (inline and out-of-line copy/dtor) where retail had one; merge once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Naming wave 29 (family sfbr): the thread class derives from the retail CSpawnedFuncBase (engine/CSpawnedFuncBase.h; Ego_r.pdb / FableWin.pdb
//   ??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z 0x00CDD450, implicit ??1CSpawnedFuncBase@@UAE@XZ 0x00CDD4C0). Was the invented
//   CScriptProcessBaseRuntime / CSpawnedFuncBaseRuntime pair (virtual ~CSpawnedFuncBaseRuntime, RuntimeHookCDD410 / CDD420).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D16DC0, length 519 bytes (vtable 0x012CA5CC).
// Callees: operator new @ 0x00BFEA1A (0x48), CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0,
//          operator+ @ 0x0099F570, CSpawnedFuncBase ctor @ 0x00CDD450, CScriptThing copy @ 0x004ABE90 / dtor
//          @ 0x004AA840, CQ_BountyHuntScript::Add @ 0x00CB7E50. Strings "ParentClass." 0x012C9934,
//          "WatchForLeaderKilled" 0x012CA694, "WatchForDecapitation" 0x012CA67C, "" 0x0122D70E. Spawned-func vtable
//          0x012CA5E0, callbacks 0x00D17090 / 0x00D16FD0.
// Layout: Ego_r.pdb CBH_GangLeader (44 bytes): ParentClass +0x14, PMasterData +0x18, hitCount +0x1c, stage1..4Done
//         +0x20..+0x23, HealthInitial +0x24, HealthCurrent +0x28; the spawned-func model is the landed
//         CAT_BanditContact::Init 0x00F09640.
// Shape: the member resets come first (the float zeros are integer stores from the cached zero register), then the
//         landed two-callback body.
// Naming wave 35: identity reg 00d136d1 "BH_GangLeader" in 00d13580; Alloc 00d16380; vtable 012ca5c4 slot 2; PDB ?Init@CBH_GangLeader@CQ_BountyHuntScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CBH_GangLeader::Init (wave3/labels_alloc.tsv); PDB ?Init@CBH_GangLeader@CQ_BountyHuntScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init@CBH_GangLeader@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own); outer stand-in CQ_BountyHuntScript moved into NScript); same bytes.
// Naming (NF464, queue nf458 line 0x00D17090): the two script callbacks take the retail CScriptThing by value (engine/CScriptThing.h, the
//   class this row already includes), as Ego_r.pdb + FableWin.pdb spell them and the landed self 0x00D17090 defines; was the local
//   CScriptThingRuntime view (UCScriptThingRuntime). Only the member-pointer parameter type changes: the functor stays the row's local
//   model and keeps its CScriptThingStored copy (Revisit marker above unchanged).
#include <new>
#include "fable_string.h"
#include "engine/CScriptThing.h"

#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"

struct CScriptThingRuntime {
    virtual ~CScriptThingRuntime(); // CScriptThing RTTI slot 0, 0x004AB170
    CScriptThingRuntime* PImp_Data;
    CCPPointerInfo* PImp_Info;
    virtual const CCharString& GetName() const;       // slot 1, 0x004AA8B0
    virtual CCharString GetDefName() const;           // slot 2, 0x004AA8D0
    virtual CCharString GetDataString() const;        // slot 3, 0x004AA900
    virtual void SetDataString(const CCharString&);   // slot 4, 0x004AA930
    virtual C3DVector GetFocalPos() const;            // slot 5, 0x004AA940
    virtual const C3DVector& GetPos() const;          // slot 6, 0x004AA980
    CScriptThingRuntime() : PImp_Data(0), PImp_Info(0) {}
    CScriptThingRuntime(const CScriptThingRuntime& other)
        : PImp_Data(other.PImp_Data), PImp_Info(other.PImp_Info)
    { if (PImp_Info) ++PImp_Info->RefCount; }
    CScriptThingRuntime(const struct CScriptThingStored& other);
};
#if defined(_MSC_VER)
FABLE_STATIC_ASSERT(sizeof(CScriptThingRuntime) == sizeof(CScriptThing));
#endif

// Same retail CScriptThing view, using the native out-of-line copy constructor
// for CSpawnedFunc1::Par1; the caller's by-value argument uses the inline copy above.
struct CScriptThingStored {
    virtual ~CScriptThingStored();
    CScriptThingRuntime* PImp_Data;
    CCPPointerInfo* PImp_Info;
    virtual const CCharString& GetName() const;
    virtual CCharString GetDefName() const;
    virtual CCharString GetDataString() const;
    virtual void SetDataString(const CCharString&);
    virtual C3DVector GetFocalPos() const;
    virtual const C3DVector& GetPos() const;
    CScriptThingStored(const CScriptThingRuntime& other); // retail 0x004ABE90
};
inline CScriptThingRuntime::CScriptThingRuntime(const CScriptThingStored& other)
    : PImp_Data(other.PImp_Data), PImp_Info(other.PImp_Info)
{ if (PImp_Info) ++PImp_Info->RefCount; }

// CSpawnedFuncBase: the retail model of engine/CSpawnedFuncBase.h (FABLE_RETAIL_SUSPENDABLE_PROCESS: : CSuspendableProcessMicrothread
//   : CASuspendableProcess : CBaseClassNonCopyable : CBaseClass, 0x34, vtable 0x012C2F9C; ctor 0x00CDD450, implicit dtor 0x00CDD4C0).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CSpawnedFuncBase.h"

struct CSpawnedFuncBounty;
namespace NScript {
class CQ_BountyHuntScript {
public:
    void WatchForLeaderKilled(CScriptThing thing);   // 0x00D17090 (Ego_r + FableWin ?WatchForLeaderKilled@CQ_BountyHuntScript@NScript@@QAEXVCScriptThing@@@Z)
    void WatchForDecapitation(CScriptThing thing);   // 0x00D16FD0 (Ego_r + FableWin ?WatchForDecapitation@CQ_BountyHuntScript@NScript@@QAEXVCScriptThing@@@Z)
    void Add(CSpawnedFuncBounty* function, const CCharString& name); // 0x00CB7E50
public:
    class CBH_GangLeader;            // the entity class below (naming wave 35)
};
}
using NScript::CQ_BountyHuntScript;
typedef void (CQ_BountyHuntScript::*SpawnedScriptCallback)(CScriptThing);
struct CSpawnedFuncBounty : CSpawnedFuncBase {
    SpawnedScriptCallback Func;
    CQ_BountyHuntScript* PClass;
    CScriptThingStored Par1;
    virtual void SuspendableProcess(); // vtable 0x012CA5E0
    CSpawnedFuncBounty(const CCharString& name, unsigned long id,
                       SpawnedScriptCallback func, CQ_BountyHuntScript* owner,
                       CScriptThingRuntime par1);
};
#if defined(_MSC_VER)
FABLE_STATIC_ASSERT(sizeof(CSpawnedFuncBounty) == 0x48);
#endif

namespace NScript {
class CQ_BountyHuntScript::CBH_GangLeader {
public:
        void* GSI;                               // +0x04
    CScriptThingRuntime Thing;               // +0x08
    CQ_BountyHuntScript* ParentClass;        // +0x14
    void* PMasterData;                       // +0x18
    long hitCount;                           // +0x1c
    bool stage1Done;                         // +0x20
    bool stage2Done;                         // +0x21
    bool stage3Done;                         // +0x22
    bool stage4Done;                         // +0x23
    float HealthInitial;                     // +0x24
    float HealthCurrent;                     // +0x28
private:
    virtual void Init();                          // PDB ?Init@CBH_GangLeader@CQ_BountyHuntScript@NScript@@EAEXXZ
};
}
typedef NScript::CQ_BountyHuntScript::CBH_GangLeader CBH_GangLeader;    // global spelling used below
#if defined(_MSC_VER)
FABLE_STATIC_ASSERT(offsetof(CBH_GangLeader, ParentClass) == 0x14);
FABLE_STATIC_ASSERT(offsetof(CBH_GangLeader, HealthCurrent) == 0x28);
#endif

CSpawnedFuncBounty::CSpawnedFuncBounty(const CCharString& name, unsigned long id,
                                       SpawnedScriptCallback func, CQ_BountyHuntScript* owner,
                                       CScriptThingRuntime par1)
    : CSpawnedFuncBase(name, id), Func(func), PClass(owner), Par1(par1)
{
}

CCharString FABLE_FASTCALL operator+(const CCharString& left, const CCharString& right);

void NScript::CQ_BountyHuntScript::CBH_GangLeader::Init()
{
    hitCount = 0;
    HealthInitial = 0;
    HealthCurrent = 0;
    stage1Done = false;
    stage2Done = false;
    stage3Done = false;
    stage4Done = false;
    ParentClass->Add(
        new CSpawnedFuncBounty(
            CCharString("ParentClass.", -1) + CCharString("WatchForLeaderKilled", -1),
            0, &CQ_BountyHuntScript::WatchForLeaderKilled, ParentClass, Thing),
        CCharString("", -1));
    ParentClass->Add(
        new CSpawnedFuncBounty(
            CCharString("ParentClass.", -1) + CCharString("WatchForDecapitation", -1),
            0, &CQ_BountyHuntScript::WatchForDecapitation, ParentClass, Thing),
        CCharString("", -1));
}