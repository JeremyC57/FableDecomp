// CTCTavernGameSpotTheAddition::EndRound() -- end-of-game override: tavern-game hook, score = the time taken, and a won game with no best time yet (0) or a faster time flags a new best score; enters state 8
// Leaf: ?EndRound@CTCTavernGameSpotTheAddition@@UAEXXZ
// Retail: Fable.exe @ 0x007D7BA0, 101 bytes; CTCTavernGameSpotTheAddition vtable 0x0126F814 slot 33 (same slot as the landed
//         CTCTavernGameShoveHaPenny::vfunc_33 0x007CF4C0).
// Callees: CTCTavernGame::vfunc_33 0x005E9AA0 (non-virtual base call; manifest "CXMVPlaybackInfo" ctor label is a
//          propagation); CTCTavernGame::GetHeroStats(CHeroStats**) 0x005EB4B0 (out parameter); CTCTavernGame::SetState(long)
//          0x005E9B20. Float pool 0x0122DEDC = 0.0f.
// Layout: CTCTavernGame (retail): GameWon +0x21, Score +0x2c, NewBestScore +0xa0; retail CTCTavernGameSpotTheAddition::
//         CurrentTime +0xf4 (PDB +0x10c); the hero stats record holds the best spot-the-addition time at +0x190.
// Shape: the stats out pointer is UNinitialised (no zero store); `GameWon == true` compares against the dl=1 that is
//        reused for the `true` store; `best == 0.0f` is `fld [0.0] ; fld best ; fucompp ; test ah,44h ; jnp`,
//        `time < best` is `fld time ; fcomp best ; test ah,5 ; jp`.
// Account C (2026-12-27): the local CHeroStats, CTCTavernGame and CTCTavernGameSpotTheAddition are gone; the classes come from the shared headers. Names: ?EndRound@CTCTavernGame@@UAEXXZ and
//   ?GetHeroStats@CTCTavernGame@@QAEXPAPAVCTCHeroStats@@@Z (Ego_r.pdb, Ego_d.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCTAVERNGAME
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCTavernGameSpotTheAddition.h"
#include "engine/CTCHeroStats.h"

void CTCTavernGameSpotTheAddition::EndRound()
{
    CTCTavernGame::EndRound();
    CTCHeroStats* stats;
    GetHeroStats(&stats);
    Score = CurrentTime;
    if (GameWon == true) {
        if (stats->BestTimeGuessTheAddition == 0.0f || CurrentTime < stats->BestTimeGuessTheAddition)
            NewBestScore = true;
    }
    SetState(ETGS_REACTION_AND_PAYOUT);
}