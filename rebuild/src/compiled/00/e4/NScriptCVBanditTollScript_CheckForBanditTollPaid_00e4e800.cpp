// NScript::CV_BanditTollScript::CheckForBanditTollPaid() -- the Bandit Toll quest's watcher thread. Until the bandits are angered,
// each frame: return once the toll bandit is gone (the CIsThingAlive(tollBandit) && CIsThingAlive(hero) predicate); anger them when the
// hero uses the gold, weapon or augmentation chest within 10 units of the nearest TauntingBandit, hits the toll bandit or a living
// bandit (a plain hit, or any special ability but Heal Life), or passes M_HeroSneakingPast within BanditTollSneakDistance without having
// paid; each case starts the matching TEXT_QST_011_* conversation. Once angered, put every living bandit in FACTION_NEUTRAL when
// BanditsFlee, else FACTION_BANDITS, once.
// Leaf: ?CheckForBanditTollPaid@CV_BanditTollScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E4E800, 3404 bytes, thiscall, plain `ret` (three exits: pre-loop, terminate, predicate), no EH frame.
// Identity: Ego_r.pdb 0x00E9FA10 + FableWin.pdb 0x03974D20 ?CheckForBanditTollPaid@CV_BanditTollScript@NScript@@QAEXXZ (declared in
//   engine/CV_BanditTollScript.h).
// Callees: CCharString 0x0099EBF0 / 0x0099EAE0, CBaseClass dtor 0x0099A2E0, IsActiveThreadTerminating 0x00CB7940, SetPredicate
//   0x00CB7920, IsDistanceBetweenThingsUnder 0x00CBE2FF, CScriptThing copy ctor 0x004ABE90 / dtor 0x004AA840 (inline at most sites),
//   CIsThingAlive dtor 0x00E241B0, CPredicate_And<CIsThingAlive,CIsThingAlive> dtor 0x00E24760, vector<CScriptThing>::~vector 0x008AC970
//   (inline at the exits), operator delete 0x00BFE9BC, free 0x00BFEA14; through the interface (+0x40) and the CScriptThing vptr.
// Layout: engine/CV_BanditTollScript.h (PDB): BanditsAngered +0x5C, TollPaid +0x5D, BanditsFlee +0x63, IsFactionSet +0x65;
//   engine/CScriptDef.h BanditTollSneakDistance +0x424 (pGlobalScriptDef 0x0143E90C).
// Shape: generated-script form (a terminate check before each statement). The main loop is `for (;;) { if (IsActiveThreadTerminating())
//   return; ... }` in the generated FOR form `if (false) {} else for`, and so is the first bandit loop (GOTCHAS, T1B8): a `while
//   (!IsActiveThreadTerminating())` head tail-merges the pre-loop return's cleanup into the loop exit (3372 v 3404; retail keeps a full
//   copy with its own epilogue). Guards, measured with `break` (also EQ): none 5422 B, main loop only 4002, first bandit loop only 5360, both bandit
//   loops 4783; main + first bandit loop is EQ (guarding the second bandit loop too is also EQ). Inline CScriptThing Msg* wrappers as in
//   the landed 0x00E6AF20 / 0x00EBF390 rows (pick-any EQ).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#define FABLE_RETAIL_CV_BANDITTOLLSCRIPT_TOLLBANDIT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"
#include "engine/CV_BanditTollScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
#include "engine/fable_script_distance.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
extern CDefPointer<const CScriptDef> pGlobalScriptDef;     // 0x0143E90C
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing):Thing(thing) {}
inline bool CScriptThing::MsgIsUsedBy(const CCharString& user) const { if (!PImp.Data) return false; return PImp->MsgIsUsedBy(user); }
inline bool CScriptThing::MsgIsHitBy(const CCharString& attacker) const { if (!PImp.Data) return false; return PImp->MsgIsHitBy(attacker); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& attacker) const { if (!PImp.Data) return false; return PImp->MsgIsHitByAnySpecialAbilityFrom(attacker); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility ability, const CCharString& attacker) const { if (!PImp.Data) return false; return PImp->MsgIsHitBySpecialAbilityFrom(ability, attacker); }
using namespace NScript;

void NScript::CV_BanditTollScript::CheckForBanditTollPaid()
{
    std::vector<CScriptThing> bandits;
    Game->GetAllThingsWithScriptName("TauntingBandit", bandits);
    Game->GetAllThingsWithScriptName("TollBandit", bandits);
    Game->GetAllThingsWithScriptName("BanditLeader", bandits);
    Game->GetAllThingsWithScriptName("BlockingBandit", bandits);
    CScriptThing tollBandit = Game->GetNearestWithScriptName(Game->GetHero(), "TollBandit");
    CScriptThing sneakMarker = Game->GetNearestWithScriptName(Game->GetHero(), "M_HeroSneakingPast");
    CScriptThing goldChest = Game->GetThingWithScriptName("BT_GoldChest");
    CScriptThing weaponChest = Game->GetThingWithScriptName("BT_WeaponChest");
    CScriptThing augChest = Game->GetThingWithScriptName("BT_AugChest");
    long numBandits = bandits.size();
    long sneakDistance = pGlobalScriptDef->BanditTollSneakDistance;
    SetPredicate(CIsThingAlive(tollBandit) && CIsThingAlive(Game->GetHero()));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    if (false) {} else for (;;) {
        if (IsActiveThreadTerminating()) return;
        if (!BanditsAngered) {
            if (IsActiveThreadTerminating()) return;
            if (goldChest.MsgIsUsedBy("SCRIPT_NAME_HERO") || weaponChest.MsgIsUsedBy("SCRIPT_NAME_HERO") || augChest.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) return;
                CScriptThing tauntingBandit = Game->GetNearestWithScriptName(Game->GetHero(), "TauntingBandit");
                if (IsDistanceBetweenThingsUnder(tauntingBandit, Game->GetHero(), 10.0f)) {
                    if (IsActiveThreadTerminating()) return;
                    Game->Pause(2.0f);
                    BanditsAngered = true;
                    long conv = Game->AddNewConversation(tauntingBandit, false, false);
                    Game->AddPersonToConversation(conv, Game->GetHero());
                    Game->AddLineToConversation(conv, "TEXT_QST_011_BANDIT_STEALING_10", false, tauntingBandit, Game->GetHero());
                }
            }
            if (tollBandit.MsgIsHitBy("SCRIPT_NAME_HERO") || (tollBandit.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !tollBandit.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                if (IsActiveThreadTerminating()) return;
                BanditsAngered = true;
                long conv = Game->AddNewConversation(tollBandit, false, false);
                Game->AddPersonToConversation(conv, Game->GetHero());
                Game->AddLineToConversation(conv, "TEXT_QST_011_TOLLBANDIT_ANGERED_10", false, tollBandit, Game->GetHero());
            }
            if (false) {} else for (long i = 0; i < numBandits; i++) {
                if (IsActiveThreadTerminating()) return;
                if (bandits[i].IsAlive()) {
                    if (IsActiveThreadTerminating()) return;
                    if (bandits[i].MsgIsHitBy("SCRIPT_NAME_HERO") || (bandits[i].MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !bandits[i].MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                        if (IsActiveThreadTerminating()) return;
                        BanditsAngered = true;
                        long conv = Game->AddNewConversation(bandits[i], false, false);
                        Game->AddPersonToConversation(conv, Game->GetHero());
                        Game->AddLineToConversation(conv, "TEXT_QST_011_BANDIT_ANGERED_10", false, bandits[i], Game->GetHero());
                    }
                }
            }
            if (IsActiveThreadTerminating()) return;
            if (!TollPaid && IsDistanceBetweenThingsUnder(sneakMarker, Game->GetHero(), (float)sneakDistance)) {
                if (IsActiveThreadTerminating()) return;
                BanditsAngered = true;
                long conv = Game->AddNewConversation(tollBandit, false, false);
                Game->AddPersonToConversation(conv, Game->GetHero());
                Game->AddLineToConversation(conv, "TEXT_QST_011_TOLLBANDIT_SNEAKPAST_10", false, tollBandit, Game->GetHero());
            }
        } else {
            if (IsActiveThreadTerminating()) return;
            if (!IsFactionSet) {
                if (IsActiveThreadTerminating()) return;
                for (long i = 0; i < numBandits; i++) {
                    if (IsActiveThreadTerminating()) return;
                    if (bandits[i].IsAlive()) {
                        if (IsActiveThreadTerminating()) return;
                        if (BanditsFlee) {
                            if (IsActiveThreadTerminating()) return;
                            Game->EntitySetInFaction(bandits[i], "FACTION_NEUTRAL");
                        } else {
                            if (IsActiveThreadTerminating()) return;
                            Game->EntitySetInFaction(bandits[i], "FACTION_BANDITS");
                        }
                    }
                }
                if (IsActiveThreadTerminating()) return;
                IsFactionSet = true;
            }
        }
        Game->NewScriptFrame();
    }
}