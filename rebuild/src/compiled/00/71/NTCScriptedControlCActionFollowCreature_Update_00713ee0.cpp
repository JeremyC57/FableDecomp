// NTCScriptedControl::CActionFollowCreature::Update() -- keep the follow target valid, ignore it for navigation, mirror its sneaking, then pick a speed from the gap to the target (stop, slow, match or run) and steer along the nav route, looking where it goes
// Leaf: ?Update@CActionFollowCreature@NTCScriptedControl@@UAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00713EE0, length 1153 bytes.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (interface 7 CTCCreatureNavigation) and its const twin @ 0x004365B0
// (interface 0x36 CTCStealth, through the const lookup), CTCCreatureNavigation::SetPThingToNotAvoid @ 0x006CBE30 /
// GetNextNavPosOnRoute @ 0x006CBAC0 / SetNavigationTarget @ 0x006CB960, SetAsSneaking @ 0x00713D50, the 2D distance @ 0x009E1AD0
// (__fastcall), the thing's current speed @ 0x00661CD0, sneak speed @ 0x00664CB0 / virtual max speed (slot 81, +0x144),
// CThing::GetPos @ 0x004C73D0, IsPerformingAnyAction @ 0x006622A0, CTCLook::LookAtPos @ 0x00753E90 / IsPosInViewRange
// @ 0x007534B0; the script thing's slots 11/71/76/77 (+0x2c/+0x11c/+0x130/+0x134) and the physics slots 33/70 (+0x84/+0x118).
// Data: 0.7f @ 0x01255318, 8.0f @ 0x0125916C, 0.5f @ 0x0122F59C, 0.8f @ 0x012654EC, 1.5f @ 0x0125AADC, epsilon 0.0001f @ 0x0129BA3C.
// Layout: per the landed CActionFollowCreature::OnActivate 0x00715710 (+0x09 is the finished flag, +0x1C Sneaking, +0x20
// FollowRange, +0x25 AvoidDynamicObstacles, +0x27 Running); CNavigationInput / CCreatureNavOutput per the landed 0x0097EC00.
// Shape: the max-speed arms go through an inline GetCreature() accessor (one hoisted load, per-arm pushes); the 2D positions
// sit in their own block; the look-ahead point is `delta + pos` through a helper taking (pos, velocity) so the velocity
// virtual is called first; the clamp keeps `const float&` from Min; the epsilon is an extern float squared at run time; the
// squared length is written Y*Y + Z*Z + X*X (emitted X, Z, Y); the facing point is a named local over a named physics pointer.
// PDB spelling (sweep 3): the class lives in namespace NTCScriptedControl with Ego_r member names (CActionBase PTCScript +0x04,
//   Activated +0x08, Terminated +0x09), Update is its virtual (?Update@CActionFollowCreature@NTCScriptedControl@@UAEXXZ) and
//   0x00713D50 is the private SetAsSneaking (?SetAsSneaking@CActionFollowCreature@NTCScriptedControl@@AAEX_N@Z, was an
//   invented global SetSneaking). Same bytes.
#include "fable_compiler.h"
template<class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
template<class T> inline const T& Min(const T& a, const T& b) { return b < a ? b : a; }
class CTCBase;
#include "engine/C3DVector.h"
class C2DVector { public: float X, Y; };
FABLE_FORCEINLINE C3DVector Offset(const C3DVector& pos, const C3DVector& delta) { return C3DVector(delta.X + pos.X, delta.Y + pos.Y, delta.Z + pos.Z); }
float __fastcall GFGet2DBoxDistance(const C2DVector& a, const C2DVector& b);   // 0x009E1AD0
class CTCPhysicsBase { public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032();
    virtual void SetFacingPos(const C3DVector& pos);   // slot 33 (+0x84)
    virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual C3DVector GetVelocity() const;      // slot 70 (+0x118)
    unsigned char _pad04[0xc - 0x4];
    C3DVector Position;                         // +0x0C
    unsigned char _pad18[0x34 - 0x18];
    float Radius;                               // +0x34
};
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    virtual void t000(); virtual void t001(); virtual void t002(); virtual void t003(); virtual void t004(); virtual void t005(); virtual void t006(); virtual void t007();
    virtual void t008(); virtual void t009(); virtual void t010(); virtual void t011(); virtual void t012(); virtual void t013(); virtual void t014(); virtual void t015();
    virtual void t016(); virtual void t017(); virtual void t018(); virtual void t019(); virtual void t020(); virtual void t021(); virtual void t022(); virtual void t023();
    virtual void t024(); virtual void t025(); virtual void t026(); virtual void t027(); virtual void t028(); virtual void t029(); virtual void t030(); virtual void t031();
    virtual void t032(); virtual void t033(); virtual void t034(); virtual void t035(); virtual void t036(); virtual void t037(); virtual void t038(); virtual void t039();
    virtual void t040(); virtual void t041(); virtual void t042(); virtual void t043(); virtual void t044(); virtual void t045(); virtual void t046(); virtual void t047();
    virtual void t048(); virtual void t049(); virtual void t050(); virtual void t051(); virtual void t052(); virtual void t053(); virtual void t054(); virtual void t055();
    virtual void t056(); virtual void t057(); virtual void t058(); virtual void t059(); virtual void t060(); virtual void t061(); virtual void t062(); virtual void t063();
    virtual void t064(); virtual void t065(); virtual void t066(); virtual void t067(); virtual void t068(); virtual void t069(); virtual void t070(); virtual void t071();
    virtual void t072(); virtual void t073(); virtual void t074(); virtual void t075(); virtual void t076(); virtual void t077(); virtual void t078(); virtual void t079();
    virtual void t080();
    virtual float GetMaxSpeedTowards(const C3DVector& pos);   // slot 81 (+0x144)
    unsigned char _pad04[0x20 - 0x04];
    unsigned long UsingComponents[9];           // +0x20
    CInterfaceMap Components;                   // +0x44
    unsigned char _pad54[0xc];
    CTCPhysicsBase* PPhysics;                   // +0x60
    const C3DVector& GetPos() const;       // 0x004C73D0
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (UsingComponents[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &Components;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterfaceC(T** ppOut, long interfaceType) const
    {
        if (UsingComponents[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &Components;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};
// Name fix (naming agent NF21, 2026-11-11): 0x006622A0 is ?IsPerformingAnyAction@CThingCreatureBase@@QBE_NXZ (Ego_r.pdb /
//   FableWin.pdb), reached through the scripted creature (CThingCreatureBase derives from CThing).
// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00661CD0 ?GetCurrentSpeed@CThingCreatureBase@@QBEMXZ (was ?GetCurrentSpeed@CThing@@QBEMXZ)
class CThingCreatureBase : public CThing { public:
    bool IsPerformingAnyAction() const;         // 0x006622A0
    float GetMaxSneakingSpeed(const C3DVector& pos) const;   // 0x00664CB0 ?GetMaxSneakingSpeed@CThingCreatureBase@@QBEMABVC3DVector@@@Z (Ego_r + FableWin; NF384, was CThing::GetSneakSpeedTowards)
 public: float GetCurrentSpeed() const; };
class CTCStealth { public: char _pad[0xf]; bool Sneaking; };   // interface 0x36
class CNavigationInput { public:
    C3DVector Destination;                      // +0x00
    float Proximity;                            // +0x0c
    long  MovementType;                         // +0x10
    float Speed;                                // +0x14
};
class CTCCreatureNavigation { public: class CCreatureNavOutput { public:   // interface 7; PDB CTCCreatureNavigation::CCreatureNavOutput (class key V, nested; NF310 rider, as 0x00714900)
    long Status;                                // 0 arrived, 1 failed, 2 moving
    C3DVector Offset;
};
public:
    unsigned char _pad[0x56];
    bool Active;                                // +0x56
    void SetPThingToNotAvoid(const CThing* thing); // 0x006CBE30
    CCreatureNavOutput GetNextNavPosOnRoute(const CNavigationInput& input, bool b1, bool b2, bool b3, bool b4, bool b5);   // 0x006CBAC0
    void SetNavigationTarget(const CNavigationInput& input);  // 0x006CB960 (PDB ?SetNavigationTarget@CTCCreatureNavigation@@QAEXABVCNavigationInput@@@Z)
};
class CTCLook { public:                                // interface 0x43
    void LookAtPos(const C3DVector& position, long priority);   // 0x00753E90
    bool IsPosInViewRange(const C3DVector& pos, float angle, bool a, bool b) const;// 0x007534B0  // NF35: Ego_r + FableWin ?IsPosInViewRange@CTCLook@@QBE_NABVC3DVector@@M_N1@Z (const)
};
extern const float DELTA_NOTIONAL_ZERO; // 0x0129BA3C (0.0001f)
class CScriptThing { public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010();
    virtual CThing* GetThing() const;   // slot 11 (+0x2c)
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039(); virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070();
    virtual void Refresh();             // slot 71 (+0x11c)
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual bool IsDead() const;        // slot 76 (+0x130)
    virtual bool IsValid() const;       // slot 77 (+0x134)
    long _a, _b;
};
class CTCScriptedControl { public: void* __vftable; CThing* ParentThing; };   // CTCBase: ParentThing +0x04
namespace NTCScriptedControl {
class CActionFollowCreature {
public:
    virtual void Update();                           // vptr +0x00 (UAE: the action's virtual Update)
    CTCScriptedControl* PTCScript;                   // +0x04 (Ego_r CActionBase)
    bool Activated;                                  // +0x08
    bool Terminated;                                 // +0x09
    CScriptThing PTargetThing;                       // +0x0C
    void* PTCOldPhysics;                             // +0x18
    bool Sneaking;                                   // +0x1C
    float FollowRange;                               // +0x20
    bool AddedStealthTC;                             // +0x24
    bool AvoidDynamicObstacles;                      // +0x25
    bool PreviousPushableByHero;                     // +0x26
    bool Running;                                    // +0x27
    CThing* GetCreature() const { return PTCScript->ParentThing; }
private:
    void SetAsSneaking(bool sneaking);               // 0x00713D50 (Ego_r ?SetAsSneaking@CActionFollowCreature@NTCScriptedControl@@AAEX_N@Z)
};
} // namespace NTCScriptedControl

void NTCScriptedControl::CActionFollowCreature::Update()
{
    if (!PTargetThing.IsValid())
        PTargetThing.Refresh();
    CThing* target = PTargetThing.GetThing();
    CTCCreatureNavigation* navigation;
    if (PTCScript->ParentThing->GetInterface(&navigation, 7))
        navigation->SetPThingToNotAvoid(target);
    if (PTargetThing.IsDead()) {
        Terminated = true;
        return;
    }
    CTCStealth* stealth;
    SetAsSneaking(PTargetThing.GetThing()->GetInterfaceC(&stealth, 0x36) && stealth->Sneaking);
    CTCCreatureNavigation* nav;
    PTCScript->ParentThing->GetInterface(&nav, 7);
    PTargetThing.GetThing();
    float followRange = FollowRange;
    CTCPhysicsBase* myPhysics = PTCScript->ParentThing->PPhysics;
    float radii = PTargetThing.GetThing()->PPhysics->Radius + myPhysics->Radius + 0.7f;
    float distance;
    {
        C2DVector targetPos;
        const C3DVector& tp = PTargetThing.GetThing()->PPhysics->Position;
        targetPos.X = tp.X;
        targetPos.Y = tp.Y;
        C2DVector myPos;
        const C3DVector& mp = PTCScript->ParentThing->PPhysics->Position;
        myPos.X = mp.X;
        myPos.Y = mp.Y;
        distance = GFGet2DBoxDistance(myPos, targetPos);
    }
    float targetSpeed = reinterpret_cast<const CThingCreatureBase*>(PTargetThing.GetThing())->GetCurrentSpeed();
    if (targetSpeed == 0.0f) {
        CThing* t = PTargetThing.GetThing();
        targetSpeed = t->GetMaxSpeedTowards(PTCScript->ParentThing->GetPos());
    }
    CThing* me = PTCScript->ParentThing;
    C3DVector ahead = Offset(me->GetPos(), me->PPhysics->GetVelocity());
    float maxSpeed;
    if (Sneaking)
        maxSpeed = static_cast<CThingCreatureBase*>(GetCreature())->GetMaxSneakingSpeed(ahead);
    else
        maxSpeed = GetCreature()->GetMaxSpeedTowards(ahead);
    float gap = distance - radii;
    float half = (followRange + 8.0f) * 0.5f;
    float speed;
    if (gap > 8.0f || (Running && gap > half)) {
        float run = targetSpeed * 1.5f;
        speed = Max(run, maxSpeed);
        Running = true;
    } else {
        Running = false;
        if (gap <= followRange)
            speed = 0.0f;
        else if (gap < half)
            speed = targetSpeed * 0.8f;
        else
            speed = targetSpeed;
    }
    const float& finalSpeed = Min(speed, maxSpeed);
    CNavigationInput input;
    input.Destination = PTargetThing.GetThing()->GetPos();
    input.Proximity = radii;
    input.MovementType = 0;
    input.Speed = finalSpeed;
    CTCCreatureNavigation::CCreatureNavOutput output = nav->GetNextNavPosOnRoute(input, false, AvoidDynamicObstacles, true, false, false);
    nav->SetNavigationTarget(input);
    nav->Active = true;
    if (!static_cast<CThingCreatureBase*>(PTCScript->ParentThing)->IsPerformingAnyAction() && output.Status == 2
        && output.Offset.Y * output.Offset.Y + output.Offset.Z * output.Offset.Z + output.Offset.X * output.Offset.X > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO) {
        C3DVector lookPos = output.Offset + PTCScript->ParentThing->PPhysics->Position;
        CTCLook* look;
        if (PTCScript->ParentThing->GetInterface(&look, 0x43)) {
            look->LookAtPos(lookPos, 0x21);
            if (look->IsPosInViewRange(lookPos, 0.41666666f, false, false))
            {
                CTCPhysicsBase* phys = PTCScript->ParentThing->PPhysics;
                C3DVector facing = output.Offset + phys->Position;
                phys->SetFacingPos(facing);
            }
        }
    }
}