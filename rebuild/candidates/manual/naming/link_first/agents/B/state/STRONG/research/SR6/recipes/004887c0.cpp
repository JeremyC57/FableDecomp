// CPlayer::SetupInitialPlayerMode() -- add the player's initial mode (1 for the main player, 0x18 otherwise), keeping a front-end mode 0x1b on top if one was active, then make this player the master of every co-op spirit in the world
// Leaf: ?SetupInitialPlayerMode@CPlayer@@AAEXXZ
// (Ego_r.pdb / FableWin.pdb ?SetupInitialPlayerMode@CPlayer@@AAEXXZ, private: the engine/CPlayer.h FABLE_RETAIL_PLAYER_SWITCHCHARACTERS
// declaration; NF551 moved the body off the CPlayer_Methods carrier onto the header class)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004887C0, length 251 bytes, plain `ret`.
// Callees: CPlayerManager::GetMainPlayerNumber 0x00449700 (returns +0x1c; propagated label "CWorld::DrawGetEnvironment"),
// CPlayer::GetCurrentMode 0x00633BE0, RemoveMode(EPlayerMode) 0x00634190, AddMode(EPlayerMode, bool) 0x006345C0,
// CThingSearchTools::GetAllThings<...> 0x0048D400 (World +0x20; the interface type 0xc7 by reference), CVectorMap<
// ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020, CPlayerManager::GetMainPlayer 0x00449970, CTCCoopSpirit::SetMaster
// 0x0066FA50 (stores +0x24; propagated label "CObservable::AddExclusiveObserver"), free 0x00BFEA14 (the vector).
// Layout: engine/CPlayer.h (PlayerManager +0x10, World +0x1C, Number +0x28); CThing
// TC mask +0x20 (0xc7 = word 6 bit 7, the sign bit of byte +0x38), Components +0x44.
// Shape: `long number = Number;` read before the call and `(number != id) ? 0x18 : 1` for the sete/dec/and/inc select; a local
// STLport vector<CThing*> (zeros through ebx) with the count cached before the loop; GetAllThings has a same-TU stand-in
// that reads and rewrites the vector words by value, so the vector does not escape (start kept in edi, zero stores live); the spirit is the uninitialised
// `T* tc; if (HasTC) tc = GetTC;` local (stale value = the search key's frame word).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCCOOPSPIRIT_INTERFACE
#define FABLE_RETAIL_CTCCOOPSPIRIT_SETMASTERPLAYER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_PLAYER_SWITCHCHARACTERS
#define FABLE_RETAIL_CPLAYERMANAGER
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CTCCoopSpirit.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"

void CPlayer::SetupInitialPlayerMode()
{
    long number = Number;
    EPlayerMode mode = (EPlayerMode)((number != ((CPlayerManager*)PlayerManager)->GetMainPlayerNumber()) ? 0x18 : 1);
    bool frontEnd = false;
    if (GetCurrentMode() == 0x1b) {
        frontEnd = true;
        RemoveMode((EPlayerMode)0x1b);
    }
    AddMode(mode, true);
    if (frontEnd)
        AddMode((EPlayerMode)0x1b, false);
    std::vector<CThing*> spirits;
    World->GetThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTC(TCI_COOP_SPIRIT), spirits);
    unsigned long count = spirits.size();
    for (unsigned long i = 0; i < count; ++i) {
        CTCCoopSpirit* spirit;
        spirits[i]->GetTC(TCI_COOP_SPIRIT, &spirit);
        spirit->SetMasterPlayer(((CPlayerManager*)PlayerManager)->GetMainPlayer());
    }
}
