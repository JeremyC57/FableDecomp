// NScript::CV_ParanoidWhispersScript::WatchForAngryTraders() -- once the memorial garden region is loaded, watch the two whisperers: a hero
// hit on either turns them angry for 20 s (renewed while the hits go on); when the anger ends with one of them dead the watch stops, otherwise
// they reposition, and back at their start positions they pause and whistle.
// Leaf: ?WatchForAngryTraders@CV_ParanoidWhispersScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EBF390, 1902 bytes, plain `ret`.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CScriptBase::IsActiveThreadTerminating 0x00CB7940,
//   CScriptThing::IsAlive 0x004AB130 (direct, the locals' static type), IsDistanceFromThingToPositionOver 0x00CBE45C /
//   IsDistanceFromThingToPositionUnder 0x00CBE4B7, ~CTimer 0x00CD4470 / ~CScriptThing 0x004AA840 (out of line at the cold exits),
//   ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC; the global script interface pDSTGame 0x0143E8F8 slots RegisterTimer (87),
//   DeregisterTimer (88), SetTimer (89), GetTimer (90) behind the inline CTimer; through the script's interface (+0x40) NewScriptFrame
//   (slot 7), IsRegionLoaded (slot 12), GetThingWithScriptName (slot 72), Pause (slot 376); the things' implementation slots GetPos (6),
//   MsgIsHitBy (21), MsgIsHitBySpecialAbilityFrom (41), MsgIsHitByAnySpecialAbilityFrom (42) behind the inlined null-safe wrappers, and
//   IsAlive (slot 75) through the inlined IsDead.
// Strings: "OakvaleMemorialGarden" 0x012C4824, "SecretWhisperingMan" 0x012F0FD0, "SecretWhisperingFriend" 0x012F0FB0,
//   "SCRIPT_NAME_HERO" 0x0125D1C8. Floats 2.0f / 1.0f immediate. NullCoord 0x0143E8E0.
// Layout: interface pointer +0x40, ParanoidState +0x48 (engine/CV_ParanoidWhispersScript.h).
// Shape: the generated-script form of the landed sibling CSecretWhisperingMan::Main 0x00EBFD10 -- a TRetVoid _Fail_Val local, every
//   terminate check `return _Fail_Val.Return();`, the endless loop `for (; !false; Game->NewScriptFrame())` with the check first. With it
//   VC7.1's per-site inline decisions land as retail's: the loop-top exit expands ~CTimer and both ~CScriptThing, six exits expand only
//   ~CTimer (cross-jumped into one tail), four call ~CTimer 0x00CD4470; the other exits call ~CScriptThing 0x004AA840. A plain
//   `while (!IsActiveThreadTerminating())` loop gives 2005 bytes (the exits colder). The hit tests keep their conditional
//   "SCRIPT_NAME_HERO" temporaries under ebx construction flags; the found result is a named bool.
// Inline bodies: retail expands GetPos (null PImp -> NullCoord), the three hit wrappers (null PImp -> false) and IsDead (!IsAlive(),
//   through the vtable) at this row's sites, so they are defined inline after the headers as the landed precedents do (0x00ED9790,
//   0x00E6AD20); IsAlive stays out of line (direct calls 0x004AB130 on the locals).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CV_ParanoidWhispersScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#include "engine/EHeroAbility.h"
#include "engine/TRetVoid.h"
extern CGameScriptInterfaceBase* pDSTGame;
inline CTimer::CTimer() { TimerIndex=pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex,time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline CScriptThing::~CScriptThing() {}
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }
inline bool CScriptThing::MsgIsHitBy(const CCharString& attacker) const { if (!PImp.Data) return false; return PImp->MsgIsHitBy(attacker); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility ability, const CCharString& attacker) const { if (!PImp.Data) return false; return PImp->MsgIsHitBySpecialAbilityFrom(ability,attacker); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& attacker) const { if (!PImp.Data) return false; return PImp->MsgIsHitByAnySpecialAbilityFrom(attacker); }
inline bool CScriptThing::IsDead() const { return !IsAlive(); }
bool FABLE_FASTCALL IsDistanceFromThingToPositionOver(const CScriptThing&,const C3DVector&,float);
bool FABLE_FASTCALL IsDistanceFromThingToPositionUnder(const CScriptThing&,const C3DVector&,float);

void NScript::CV_ParanoidWhispersScript::WatchForAngryTraders()
{
    TRetVoid _Fail_Val;
    while (!Game->IsRegionLoaded("OakvaleMemorialGarden")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing Man=Game->GetThingWithScriptName("SecretWhisperingMan");
    C3DVector ManStartPos=Man.GetPos();
    CScriptThing Friend=Game->GetThingWithScriptName("SecretWhisperingFriend");
    C3DVector FriendStartPos=Friend.GetPos();
    CTimer AngryTimer;
    for (; !false; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        bool hit=ParanoidState!=PS_ANGRY &&
            (Man.MsgIsHitBy("SCRIPT_NAME_HERO") ||
             (Man.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Man.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL,"SCRIPT_NAME_HERO")) ||
             Friend.MsgIsHitBy("SCRIPT_NAME_HERO") ||
             (Friend.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Friend.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL,"SCRIPT_NAME_HERO")));
        if (hit) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            AngryTimer=20;
            ParanoidState=PS_ANGRY;
        }
        if (ParanoidState==PS_ANGRY) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            while (AngryTimer.GetTime()!=0) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                bool hit_again=Man.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                    (Man.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Man.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL,"SCRIPT_NAME_HERO")) ||
                    Friend.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                    (Friend.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Friend.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL,"SCRIPT_NAME_HERO"));
                if (hit_again) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    AngryTimer=20;
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if ((Man.IsAlive() && Friend.IsDead()) || (Man.IsDead() && Friend.IsAlive())) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                return _Fail_Val.Return();
            }
            ParanoidState=PS_REPOSITION;
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (IsDistanceFromThingToPositionOver(Man,ManStartPos,2.0f) || IsDistanceFromThingToPositionOver(Friend,FriendStartPos,2.0f)) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                ParanoidState=PS_REPOSITION;
            }
        }
        if (ParanoidState==PS_REPOSITION) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (IsDistanceFromThingToPositionUnder(Man,ManStartPos,1.0f) && IsDistanceFromThingToPositionUnder(Friend,FriendStartPos,1.0f)) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game->Pause(1.0f);
                ParanoidState=PS_WHISTLING;
            }
        }
    }
}