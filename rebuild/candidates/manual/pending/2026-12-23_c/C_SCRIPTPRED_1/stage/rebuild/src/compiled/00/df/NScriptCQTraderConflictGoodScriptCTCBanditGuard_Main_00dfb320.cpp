// NScript::CQ_TraderConflictGoodScript::CTC_BanditGuard::Main() -- a bandit-camp security guard in the trader-conflict (good) quest: alive filter on Me, scripted control (priority 2, retried each frame), wait until the hero is within 15 units, then speak once -- a costume remark when the hero wears the whole bandit outfit or part of it (first time only), else one of the rotating security challenges -- and idle with scripted control released
// Leaf: ?Main@CTC_BanditGuard@CQ_TraderConflictGoodScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DFB320, 1637 bytes (+ int3 padding); entity-script vtable slot 1 (Main);
//   PDB ?Main@CTC_BanditGuard@CQ_TraderConflictGoodScript@NScript@@EAEXXZ.
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840 (the CIsThingAlive predicate, vtable 0x012C32F0), SetPredicate
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseObject ctor 0x0099A380, the scripted-thing handle's IsValid
//   0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0, CCharString 0x0099EBF0 / 0x0099EAE0, IsDistanceBetweenThingsUnder
//   0x00CBE2FF (__fastcall); GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 187
//   IsWearingClothingItem, 364 AddNewConversation, 365 AddPersonToConversation, 366 AddLineToConversation.
// Strings: the five OBJECT_HERO_*_BANDITCAMP items 0x012C8544/8524/85A4/8564/8584, the costume lines 0x012DED88 / 0x012DED4C,
//   the security lines 0x012DECF4 (_10) and 0x012DED20 (_20, used by case 1 and the default: /GF pools the literal).
// Layout: Ego_r.pdb CTC_BanditGuard (0x1c): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18.
//   CQ_TraderConflictGoodScript sits 0x14 below the Ego_r.pdb offsets and its AllCreatures vector is the 12-byte retail
//   vector: BanditSecurityLinesSaid +0x5c, CommentedOnBanditCostume +0x66.
// Shape: the landed CMuteGuardOutsideWoods::Main 0x00D86150 / CWaitingGuardInWoods::Main 0x00D86680 models; each costume
//   test owns five conditional CCharString temporaries (flag word in ebx) and is materialised as a bool before its branch;
//   the full- and part-costume arms share one cross-jumped tail; the security line is a switch with the default arm first.
// Identity: slot 1 of the class table 0x012DECD8, which the class's own Alloc 0x00DFB250 stores; virtual and private in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/EScriptAIPriority.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_TraderConflictGoodScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
#include "engine/fable_script_distance.h"
namespace NScript {
class CQ_TraderConflictGoodScript::CTC_BanditGuard : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_TraderConflictGoodScript& ParentClass;   // +0x14
    CQ_SunnyvaleMasterData* PMasterData;   // +0x18
private:
    virtual void Main();
};
}

void NScript::CQ_TraderConflictGoodScript::CTC_BanditGuard::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, SCRIPT_AI_PRIORITY_MEDIUM)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 15.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    bool fullCostume = !ParentClass.CommentedOnBanditCostume
                    && Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_SHIRT_BANDITCAMP")
                    && Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_TROUSERS_BANDITCAMP")
                    && Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_HAT_BANDITCAMP")
                    && Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_BOOTS_BANDITCAMP")
                    && Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_GLOVES_BANDITCAMP");
    if (fullCostume) {
        if (IsActiveThreadTerminating()) return;
        long conversation = Game->AddNewConversation(Me, false, false);
        Game->AddPersonToConversation(conversation, Game->GetHero());
        Game->AddLineToConversation(conversation, "TEXT_QST_B11_BANDIT_ATTACK_WEARING_BANDIT_COSTUME_10", false, Me, Game->GetHero());
        ParentClass.CommentedOnBanditCostume = true;
    }
    else {
        bool partCostume = !ParentClass.CommentedOnBanditCostume
                        && (Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_SHIRT_BANDITCAMP")
                            || Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_TROUSERS_BANDITCAMP")
                            || Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_HAT_BANDITCAMP")
                            || Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_BOOTS_BANDITCAMP")
                            || Game->IsWearingClothingItem(Game->GetHero(), "OBJECT_HERO_GLOVES_BANDITCAMP"));
        if (partCostume) {
            if (IsActiveThreadTerminating()) return;
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            Game->AddLineToConversation(conversation, "TEXT_QST_B11_BANDIT_ATTACK_WEARING_PART_BANDIT_COSTUME_10", false, Me, Game->GetHero());
            ParentClass.CommentedOnBanditCostume = true;
        }
        else {
            if (IsActiveThreadTerminating()) return;
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            switch (ParentClass.BanditSecurityLinesSaid) {
            case 0:
                Game->AddLineToConversation(conversation, "TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_10", false, Me, Game->GetHero());
                break;
            case 1:
                Game->AddLineToConversation(conversation, "TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_20", false, Me, Game->GetHero());
                break;
            default:
                Game->AddLineToConversation(conversation, "TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_20", false, Me, Game->GetHero());
                break;
            }
            if (ParentClass.BanditSecurityLinesSaid < 1)
                ++ParentClass.BanditSecurityLinesSaid;
            else
                ParentClass.BanditSecurityLinesSaid = 0;
        }
    }
    if (scripted.IsValid())
        scripted.Release();
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}
