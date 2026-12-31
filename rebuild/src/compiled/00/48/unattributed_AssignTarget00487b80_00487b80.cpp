// CPlayer::SetPlayerCharacter(CThingPlayerCreature*) -- keep the player's own creature in the intelligent pointer at +0x34
// Leaf: ?SetPlayerCharacter@CPlayer@@QAEXPAVCThingPlayerCreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00487B80, 71 bytes, thiscall, ret 4.
// Name: Ego_r.pdb 0x00493400 and FableWin.pdb, between GetPPlayerCharacterThing (0x00487B70) and UninitCharacter (0x00487BD0) as in retail.
// Shape: the temporary CIntelligentPointer<CThingPlayerCreature> (vtable 0x01231C4C, its RTTI name) built from the argument and assigned
//   (GetPItem 0x00A01B50, SetPItem 0x00A01B90) to PlayerCharacter, then ~CBaseIntelligentPointer 0x00A01C10.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPlayerCreature.h"
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYER_SETPLAYERCHARACTER
#include "engine/CPlayer.h"

void CPlayer::SetPlayerCharacter(CThingPlayerCreature* creature)
{
    PlayerCharacter = creature;
}
