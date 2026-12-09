// CTCContainerRewardHero::CreateNewObject(long def, const C3DVector& position, const C3DVector& acceleration, const CCharString& scriptName) -- spawn a reward object popping out of the container: push it, give it a random spin, make it not solid to the container, copy the container's lighting, and optionally give it a 90-second life timer
// Leaf: ?CreateNewObject@CTCContainerRewardHero@@AAEPAVCThingObject@@JABVC3DVector@@0ABVCCharString@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail 0x0074E560, 336 bytes, `ret 10h`.
// Callees: CThingObject::Create(long, const C3DVector&, long, const CRightHandedSet*, ulong, const CCharString&) 0x00703210
// (static `__fastcall`, Ego_r.pdb), CTCPhysicsBase::ApplyAcceleration(const C3DVector&) 0x006B0210, CTCBase::PeekWorld() const 0x00686A80 and the world's
// random-seed accessor 0x0049D810, GFFloatRandom(float, ulong*) 0x004978A0 (`__fastcall`), the physics' slot 66 (+0x108,
// float spin), CCharString(const char*, long) 0x0099EBF0 ("CTCSolidToThing" 0x0123B47C, "CTCLifeTimer" 0x0123E424) / ~
// 0x0099EAE0, CThing::AddTC(const CCharString&, bool, const CTCParamsBase*) 0x004C9D60, CTCSolidToThing::AddThingNotSolidTo
// 0x00770FA0, CTCGraphicAppearance::SetLightingChannel 0x004BFB40 / SetAsChanged 0x004BF9E0, CVectorMap::LowerBound
// 0x0040F020 (interface 0x103), the life timer's setter 0x007E5950 (90.0f).
// Layout: Ego_r.pdb CTCContainerRewardHero - 4: CreateObjectsThatTimeOut +0x19, ParentThing +4; CThing physics +0x60,
// graphic appearance +0x64 (lighting channel +0x40), dead flag +0x91; the life timer's flags +0x10/+0x11.
// Shape: the random spin is a named float local passed on as a dword; the AddTC names are temporaries; the life timer is
// `if (HasTC) t = GetTC; else t = AddTC(...)` with the string slot address formed before the branch.
// Shape (LowerBound): the CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound instantiation is defined in this TU (noinline),
//   as retail compiled it in the caller's TU; with its body visible VC7.1 packs the lookup keys and temporaries as retail.
class CTCBase;
class CTCParamsBase;
class CRightHandedSet;
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"

#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CEnginePrimitiveThemeChannelDesc;
namespace NGraphicAppearance {
struct CTCGraphicAppearance {
    unsigned char _pad00[0x40];
    unsigned char LightingChannel[4];                   // +0x40
    void SetLightingChannel(const CEnginePrimitiveThemeChannelDesc& channel, bool a, bool b);   // 0x004BFB40 (Ego_r.pdb / FableWin.pdb: by const reference)
    void SetAsChanged(unsigned long what);              // 0x004BF9E0
};
}
using NGraphicAppearance::CTCGraphicAppearance;
class CTCPhysicsBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void SetSpin(float spin);                   // slot 66 (+0x108)
    void ApplyAcceleration(const C3DVector& acceleration);   // 0x006B0210
};

class CThingObject : public CThing { public:
    static CThingObject* __fastcall Create(long def, const C3DVector& position, long kind, const CRightHandedSet* orientation,
                                           unsigned long flags, const CCharString& scriptName);   // 0x00703210 (Ego_r.pdb)
};
float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0
class CWorld { public:
    unsigned long* GetWorldSeed() const;              // 0x0049D810
};
class CTCBase { protected:
    const CWorld& PeekWorld() const;   // 0x00686A80 (Ego_r.pdb CTCBase, protected)
};
class CTCSolidToThing { public:
    void AddThingNotSolidTo(const CThing* thing);             // 0x00770FA0
};
class CTCLifeTimer { public:
    unsigned char _pad00[0x10];
    bool          FadeOutBeforeKill;                    // +0x10 (Ego_r.pdb member names; DEF78: were Active / Expired)
    bool          PerformOnDie;                         // +0x11
    void SetLifeTimeInSeconds(float seconds);           // 0x007E5950 Ego_r + FableWin ?SetLifeTimeInSeconds@CTCLifeTimer@@QAEXM@Z (DEF78: was SetLifeTime)
};
class CTCContainerRewardHero : public CTCBase {
public:
    void*         __vftable;                            // +0x00
    CThing*       ParentThing;                          // +0x04
    unsigned char _pad08[0x18 - 0x08];
    bool          Enabled;                              // +0x18
    bool          CreateObjectsThatTimeOut;             // +0x19
private:
    // NF59 (q10509): Ego_r.pdb ?CreateNewObject@CTCContainerRewardHero@@AAEPAVCThingObject@@JABVC3DVector@@0ABVCCharString@@@Z (private,
    //   returns the created CThingObject*; engine/CTCContainerRewardHero.h GETREWARDITEMS declares it so and the landed caller
    //   0x0074E6E0 binds it); was public, returning CThing*.
    CThingObject* CreateNewObject(long def, const C3DVector& position, const C3DVector& acceleration, const CCharString& scriptName);
};

CThingObject* CTCContainerRewardHero::CreateNewObject(long def, const C3DVector& position, const C3DVector& acceleration,
                                                      const CCharString& scriptName)
{
    CThingObject* thing = CThingObject::Create(def, position, 5, 0, 0, scriptName);
    if (thing && !thing->IsDead()) {
        thing->GetPhysicsTC()->ApplyAcceleration(acceleration);
        float spin = GFFloatRandom(1.0f, PeekWorld().GetWorldSeed());
        thing->GetPhysicsTC()->SetSpin(spin);
        CTCSolidToThing* solid = (CTCSolidToThing*)thing->AddTC("CTCSolidToThing", false, 0);
        solid->AddThingNotSolidTo(ParentThing);
        CTCGraphicAppearance* containerGraphic = ParentThing->GetTCGraphicAppearance();
        if (containerGraphic && thing->GetTCGraphicAppearance()) {
            thing->GetTCGraphicAppearance()->SetLightingChannel(*(const CEnginePrimitiveThemeChannelDesc*)containerGraphic->LightingChannel, true, true);
            thing->GetTCGraphicAppearance()->SetAsChanged(4);
        }
        if (CreateObjectsThatTimeOut) {
            CTCLifeTimer* timer;
            if (thing->HasTC(TCI_LIFE_TIMER))
                timer = ((CTCLifeTimer*)&thing->GetTC(TCI_LIFE_TIMER));
            else
                timer = (CTCLifeTimer*)thing->AddTC("CTCLifeTimer", false, 0);
            timer->SetLifeTimeInSeconds(90.0f);
            timer->FadeOutBeforeKill = true;
            timer->PerformOnDie = false;
        }
    }
    return thing;
}