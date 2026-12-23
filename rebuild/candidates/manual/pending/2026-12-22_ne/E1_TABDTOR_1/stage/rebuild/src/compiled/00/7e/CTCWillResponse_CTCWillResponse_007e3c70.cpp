// Grade: RELOCATION_MATCH (Fable landing 2026-10-19 after the Codex review hold: test exercises a hand-written stand-in, not the candidate)
// CTCWillResponse::CTCWillResponse(CThing&) -- construct the TC, fetch the thing's CWillResponseDef sub-definition and
//   copy its response flags into the TC's bitfield (and the slow-time flag into the thing); without a def all
//   responses except IsNotBloodyWillable default to true
// Leaf: ??0CTCWillResponse@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCWillResponse@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E3C70, 0xe0 bytes. Callees: CTCBase::CTCBase(CThing&) 0x00686800 (manifest label
//   is a propagated CEngineSubPrimitive2DClockSprite twin), CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) 0x007E47D0
//   (folded instance; manifest names the CAICreatureWillPowerIndicatorDef instance). Vtable 0x01270534 = CTCWillResponse.
// Layout: PDB (Ego_r) names: CTCWillResponse PDef +0x0c, flag bits +0x10 (PDB field-list order); CWillResponseDef bools
//   +0x25..+0x2c (offsets equal the PDB); CThing PBaseDef at retail +0x70 and IsAffectedByBulletTimeOverride bit 5 of
//   retail +0x93 (PDB +0x80 / +0xa3: the TLC CThing is 0x10 bytes shorter before them). Local model: engine/CTCBase.h is
//   a flat generated layout without the constructor, and no CThing/CWillResponseDef header exists.
template<class T> class CDefPointer;
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CCharString; enum ETCInterfaceType;
class CDefClassBase { public:
    template<class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x007E47D0
};
template<class T> class CDefPointer { public: T* Object; CDefPointer() : Object(0) {} };
class CThingBaseDef : public CDefClassBase { public:};
class CThing { public:
    unsigned char _pad00[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;          // +0x70
    unsigned char _pad74[0x1f];
    unsigned char NotPausedDuringCutscenes : 1;         // +0x93 bit 0
    unsigned char DeathPersistent : 1;
    unsigned char KillOnLevelUnload : 1;
    unsigned char ActivatedScript : 1;
    unsigned char LevelIsUnloading : 1;
    unsigned char IsAffectedByBulletTimeOverride : 1;   // +0x93 bit 5
    unsigned char AddingTCsPermitted : 1;
};
class CWillResponseDef { public:
    unsigned char _base[0x25];
    bool IsForcePushable;                               // +0x25
    bool IsLifeDrainable;                               // +0x26
    bool IsLightningable;                               // +0x27
    bool IsNotBloodyWillable;                           // +0x28
    bool IsAffectedBySlowTime;                          // +0x29
    bool IsAbleToBeLifted;                              // +0x2a
    bool IsEpicPowerExplodable;                         // +0x2b
    bool IsEpicSpellable;                               // +0x2c
};
class CTCWillResponse : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
 public:
    CDefPointer<const CWillResponseDef> PDef;           // +0x0c
    bool IsForcePushable : 1;                           // +0x10 bit 0
    bool IsLifeDrainable : 1;
    bool IsLightningable : 1;
    bool IsNotBloodyWillable : 1;
    bool IsAbleToBeLifted : 1;
    bool IsEpicPowerExplodable : 1;
    bool IsEpicSpellable : 1;                           // +0x10 bit 6
    CTCWillResponse(CThing& thing);
    public: virtual ~CTCWillResponse();   // its own function in retail
};
CTCWillResponse::CTCWillResponse(CThing& thing) : CTCBase(thing), PDef() {
    if (ParentThing->PBaseDef.Object->GetSubDef(&PDef)) {
        const CWillResponseDef* d = PDef.Object;
        IsForcePushable = d->IsForcePushable;
        IsLifeDrainable = d->IsLifeDrainable;
        IsLightningable = d->IsLightningable;
        IsNotBloodyWillable = d->IsNotBloodyWillable;
        IsAbleToBeLifted = d->IsAbleToBeLifted;
        IsEpicPowerExplodable = d->IsEpicPowerExplodable;
        IsEpicSpellable = d->IsEpicSpellable;
        ParentThing->IsAffectedByBulletTimeOverride = d->IsAffectedBySlowTime;
    } else {
        IsForcePushable = true;
        IsLifeDrainable = true;
        IsLightningable = true;
        IsNotBloodyWillable = false;
        IsAbleToBeLifted = true;
        IsEpicPowerExplodable = true;
        IsEpicSpellable = true;
    }
}