// Leaf: ?RemovePlayerCharacter@CPlayerManager@@QAEXJ@Z
// CPlayerManager::RemovePlayerCharacter(long player) -- the player of that number gives up its character
// Retail: Fable.exe (TLC, VC7.1) @ 0x00449B40: `mov eax,[esp+4] ; push eax ; call 0x004498C0 ; mov ecx,eax ; call 0x00487BD0 ; ret 4`.
// Callees: CPlayerManager::GetPlayer(long) @ 0x004498C0 (ecx = this, unchanged), CPlayer::UninitCharacter() @ 0x00487BD0.
#define FABLE_RETAIL_CPLAYERMANAGER_REMOVEPLAYERCHARACTER_DECL
#define FABLE_RETAIL_CPLAYER_UNINITCHARACTER_DECL
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"

void CPlayerManager::RemovePlayerCharacter(long player)
{
    GetPlayer(player).UninitCharacter();
}
