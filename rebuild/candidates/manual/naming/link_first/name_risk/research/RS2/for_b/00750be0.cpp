// CTCExplodingObject::CTCExplodingObject(CThing& parent) -- constructor: CTCBase, default blast (10 damage, radius 10, 10 fire damage), no countdown, proximity trigger radius 5; then read the exploding-object def and, through its explosion thing def, the explosion's damage, radius and fire damage
// Leaf: ??0CTCExplodingObject@@QAE@AAVCThing@@@Z
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00750BE0, length 232 bytes (+ int3 padding). `ret 4`; vtable 0x01269674.
//         Ego_r.pdb: `??0CTCExplodingObject@@QAE@AAVCThing@@@Z`.
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800; CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10
//          (CIntelligentPointer<CThing> vtable 0x01238C6C); CDefClassBase::GetSubDef<CExplodingObjectDef> @ 0x007510D0 and
//          GetSubDef<CExplosionDef> @ 0x00751190 (both `bool (CDefPointer<const T>*) const`); CTCBase::GetWorld @ 0x00686A70;
//          CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*) const @ 0x0042AF3C (T inferred as CThingBaseDef: the
//          shared instantiation called from 119 sites including CThing's own code); the defs' virtual slot 1 (destroy).
// Shape: the float defaults share one register (10.0f) and the other words are immediates, all after the vtable store;
//        PDef is read once (edi) for its three fields. GetDef and the explosion GetSubDef have same-TU out-slot-only
//        stand-in bodies (neither out pointer escapes); the explosion def (declared first, starting null in ebp, which
//        also zeroes both out pointers) is homed in the dead `parent` slot, the thing def in the push-ecx word; each is
//        read once after its call (a GetSubDef result tested directly, with the def read in both arms) and released by
//        hand at the end (`dec [reg+4] ; jne`).
// Layout: Ego_r.pdb CTCExplodingObject matches retail (MaxDamage +0x0C .. PDef +0x24, PProximityParticle +0x28);
//         CExplodingObjectDef/CExplosionDef offsets are the PDB's; retail CWorld definition manager +0x10.
// Name fix (PLAN3 S2_SPLIT26): the callee 0x007510D0 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCExplodingObjectDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCExplodingObjectDef@@@@@Z
//   (was ??$GetSubDef@VCExplodingObjectDef@@@CThingDefClass@@QBE_NPAV?$CDefPointer@$$CBVCExplodingObjectDef@@@@@Z). Letters only, in place
//   on the row's models: the bodiless member template moves from the stand-in class CThingDefClass (dropped) onto the row's CDefClassBase,
//   which the +0x70 base def now points to. The GetSubDef<CExplosionDef> (0x00751190) and GetDef stand-in bodies are unchanged (a later
//   kit's def-side move). Leaf line completed.
#define FABLE_RETAIL_CTCBASE
class CThing;
class CBaseObject;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;

template<class T> class CDefPointer;
class CDefClassBase {
public:
    virtual void v00();
    virtual void Destroy() const;                   // slot 1
    mutable long RefCount;                          // +0x04
    template<class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x007510D0 for T = CExplodingObjectDef (Ego_r / FableWin ??$GetSubDef@V..@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CB..)
};

template<class T> class CDefPointer {
public:
    T* Object;
    CDefPointer() : Object(0) {}
    T* operator->() const { return Object; }
};

class CExplosionDef : public CDefClassBase {
public:
    unsigned char _pad08[0x28 - 0x08];
    float Damage;                                   // +0x28
    float ExplosionRadius;                          // +0x2C
    long FireDamage;                                // +0x30
};
class CThingBaseDef : public CDefClassBase {
public:
    template<class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x00751190 for T = CExplosionDef
};
void* Find_CThingBaseDef_GetSubDef(const void* owner);   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it writes the out slot only, so VC7.1 knows the def
// pointer's address does not escape the call (the landed 0x00848730 idiom).
#pragma auto_inline(off)
template <class T> __declspec(noinline) bool CThingBaseDef::GetSubDef(CDefPointer<const T>* out) const
{
    void* def = Find_CThingBaseDef_GetSubDef(this);
    if (!def)
        return false;
    out->Object = (T*)def;
    return true;
}
#pragma auto_inline(on)
class CExplodingObjectDef : public CDefClassBase {
public:
    unsigned char _pad08[0x25 - 0x08];
    bool TriggeredOnCreatureProximity;              // +0x25
    unsigned char _pad26[2];
    float TriggerRadius;                            // +0x28
    long ExplosionDef;                              // +0x2C
};

class CDefinitionManager {
public:
    template<class T> bool GetDef(long index, CDefPointer<const T>* out) const;   // 0x0042AF3C
};
void* Find_CDefinitionManager_GetDef(const void* owner, long index);   // stand-in callee of the stand-in body below
// Stand-in body (out of line in retail): it writes the out slot only.
#pragma auto_inline(off)
template <class T> __declspec(noinline) bool CDefinitionManager::GetDef(long index, CDefPointer<const T>* out) const
{
    void* def = Find_CDefinitionManager_GetDef(this, index);
    if (!def)
        return false;
    out->Object = (const T*)def;
    return true;
}
#pragma auto_inline(on)

class CWorld { public:
    unsigned char _pad00[0x10];
    CDefinitionManager* DefinitionManager;          // +0x10
};

class CThing {
public:
    unsigned char _pad00[0x70];
    CDefClassBase* PBaseDef;                        // +0x70 CDefPointer<const CThingBaseDef>::Object (the base def as a CDefClassBase)
};


class CTCExplodingObject : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCExplodingObject();
    virtual void OnCreate();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
    virtual void OnDie();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
         // vtable 0x01269674
public:
    float MaxDamage;                                // +0x0C
    float Radius;                                   // +0x10
    long FireDamage;                                // +0x14
    long CountdownTimer;                            // +0x18
    bool TriggeredOnCreatureProximity;              // +0x1C
    float TriggerRadius;                            // +0x20
    CDefPointer<const CExplodingObjectDef> PDef;    // +0x24
    CIntelligentPointer<CThing> PProximityParticle; // +0x28
    CTCExplodingObject(CThing& parent);
};

CTCExplodingObject::CTCExplodingObject(CThing& parent)
    : CTCBase(parent), MaxDamage(10.0f), Radius(10.0f), FireDamage(10), CountdownTimer(-1),
      TriggeredOnCreatureProximity(false), TriggerRadius(5.0f)
{
    ParentThing->PBaseDef->GetSubDef(&PDef);
    const CExplodingObjectDef* def = PDef.Object;
    TriggeredOnCreatureProximity = def->TriggeredOnCreatureProximity;
    TriggerRadius = def->TriggerRadius;
    const CExplosionDef* explosionDef = 0;
    CDefPointer<const CExplosionDef> explosionOut;
    CDefPointer<const CThingBaseDef> thingOut;
    CDefinitionManager* manager = GetWorld().DefinitionManager;
    bool found = manager->GetDef(def->ExplosionDef, &thingOut);
    const CThingBaseDef* thingDef = thingOut.Object;
    if (found) {
        if (thingDef->GetSubDef(&explosionOut)) {
            explosionDef = explosionOut.Object;
            MaxDamage = explosionDef->Damage;
            Radius = explosionDef->ExplosionRadius;
            FireDamage = explosionDef->FireDamage;
        } else
            explosionDef = explosionOut.Object;
    }
    if (thingDef && --thingDef->RefCount == 0)
        thingDef->Destroy();
    if (explosionDef && --explosionDef->RefCount == 0)
        explosionDef->Destroy();
}