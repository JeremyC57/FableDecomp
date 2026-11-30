// CBriarRose::UpdateTarget() -- minion-camp Briar Rose: keep the current target while it is still a live, non-turncoated
// thing; otherwise gather every "MC_MinionGuard" thing, pick the nearest live one to the hero (and the nearest live one that is
// not turncoated), prefer the non-turncoated pick, store it as Target and hand it to GiveThingBestEnemyTarget; returns
// true when a target is (still) set, false when none is found or the thread is terminating
// Leaf: ?UpdateTarget@CBriarRose@CQ_MinionCampScript@NScript@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DA2A20, 638 bytes (640 with padding).
// Callees: CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0, vector<CScriptThing> dtor 0x008AC970 (out-of-line COMDAT),
//   CScriptThing::operator= 0x008AB980, CScriptThing slots 75 IsAlive (0x004AB130) / 77 IsNull (0x004AB150),
//   CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30, the __fastcall thing-to-thing distance helper 0x00CBE583,
//   CGameScriptInterface slots 70 GetHero, 75 GetAllThingsWithScriptName, 451 GiveThingBestEnemyTarget,
//   748 IsThingTurncoated (ghidra_out/cgsi_slots_aligned.tsv); -1.0f pool constant 0x0122DEE0.
// Layout: Ego_r.pdb CBriarRose (80 bytes, the CQ_MinionCampScript one): CEntityScriptBase {vptr, Game +4, Me +8},
//   ParentClass +0x14, PMasterData +0x18, seh_me +0x1c, MyDestination +0x2c, Target +0x38, NumHitsBetweenForcePushes +0x44,
//   SpeechTimer +0x48, IsPlayingChantAnim +0x4c.
// NF556 (2026-11-30): moved onto the shared engine/CQ_MinionCampScript.h (FABLE_RETAIL_NSCRIPT), the prelude of the landed siblings
//   0x00DA0EF0 Main / 0x00DA26B0 DoOnHitSpeech: the nested class is NScript::CQ_MinionCampScript::CBriarRose, so the self is the private
//   Ego_r.pdb / FableWin.pdb ?UpdateTarget@CBriarRose@CQ_MinionCampScript@NScript@@AAE_NXZ (was the global-class stand-in
//   ?UpdateTarget@CBriarRose@@QAE_NXZ). The row-local CBriarRose / CEntityScriptBase / CCharString views are gone; the STLport vector
//   view stays (as Main's: no std::vector model in rebuild/include for this TU).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CQ_MinionCampScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
namespace std {
template<class T, class A> class vector {
public:                     // STLport vector (retail 12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    ~vector();                                         // 0x008AC970 (out-of-line COMDAT)
    unsigned int size() const { return _M_finish - _M_start; }
    T& operator[](unsigned int i) { return *(_M_start + i); }
};
}
float __fastcall GetSquaredDistanceBetweenThings(const CScriptThing& a, const CScriptThing& b);   // 0x00CBE583

bool NScript::CQ_MinionCampScript::CBriarRose::UpdateTarget()
{
    std::vector<CScriptThing,std::allocator<CScriptThing> > things;
    Game->GetAllThingsWithScriptName("MC_MinionGuard", things);
    unsigned int count = things.size();
    if (count == 0) {
        if (IsActiveThreadTerminating())
            return false;
        return false;
    }
    if (!Target.IsNull() && Target.IsAlive() && !Game->IsThingTurncoated(Target))
        return true;
    if (IsActiveThreadTerminating())
        return false;
    CScriptThing* nearest = 0;
    CScriptThing* nearestLoyal = 0;
    float nearestDistance = -1.0f;
    float nearestLoyalDistance = -1.0f;
    for (unsigned int i = 0; i < count; ++i) {
        if (IsActiveThreadTerminating())
            return false;
        if (things[i].IsAlive()) {
            if (IsActiveThreadTerminating())
                return false;
            float distance = GetSquaredDistanceBetweenThings(Game->GetHero(), things[i]);
            if (distance < nearestDistance || nearestDistance == -1.0f) {
                if (IsActiveThreadTerminating())
                    return false;
                nearestDistance = distance;
                nearest = &things[i];
            }
            if (!Game->IsThingTurncoated(things[i])) {
                if (distance < nearestLoyalDistance || nearestLoyalDistance == -1.0f) {
                    if (IsActiveThreadTerminating())
                        return false;
                    nearestLoyalDistance = distance;
                    nearestLoyal = &things[i];
                }
            }
        }
    }
    if (IsActiveThreadTerminating())
        return false;
    if (nearestLoyal) {
        if (IsActiveThreadTerminating())
            return false;
        Target = *nearestLoyal;
        Game->GiveThingBestEnemyTarget(Me, Target);
        return true;
    }
    if (nearest) {
        if (IsActiveThreadTerminating())
            return false;
        Target = *nearest;
        Game->GiveThingBestEnemyTarget(Me, Target);
        return true;
    }
    if (IsActiveThreadTerminating())
        return false;
    return false;
}