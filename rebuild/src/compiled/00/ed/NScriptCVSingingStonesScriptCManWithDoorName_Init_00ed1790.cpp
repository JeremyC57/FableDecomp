// NScript::CV_SingingStonesScript::CManWithDoorName::Init -- makes the entity's thing persistent (Game->SetThingPersistent(Me, true))
// Leaf: ?Init@CManWithDoorName@CV_SingingStonesScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ED1790, 20 bytes, thiscall. Slot 2 of the entity vtable 0x012F2C98 (read from retail .rdata).
// Identity: PDB ?Init@CManWithDoorName@CV_SingingStonesScript@NScript@@EAEXXZ (the header declares the override); the slot is in LEFT_SMALL (data-referenced only).
// Shape: as the landed CV_BanditCampPathScript::CBCP_Bandit::Init 0x00E475B0 (same 20 bytes): Game slot +0x774, (Me, 1).
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CV_SingingStonesScript.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_MANWITHDOORNAME_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CV_SingingStonesScript.h"
void NScript::CV_SingingStonesScript::CManWithDoorName::Init()
{
    Game->SetThingPersistent(Me, true);
}
