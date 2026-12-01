// CCreatureAction_SheatheItemToInventory::PerformAction() -- take the item out of the creature's primary carry slot (putting out its fire when it is a live flammable), refresh the sheathed weapons, cancel any melee flourish, restart the current creature mode and, for the main player's creature, drop the player's aggressive mode
// Leaf: ?PerformAction@CCreatureAction_SheatheItemToInventory@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069F4F0, length 379 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature +8), CVectorMap::LowerBound @ 0x0040F020 (inlined lookups: 0x46
// CTCCarrying, bit 6 of +0x28; 0x6D CTCFlammable on the item, bit 13 of +0x2c; 0x13 CTCInventoryWeapons, bit 19 of +0x20; 0x30
// CTCCombat, bit 16 of +0x24; 0x31 CTCCreatureModeManager, bit 17 of +0x24), CTCCarrying::RemoveThingFromPrimarySlot(bool)
// @ 0x006A1E00, CTCFlammable::ExtinguishFire @ 0x00780C80, CTCInventoryWeapons::RefreshSheathedWeapons @ 0x005C9962,
// CTCCombat::SetMeleeFlourishValid(bool) @ 0x00733E10, CTCCreatureModeManager::RestartCurrentMode @ 0x0073A840 (manifest
// "CNavQuadTreeNode::RemoveNeighbours" is propagated), CThing::GetPlayer @ 0x004C7A30, CPlayer::IsMainPlayer @ 0x00487520,
// CPlayer::SetAggressiveMode(bool) @ 0x00487EB0.
// Shape: the carrying and mode-manager components are zero-preloaded `if (HasTC) GetTC` on a creature fetched once per lookup
// (`xor esi,esi` before the GetPItem call); the other three lookups are tested blocks; GetTC as the end/hit ternary (component in ecx) except the CTCCombat one, whose argument push wants the out-parameter GetInterface form (component in eax).
// NF566 (2026-12-01; NF554-1 slot-named row, bin hdr_new_slot): onto engine/CCreatureAction_SheatheItemToInventory.h (slot 3 public virtual)
//   over the retail CCreatureActionBase (FULL_MEMBERS: PCreature +0x08), engine/CThing.h / engine/CThingCreatureBase.h. Ego_r.pdb 0x006C4510 /
//   FableWin.pdb ?PerformAction@CCreatureAction_SheatheItemToInventory@@UAEXXZ. Slot reading (NF563-2): Ego_r vftable 0x0106C4E4 slot 3 is the
//   same name; retail slots 2 (0x00692DB0 EditUpdate) and 4 (0x0069F670 FinishAction) are agree_pdb. 0x0069F4F0 also sits at slot 3 of
//   CCreatureAction_SheatheTrophy's vftable 0x0125FB14 (inheritance: Ego_r's SheatheTrophy vftable 0x01071AFC slot 3 is the same
//   ?PerformAction@CCreatureAction_SheatheItemToInventory@@UAEXXZ; no fold_list line). Second check (NF542-2): Ego_r's twin makes the same
//   calls in the same order. The component classes keep HEAD's row-local views. Was the row-local
//   ?PerformAction@CCreatureAction_SheatheItemToInventory@@QAEXXZ.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
class CTCBase;
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_SheatheItemToInventory.h"
class CPlayer { public:
    void SetAggressiveMode(bool aggressive);    // 0x00487EB0
public:
    bool IsMainPlayer() const;   // 0x00487520
};

class CTCCarrying { public:
    CThing* RemoveThingFromPrimarySlot(bool drop);   // 0x006A1E00
};
class CTCFlammable { public:
    void ExtinguishFire();                      // 0x00780C80
};
class CTCInventoryWeapons { public:
    void RefreshSheathedWeapons();              // 0x005C9962
};
class CTCCombat { public:
    void SetMeleeFlourishValid(bool valid);     // 0x00733E10
};
class CTCCreatureModeManager { public:
    void RefreshCurrentMode();                  // 0x0073A840; NF296: PDB name, was RestartCurrentMode
};
void CCreatureAction_SheatheItemToInventory::PerformAction()
{
    CTCCarrying* carrying = 0;
    {
        CThing* creature = PCreature.Get();
        if (creature->HasTC(TCI_CARRYING))
            carrying = ((CTCCarrying*)&creature->GetTC(TCI_CARRYING));
    }
    CThing* item = carrying->RemoveThingFromPrimarySlot(false);
    if (item && !item->IsDead() && item->HasTC(TCI_FLAMMABLE))
        ((CTCFlammable*)&item->GetTC(TCI_FLAMMABLE))->ExtinguishFire();
    {
        CThing* creature = PCreature.Get();
        if (creature->HasTC(TCI_INVENTORY_WEAPONS))
            ((CTCInventoryWeapons*)&creature->GetTC(TCI_INVENTORY_WEAPONS))->RefreshSheathedWeapons();
    }
    CTCCombat* combat;
    if (PCreature.Get()->GetTC(TCI_COMBAT, &combat))
        combat->SetMeleeFlourishValid(false);
    CTCCreatureModeManager* modeManager = 0;
    {
        CThing* creature = PCreature.Get();
        if (creature->HasTC(TCI_ENTITY_MODE_MANAGER))
            modeManager = ((CTCCreatureModeManager*)&creature->GetTC(TCI_ENTITY_MODE_MANAGER));
    }
    modeManager->RefreshCurrentMode();
    if (PCreature.Get()->GetPlayer().IsMainPlayer())
        PCreature.Get()->GetPlayer().SetAggressiveMode(false);
}