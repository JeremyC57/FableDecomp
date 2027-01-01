// CPlayerManager::GetPlayer(long number) -- the player whose Number matches, else the neutral player
// Leaf: ?GetPlayer@CPlayerManager@@QAEAAVCPlayer@@J@Z
// Retail: Fable.exe @ 0x004498C0, 73 bytes, `ret 4`; Ego_r.pdb ?GetPlayer@CPlayerManager@@QAEAAVCPlayer@@J@Z. 0x004498C0 and 0x00449910
// are byte-identical (the const and non-const overloads); which address is which overload is not recoverable from the bytes.
// Layout: retail CPlayerManager -- Players (12-byte STLport vector<CPlayer*>) +0x0c, PlayerNeutral +0x18 (Ego_r.pdb +0x1c with a
// 16-byte vector); both classes from the shared headers, CPlayer::Number +0x28.
// Unit: DestroyPlayers 0x0044A070 stands below and expands this function; its row includes this one.
// Shape: /O2 (16-aligned entry, `lea ecx,[ecx]` loop pad); size() read once into a local count, `long` index.
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYER_LIFETIME
#define FABLE_RETAIL_PLAYER_CREATECHARACTER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_PLAYER_MODES_LIST
#define FABLE_RETAIL_CCAMERA
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR             // the default constructor of CCamera
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CPLAYER_UNINITIALISE
#include "stlport/fable_containers.h"
#include "engine/CPlayer.h"
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERMANAGER_TYPED_PLAYERS_PASS33
#define FABLE_RETAIL_CPLAYERMANAGER_DESTROYPLAYERS
#include "engine/CPlayerManager.h"
extern long g_NoPlayerNumber_013760b0;                   // 0x013760B0

CPlayer& CPlayerManager::GetPlayer(long number)
{
    const long count = Players.size();
    for (long i = 0; i < count; ++i)
    {
        if (Players[i]->Number == number)
            return *Players[i];
    }
    return *Players[PlayerNeutral];
}

// 0x0044A070; its row includes this one.
void CPlayerManager::DestroyPlayers()
{
    for (unsigned int i = 0; i < Players.size(); ++i)
        GetPlayer(i).Uninitialise();
    for (unsigned int j = 0; j < Players.size(); ++j)
        delete Players[j];
    Players.clear();
    PlayerNeutral = g_NoPlayerNumber_013760b0;
    MainPlayer = g_NoPlayerNumber_013760b0;
}
