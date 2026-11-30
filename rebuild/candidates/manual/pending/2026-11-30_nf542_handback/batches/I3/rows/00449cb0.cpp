// CPlayerManager::UpgradePlayerToMainPlayer(long player) -- make the given player the main player by swapping characters with the current main player (falling back to the old main player when the swap fails), then kill the old main player's hero thing
// Leaf: ?UpgradePlayerToMainPlayer@CPlayerManager@@QAEXJ@Z
// NF542 (2026-11-30; item 3, NF539-1 tie-break): the registered descriptive self ?SwapToHero@CPlayerManager@@QAEXJ@Z respelled to Ego_r.pdb /
//   FableWin.pdb ?UpgradePlayerToMainPlayer@CPlayerManager@@QAEXJ@Z (not SwapInPlayerToMainPlayer, NF539's pulled spelling). Call target:
//   the agree_pdb caller 0x0066FF20 CTCCoopSpirit::SwapToHero calls this address between GetPos and GetSpiritDefName; its Ego_r.exe twin
//   (0x00677640) and FableWin.exe twin (0x020D73C0) call ?UpgradePlayerToMainPlayer at that point, with the same callee sequence. Callee
//   shape: this body calls SwitchPlayerCharactersWith, GetPControlledCreature twice and CThing::Kill, as Ego_r's UpgradePlayerToMainPlayer
//   (0x004455D0) does; Ego_r's SwapInPlayerToMainPlayer (0x00445560) calls only GetPlayer / GetMainPlayer / SwitchPlayerCharactersWith.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00449CB0, length 99 bytes.
// Callees: CPlayerManager::IsPlayer @ 0x00449880, GetPlayer @ 0x004498C0 (twice), CPlayer::SwitchPlayerCharactersWith
// @ 0x004888C0, CPlayer::GetHeroThing @ 0x00487DC0 (twice; manifest label is STL noise, see GOTCHAS chunk 140),
// CThing::Kill(bool) @ 0x004C9B80.
// Layout: engine/CPlayerManager.h with the retail 12-byte Players vector: MainPlayer +0x1c (PDB +0x20); CPlayer
// Number +0x28 (engine/CPlayer.h).
// Shape: the new main player number is stored before the swap and restored from the old player on failure; the hero
// thing is fetched twice (null test, then the call).
#include "engine/CThing.h"
struct CThingCalls {
};
class CThingPlayerCreature : public CThingCalls { };

// Naming (NF480 gen + k1 key fix, 2026-11-28): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / both PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x004498C0 ?GetPlayer@CPlayerManager@@QAEAAVCPlayer@@J@Z (was ?GetPlayer@CPlayerManager@@QAEPAUCPlayer@@J@Z)
//   0x004888C0 ?SwitchPlayerCharactersWith@CPlayer@@QAE_NAAV1@@Z (was ?SwitchPlayerCharactersWith@CPlayer@@QAE_NPAU1@@Z)
class CPlayer { public:   // NF480 k1 (R480-5): class key as both PDBs give it (?...AAVCPlayer@@); remangles only the two respelt callees
    unsigned char _pad00[0x28];
    long          Number;                                   // +0x28
    bool SwitchPlayerCharactersWith(CPlayer&);  // 0x004888C0
    CThingPlayerCreature* GetPControlledCreature() const;   // 0x00487DC0
};

class CPlayerManager { public:
    void*         __vftable;                                // +0x00
    void*         Component;                                // +0x04
    void*         DefinitionManager;                        // +0x08
    void*         Players[3];                               // +0x0c vector<CPlayer*> (12 bytes in retail)
    long          PlayerNeutral;                            // +0x18
    long          MainPlayer;                               // +0x1c
    bool IsPlayer(long player) const;                             // 0x00449880
    CPlayer& GetPlayer(long);                  // 0x004498C0
    void UpgradePlayerToMainPlayer(long player);
};

void CPlayerManager::UpgradePlayerToMainPlayer(long player)
{
    if (IsPlayer(player)) {
        CPlayer* newPlayer = (&GetPlayer(player));
        CPlayer* oldPlayer = (&GetPlayer(MainPlayer));
        MainPlayer = newPlayer->Number;
        if (!newPlayer->SwitchPlayerCharactersWith(*(oldPlayer)))
            MainPlayer = oldPlayer->Number;
        if (oldPlayer->GetPControlledCreature())
            ((CThing*)(oldPlayer->GetPControlledCreature()))->Kill(true);
    }
}