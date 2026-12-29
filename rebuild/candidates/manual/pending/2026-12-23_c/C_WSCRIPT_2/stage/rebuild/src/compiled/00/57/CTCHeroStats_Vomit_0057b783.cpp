// CTCHeroStats::Vomit() -- makes the hero throw up: plays the puke into/loop/out-of action for a drunkenness-scaled random time, counts it, posts the deed and empties the beer reservoir
// Leaf: ?Vomit@CTCHeroStats@@QAEXXZ
// The components a thing has are a std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z, declared only (FABLE_RETAIL_STLP_BITSET_TEST_DECL): Fable.exe calls 0x00410DE0.
// The frames per second (0x01375550) are the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057B783, 596 bytes; size TU with the biased `lea ebp,[esp-78h]` frame:
// `#pragma optimize("s", on)` alone (adding `optimize("y", off)` as the smaller CTCHeroStats rows gives `mov ebp,esp`).
// Callees: CTCBase::PeekPlayerManager() @ 0x00686D50, CPlayerManager::GetMainPlayer() @ 0x00449960,
//          CPlayer::GetPControlledCreature() @ 0x00487DC0, CTCBase::GetDefinitionManager() @ 0x006869D0, CTCBase::GetPWorldSeed()
//          @ 0x00686DA0, _ftol @ 0x00BFEA70, GFRandom(range, seed) @ 0x004CDAE0 (__fastcall), CCharString @ 0x0099EBF0 /
//          ~CCharString @ 0x0099EAE0 ("ST_PUKE_INTO" 0x0124F37C, "ST_PUKE_LOOP" 0x0124F38C, "ST_PUKE_OUTOF" 0x0124F39C),
//          CCreatureAction_PlayIntoLoopOutOfAnimation ctor @ 0x008427E0 and its implicit dtor @ 0x0057A545 (emitted in
//          this TU), std::bitset::test @ 0x00410DE0, CVectorMap::LowerBound @ 0x0040F020,
//          CTCHeroOnlineScoreboard::UpdateScoreForActivity @ 0x0055F3B0, CThingCreatureBase::IsFreeToPerformAction
//          @ 0x00662210 / SetCurrentAction @ 0x006644F0, CThing::GetPos() @ 0x004C73D0,
//          CTCHeroOpinionDeedLog::PostDeed @ 0x006C6990, CWorld::GetFrame() @ 0x0049D870.
// Globals: 3.0f @ 0x0122DED4, 1.0f @ 0x0122DED8, 2^32 @ 0x0122DCB4, CMainGameComponent::GetConstantFPS() @ 0x01375550.
// Shape: the loop time is `(Drunkenness - 3) / def` capped at the def's maximum, then a random whole number of seconds
// from the def's minimum (unsigned GFRandom result, hence the 2^32 fix-up); the animation names are implicit
// const char* -> const CCharString& conversions (all built before the first push). The scoreboard (interface 0x10D)
// comes from the unchecked out-parameter GetTC of engine/CThing.h, whose entry pick is one ternary (component straight into
// ecx; the miss path reads the never-written out word); interface 0x51 is the opinion deed log.
// Layout: retail CTCHeroStats sits 0x18 below the PDB here (engine/CTCHeroStats.h): NumberOfVomits +0xEC (PDB +0xF4),
// Drunkenness +0x19C (PDB +0x1B4), BeerReservoir +0x1A0, FrameToVomit +0x1AC, DeedHandle +0x1B0, FrameEndVomit +0x1B4.
// Classes: all from the shared headers but CTCHeroStats itself, which engine/CTCHeroStats.h has without a declaration of Vomit. The network switch of
//   the scoreboard brings the enumerators of EOnlineScoreboardActivity (OSA_PUKINGS = 15); the switches from CWIDESTRING to SCOREBOARD are what it needs.
#pragma optimize("s", on)

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYINTOLOOPOUTOFANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CTCBASE_WORLDSEED
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_NETWORK
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SCOREBOARD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_HEROSTATSDEF
#define FABLE_RETAIL_PLAYER
#include "engine/CThingPlayerCreature.h"
#include "engine/CCreatureAction_PlayIntoLoopOutOfAnimation.h"
#include "engine/CTCHeroOnlineScoreboard.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/EOpinionPostDeedType.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CHeroStatsDef.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#include "engine/GFRandom.h"

class CTCHeroStats : public CTCBase { public:      // CTCBase: 0xC bytes, ParentThing +0x004
    unsigned char _pad_0x00c[0xE0];
    long          NumberOfVomits;                    // +0x0EC (PDB +0xF4)
    unsigned char _pad_0x0f0[0xAC];
    float         Drunkenness;                       // +0x19C (PDB +0x1B4)
    float         BeerReservoir;                     // +0x1A0 (PDB +0x1B8)
    float         DrinkAffectMultiplier;             // +0x1A4
    float         DrinkAffectMultiplierMultiplier;   // +0x1A8
    long          FrameToVomit;                      // +0x1AC (PDB +0x1C4)
    long          DeedHandle;                        // +0x1B0 (PDB +0x1C8)
    long          FrameEndVomit;                     // +0x1B4 (PDB +0x1CC)

    const CHeroStatsDef* GetHeroStatsDef() const { return GetDefinitionManager().PHeroStatsDef; }
    void Vomit();
};

void CTCHeroStats::Vomit()
{
    CThingPlayerCreature* hero = PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
    float seconds = (Drunkenness - 3.0f) / GetHeroStatsDef()->PintsOfSobrietyPerSecondOfPuke;
    if (GetHeroStatsDef()->MaxVomitTime < seconds)
        seconds = (float)GetHeroStatsDef()->MaxVomitTime;
    float loopTime = (float)(GetHeroStatsDef()->MinVomitTime +
                             GFRandom((long)(seconds + 1.0f - GetHeroStatsDef()->MinVomitTime), GetPWorldSeed()));
    CCreatureAction_PlayIntoLoopOutOfAnimation action(*hero, "ST_PUKE_INTO", "ST_PUKE_LOOP", "ST_PUKE_OUTOF", loopTime,
                                                      false, 0, 1);
    ++NumberOfVomits;
    CTCHeroOnlineScoreboard* scoreboard;
    ParentThing->GetTC(TCI_HERO_ONLINE_SCOREBOARD, &scoreboard);
    scoreboard->UpdateScoreForActivity(CTCHeroOnlineScoreboard::OSA_PUKINGS, (float)NumberOfVomits, false);
    if (hero->IsFreeToPerformAction(action)) {
        FrameToVomit = -1;
        if (hero) {
            CTCHeroOpinionDeedLog* log;
            if (hero->GetTC(TCI_HERO_OPINION_DEED_LOG, &log))
                DeedHandle = log->PostDeed(OPINION_DEED_TYPE_EXPRESSION_FART, hero->GetPos(), 0, 0, OPINION_POST_DEED_TYPE_ALL, false, true, 0, false, 0);
            hero->SetCurrentAction(action);
        }
        long fps = CMainGameComponent::GetConstantFPS();
        FrameEndVomit = (long)(CWorld::GetFrame() + fps * loopTime);
        BeerReservoir = 0.0f;
    }
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
