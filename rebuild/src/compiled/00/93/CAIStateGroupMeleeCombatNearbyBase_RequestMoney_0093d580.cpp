// CAIStateGroup_MeleeCombatNearbyBase::RequestMoney() -- when the enemy is the living hero and its fine dialogue is allowed, show the fine for the creature's village's current crimes (with the hero's interface-4 amount), then yield the brain, refresh the best enemy and terminate unless still runnable
// Leaf: ?RequestMoney@CAIStateGroup_MeleeCombatNearbyBase@@IAEXXZ
// Respell (agent DEF70, 2026-12-09, run ora2): was ?RequestMoney@CAIStateGroup_MeleeCombatNearbyBase@@QAEXXZ (public in the row-local model). Ego_r.pdb
//   0x009616D0 and FableWin.pdb 0x02B8F360 spell it protected (IAEXXZ), the spelling its only binder 0x0093D720 binds from engine/
//   CAIStateGroup_MeleeCombatNearbyBase.h. Access change only; bytes unchanged.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093D580, length 408 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::GetPPlayerManager @ 0x008FCF90, CPlayerManager::GetMainPlayer @ 0x00449970,
// CPlayer::GetPControlledCreature @ 0x00487DC0, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PEnemy +0x14), CVectorMap::LowerBound
// @ 0x0040F020 (inlined lookups: 0xF3 = CTCFineDialogue on the hero, 0x23 = CTCVillager, interface 4 on the hero,
// 8 = CTCTargetingAI), CTCFineDialogue::IsAllowed @ 0x007E2790, GFGetPVillageInterface @ 0x007EE540 (twice; manifest
// "IS_THING_ALIVE<..>" propagated), CTCVillage::GetFineAmountForCurrentCrimes @ 0x0065A41C, CTCFineDialogue::Show @ 0x007E27F0,
// the brain's virtual slot 2 (SuspendSuspendableProcess), CTCTargetingAI::UpdatePBestEnemyCreatureForAttack @ 0x007F6200, own virtual slot 14
// IsStillRunnable(bool), Terminate @ 0x008FCF40.
// Shape: the fine dialogue, interface-4 and targeting lookups are the out-parameter GetInterface (component kept in eax;
// the fine dialogue's out word in the frame), the villager lookup is HasTC + the ternary GetTC; the callee-saved pushes
// of edi (hero map) and ebp (fine amount) sink into the branches that need them.
// Header port (agent DEF72, 2026-12-09, run rqmny): the row-local CAIBrain / CAIStateGroupBase / CAIStateGroup_MeleeCombatNearbyBase / CPlayer /
//   CThingPlayerCreature / CTCVillage / CTCVillageMember / CTCTargetingAI / CTCHeroInterface4 models are gone; the row is on the shared engine headers
//   (the _MOVE branch of engine/CAIStateGroup_MeleeCombatNearbyBase.h, which already declares the protected RequestMoney; the hero's interface 4 is
//   CTCHeroStats, its +0x3C is Money, Ego_r.pdb). CTCFineDialogue has no shared header: its two declarations stay row-local. Self and bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY_MOVE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_FINEAMOUNT
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingAI.h"

class CTCFineDialogue { public:                        // interface 0xF3 (TCI_FINE_DIALOGUE); no shared header
    bool IsAllowed();                           // 0x007E2790
    void Show(long fine, long amount, CTCVillage* village);     // 0x007E27F0
};

void CAIStateGroup_MeleeCombatNearbyBase::RequestMoney()
{
    CThing* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCFineDialogue* fine;
    if (hero != 0 && !hero->IsDead() && hero == PEnemy.Get() && hero->GetTC(TCI_FINE_DIALOGUE, &fine)) {
        if (fine->IsAllowed()) {
            CThing* creature = &GetCreature();
            if (creature->HasTC(TCI_VILLAGE_MEMBER)) {
                CTCVillageMember* villager = ((CTCVillageMember*)&creature->GetTC(TCI_VILLAGE_MEMBER));
                if (villager->GetPVillage() != 0) {
                    CTCVillage* village = villager->GetPVillage();
                    long amount = village->GetFineAmountForCurrentCrimes();
                    if (amount > 0) {
                        long heroAmount = 0;
                        CTCHeroStats* tc4;
                        if (hero->GetTC(TCI_HERO_STATS, &tc4))
                            heroAmount = tc4->Money;
                        fine->Show(amount, heroAmount, village);
                        PBrain->SuspendSuspendableProcess();
                        CTCTargetingAI* targeting;
                        if (GetCreature().GetTC(TCI_TARGETING, &targeting))
                            targeting->UpdatePBestEnemyCreatureForAttack(true);
                        if (!IsStillRunnable(true))
                            Terminate();
                    }
                }
            }
        }
    }
}