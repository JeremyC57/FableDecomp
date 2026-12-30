// CAIStateGroup_MinionGuardReactToCriminal::IsRunnable() -- runnable when the guard's village holds the hero as a criminal, the guard perceives (and can see or smell) the hero, and either the village has no warning string for the current crimes or nobody is handling the criminal yet
// Leaf: ?IsRunnable@CAIStateGroup_MinionGuardReactToCriminal@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00932990, length 435 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined lookup 0x23 = CTCVillager) and the const LowerBound @ 0x004365B0
// (0x34 = CTCPerceiveThing), GFGetPVillageInterface @ 0x007EE540 (manifest "IS_THING_ALIVE<..>" propagated),
// CTCVillage::IsHeroCriminal @ 0x0065BFCE, CAIStateGroupBase::GetPPlayerManager @ 0x008FCF90, CPlayerManager::GetMainPlayer
// @ 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0, CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 /
// SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10, CTCPerceiveThing::GetPerceivedThing @ 0x007446A0 (twice), the this-TU
// operator==(const CThing*, const CIntelligentPointer&) @ 0x00933250 (register arguments; manifest label propagated),
// CTCPerceiveThing::IsThingPerceived @ 0x00661600, CTCVillage::GetWarningStringForCurrentCrimes @ 0x0065A075,
// CBasicString<char>::operator== @ 0x004115A0, ~CCharString @ 0x0099EAE0, IS_THING_ALIVE<CThingAICreature*> @ 0x004A88F0.
// Globals: the empty literal @ 0x0122D70E; CIntelligentPointer<CThingPlayerCreature> vtable 0x01231C4C.
// Shape: the villager lookup is the out-pointer GetInterface whose miss path passes the never-written word; nested ifs
// share one false exit; `== ""` is the inline CCharString compare (strcmp intrinsic on the null block); the pointer
// operator= names the item before SetPItem, which keeps the &PHero lea after the temporary's GetPItem call.
// Layout: every class comes from its shared header. engine/CTCVillage.h has GuardWarningHero +0xDC as bytes, so it is read through the pointer's base class.
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#define FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETPERCEIVEDTHING
#define FABLE_RETAIL_CTCPERCEIVETHING_ISTHINGPERCEIVED_DECL
#define FABLE_RETAIL_GUARD_CRIMINAL_UPDATE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOCRIMINAL_VIRTUAL_MODEL
#define FABLE_RETAIL_CAIBRAIN
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_INCREASEHEROENEMYOFGUARDS
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_MinionGuardReactToCriminal.h"
#include "engine/CAIBrain.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"

bool CAIStateGroup_MinionGuardReactToCriminal::IsRunnable()
{
    CTCVillageMember* villager;
    GetCreature().GetTC(TCI_VILLAGE_MEMBER, &villager);
    CTCVillage* village = villager->GetPVillage();
    if (village != 0 && village->IsHeroCriminal()) {
        const CThing* creature = &GetCreature();
        const CTCPerceiveThing* perceive;
        if (creature->PeekTC(TCI_PERCEIVE_THING, &perceive)) {
            PHero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
            if (PHero.Get() != 0 && perceive->GetPerceivedThing() != 0
                && perceive->GetPerceivedThing() == PHero && perceive->IsThingPerceived()) {
                bool isFine;
                long amount;
                bool noWarning = village->GetWarningStringForCurrentCrimes(0, isFine, amount) == "";
                if (noWarning)
                    return true;
                return !IS_THING_ALIVE((CThingAICreature*)reinterpret_cast<const CBaseIntelligentPointer&>(village->GuardWarningHero).GetPItem());
            }
        }
    }
    return false;
}
