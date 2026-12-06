// CThingPlayerCreature::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* thing) -- after the creature handling, a live player creature touching (type 1) a live, non-limbo thing remembers the collision (flag, normal, position); objects go to OnCollisionWithObject, experience orbs give their points to the main hero's experience component (0x68) and, for a co-op player, to this creature's co-op spirit (0xc7), then are collected
// Leaf: ?OnCollision@CThingPlayerCreature@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AD580, length 380 bytes (+4 int3), `ret 10h`; vtable slot 41 (the
//   catalog's "CThingPlayerCreature::vfunc_41").
//   Name and signature from Ego_r.pdb (`?OnCollision@CThingPlayerCreature@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z`).
// Callees: CThingCreatureBase::OnCollision @ 0x00667310, CThingPlayerCreature::OnCollisionWithObject @ 0x006ACA30,
//   CThing::GetTCDriver<CTCDExperienceOrb>(CTCDExperienceOrb**) @ 0x006AE5C0, CThing::GetPlayerManager @ 0x004C7A00,
//   CPlayerManager::GetMainPlayer @ 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0, LowerBound @ 0x0040F020,
//   CTCHeroExperience::AddExperience(long) @ 0x006D77C0, CPlayerManager @ 0x00449700 (the main player's number;
//   manifest "CWorld::DrawGetEnvironment", propagated), CTCCoopSpirit::AddExperience(long) @ 0x0066FB00,
//   CTCDExperienceOrb::OnCollected(CThing&) @ 0x0077A180.
// Layout (retail): CThing ThingType +0x10, bitset +0x20 (0x68/0x69 = bits 8/9 of +0x2c, 0xc7 = bit 7 of +0x38), map
//   +0x44, PlayerNumber +0x90, Dead bit 0 / InLimbo bit 5 of +0x91; CThingPlayerCreature CollidedWithThing +0x1cc,
//   LastThingCollisionNormal +0x1cd, LastThingCollisionPosition +0x1d9 (Ego_r.pdb +0x1f8/+0x1f9/+0x205, unaligned);
//   CTCDExperienceOrb::ExperiencePoints +0x10 (PDB).
// Shape: the co-op spirit comes from the inline "uninitialised when absent" accessor (retail reads the shared frame
//   word, which still holds the orb, when the component is missing). GetTCDriver<CTCDExperienceOrb> has its real
//   same-TU body, so the orb out word does not escape and is homed in the dead `type` argument slot (as retail);
//   the hero-experience component comes from the out-parameter GetInterface (ternary entry pick), and LowerBound
//   has a same-TU body.
// Agent BEH17 (2026-12-06), slot-41 unit (port, R522-7): the self is the PDB virtual
//   ?OnCollision@CThingPlayerCreature@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z (Ego_r 0x0054AEE0 / FableWin 0x01DF0CF0); retail
//   CThingPlayerCreature vftable 0x012457FC slot 41 = 0x006AD580 (RTTI). The local CThing / CThingCreatureBase / CThingPlayerCreature
//   models are replaced by the shared headers: engine/CThingPlayerCreature.h (new add-only FABLE_RETAIL_CTHINGPLAYERCREATURE_ONCOLLISION;
//   CollidedWithThing +0x1CC, LastThingCollisionNormal +0x1CD, LastThingCollisionPosition +0x1D9, OnCollisionWithObject 0x006ACA30),
//   engine/CThingCreatureBase.h (_ONCOLLISION: the callee binds the 0x00667310 self of this unit), engine/CThing.h (PlayerNumber +0x90,
//   Dead / InLimbo +0x91 (IsInLimbo under _STATEACCESS), CClass::Type +0x10 = THING_TYPE 5 object, GetPlayerManager 0x004C7A00, _GETTC_EXPANDED, and the member
//   template GetTCDriver<T> declared by _REGIONLOAD_TCS, its CTCDExperienceOrb specialisation defined here noinline as at HEAD: the COMDAT
//   copy of the landed 0x006AE5C0, which the call binds; with the declaration alone VC7.1 homes the orb local in another dead
//   argument slot, 0x20 not 0x14; the body tests the UsingComponents word in place, as the landed 0x006AE5C0, `test ah,2`). The
//   experience-orb pickup and the co-op spirit lookup are written in place (HEAD's two inline helper members of the local models were
//   made-up names). The component classes (CTCDExperienceOrb, CTCHeroExperience,
//   CTCCoopSpirit) and CPlayer stay local declarations as at HEAD (moving them onto their headers was not attempted).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_REGIONLOAD_TCS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_ONCOLLISION
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/ECollideType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };             // 0x00487DC0
#include "engine/CPlayerManager.h"
class CTCDExperienceOrb { public:
    unsigned char _pad00[0x10];
    long          ExperiencePoints;                     // +0x10
    void OnCollected(CThing& collector);                // 0x0077A180 ?OnCollected@CTCDExperienceOrb@@QAEXAAVCThing@@@Z
};
class CTCHeroExperience { public: void AddExperience(long points); };   // 0x006D77C0
class CTCCoopSpirit { public: void AddExperience(long points); };       // 0x0066FB00

template <> __declspec(noinline) bool CThing::GetTCDriver<CTCDExperienceOrb>(CTCDExperienceOrb** out)
{
    if (UsingComponents._M_w[TCI_EXPERIENCE_ORB >> 5] & (1UL << (TCI_EXPERIENCE_ORB & 31))) {
        *out = (CTCDExperienceOrb*)PTCDriver;
        return true;
    }
    return false;
}

void CThingPlayerCreature::OnCollision(ECollideType collide_type, const C3DVector& pos, const C3DVector& normal, CThing* thing)
{
    CThingCreatureBase::OnCollision(collide_type, pos, normal, thing);
    if (Dead || !thing || thing->IsDead() || thing->IsInLimbo() || collide_type != COLLIDE_TYPE_THING_SOLID)
        return;
    CollidedWithThing = true;
    LastThingCollisionNormal = normal;
    LastThingCollisionPosition = pos;
    if (thing->GetType() == 5) {
        OnCollisionWithObject(thing);
        return;
    }
    CTCDExperienceOrb* experience_orb;
    if (!thing->HasTC(TCI_EXPERIENCE_ORB) || !thing->GetTCDriver(&experience_orb))
        return;
    CThing* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCDExperienceOrb* orb = experience_orb;
    CTCHeroExperience* hero_experience;
    if (hero && hero->GetTC(TCI_HERO_EXPERIENCE, &hero_experience))
        hero_experience->AddExperience(orb->ExperiencePoints);
    if (PlayerNumber != GetPlayerManager().GetMainPlayerNumber()) {
        CTCCoopSpirit* coop_spirit;
        GetTC(TCI_COOP_SPIRIT, &coop_spirit);
        coop_spirit->AddExperience(orb->ExperiencePoints);
    }
    orb->OnCollected(*this);
}
