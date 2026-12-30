// CAIStateGroup_EatAtTable::OnReplace() -- drop mode 0x28, free the table seat (getting up when seated), drop or replace the carried tankard, then drop the sitting mode unless the get-up took it
// Leaf: ?OnReplace@CAIStateGroup_EatAtTable@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096CFC0, 463 bytes, slot 10 of the vftable.
// Callees: CVectorMap::LowerBound 0x0040F020 (the expanded GetTC lookups), CTCCreatureModeManager::RemoveMode 0x0073ABA0,
//   CTCTavernTable::GetSeatState 0x007B8570, FreeSeat 0x007B8AA0 and SetFood 0x007B85F0, NCreatureMode::GetUpFromSitting 0x0085FF10,
//   CTCCarrying::GetThingInPrimarySlot 0x006A1440 and RemoveThingFromPrimarySlot 0x006A1E00, CTCTavernTankard::ReplaceTankard 0x00947C30,
//   CThing::Kill 0x004C9B80.
// Model: engine/CAIStateGroup_EatAtTable.h with the shared component headers; no class of its own. No shared header declares
//   GetUpFromSitting (Ego_r.pdb and FableWin.pdb), so its declaration stands here.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCTAVERNTABLE_SEATS
#define FABLE_RETAIL_CTCTAVERNTABLE_SETFOOD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCTAVERNTABLE_GETSEATSTATE
#define FABLE_RETAIL_CTCTAVERNTABLE_FREESEAT
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_EatAtTable.h"
#include "engine/CAIBrain.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCTavernTable.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCTavernTankard.h"
namespace NCreatureMode {
bool __fastcall GetUpFromSitting(CThingCreatureBase& creature, long sit_mode_type, const CCharString& anim, CAIBrain* brain);   // 0x0085FF10
}

void CAIStateGroup_EatAtTable::OnReplace()
{
    CTCCreatureModeManager* modes;
    GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
    modes->RemoveMode(0x28);
    bool removeSitMode = true;
    if (Table.Get()) {
        CTCTavernTable* table;
        if (!Table.Get()->GetTC(TCI_TAVERN_TABLE, &table))
            return;
        if (table->GetSeatState(SeatIndex)) {
            bool gotUp;
            {
                CCharString anim("SIT_AT_TABLE_OUTOF");
                gotUp = NCreatureMode::GetUpFromSitting(GetCreature(), 11, anim, PBrain);
            }
            if (gotUp)
                removeSitMode = false;
        }
        table->FreeSeat(SeatIndex, SeatActionPointIndex);
        table->Occupants[SeatIndex] = 0;
        CTCCarrying* carrying;
        GetCreature().GetTC(TCI_CARRYING, &carrying);
        CThing* item = carrying->GetThingInPrimarySlot();
        if (item && !item->IsDead()) {
            carrying->RemoveThingFromPrimarySlot(false);
            if (item->HasTC(TCI_TAVERN_TANKARD))
                ((CTCTavernTankard*)&item->GetTC(TCI_TAVERN_TANKARD))->ReplaceTankard();
            else {
                item->Kill(true);
                table->SetFood(SeatIndex, 0);
            }
        }
    }
    if (removeSitMode)
        modes->RemoveMode(11);
}
