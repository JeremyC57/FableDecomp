// CV_ExposeMayorScript::GossipSetup() -- register the three Bowerstone mayor gossip categories (ExposedMayor, ExposedMayorNotBecomeMayor, BribedMayor) with their rumour text, the Bowerstone Posh village and the villagers faction
// Leaf: ?GossipSetup@CV_ExposeMayorScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E76040, length 784 bytes (+ int3 padding; `ret`).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0; CGameScriptInterface slots 717
//   AddRumourCategory (+0xb34), 718 AddNewRumourToCategory (+0xb38), 721 AddGossipVillage (+0xb44), 722
//   AddGossipFactionToCategory (+0xb48) -- the slot names of the landed CV_TravellingHeroesScript::GossipSetup 0x00EE07E0.
// Data: "ExposedMayor" 0x012E9888, "TEXT_AI_GOSSIP_MAYOR_EXPOSED" 0x012E9868, "ExposedMayorNotBecomeMayor" 0x012E984C,
//   "TEXT_AI_GOSSIP_MAYOR_EXPOSED_NOT_BECOME" 0x012E9824, "BribedMayor" 0x012E9818, "TEXT_AI_GOSSIP_MAYOR_BRIBED" 0x012E97FC,
//   "VILLAGE_BOWERSTONE_POSH" 0x012C4E90, "FACTION_VILLAGERS" 0x0125EAB4.
// Shape: every argument is a string literal converted implicitly to `const CCharString&`, so VC builds all the
//   temporaries (right to left) before the first push and destroys them after the call; no EH frame (no /EHsc).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_ExposeMayorScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CV_ExposeMayorScript::GossipSetup()
{
    Game->AddRumourCategory("ExposedMayor");
    Game->AddNewRumourToCategory("ExposedMayor", "TEXT_AI_GOSSIP_MAYOR_EXPOSED");
    Game->AddGossipVillage("ExposedMayor", "VILLAGE_BOWERSTONE_POSH");
    Game->AddGossipFactionToCategory("ExposedMayor", "FACTION_VILLAGERS");

    Game->AddRumourCategory("ExposedMayorNotBecomeMayor");
    Game->AddNewRumourToCategory("ExposedMayorNotBecomeMayor", "TEXT_AI_GOSSIP_MAYOR_EXPOSED_NOT_BECOME");
    Game->AddGossipVillage("ExposedMayorNotBecomeMayor", "VILLAGE_BOWERSTONE_POSH");
    Game->AddGossipFactionToCategory("ExposedMayorNotBecomeMayor", "FACTION_VILLAGERS");

    Game->AddRumourCategory("BribedMayor");
    Game->AddNewRumourToCategory("BribedMayor", "TEXT_AI_GOSSIP_MAYOR_BRIBED");
    Game->AddGossipVillage("BribedMayor", "VILLAGE_BOWERSTONE_POSH");
    Game->AddGossipFactionToCategory("BribedMayor", "FACTION_VILLAGERS");
}