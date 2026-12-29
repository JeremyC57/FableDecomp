// CCreatureActionBase::GetPrecedingAction(CCreatureActionBase*&) const -- when the item in the creature's primary slot has to be put away first: remember the item and return a new sheathe action that is followed by a clone of this action; otherwise null
// Leaf: ?GetPrecedingAction@CCreatureActionBase@@QBEXAAPAV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00692F30, length 244 bytes.
// Callees: CCreatureActionBase::HasPrecedingAction 0x00692EC0, CBaseIntelligentPointer::GetPItem 0x00A01B50 / constructor 0x00A01B10 / SetPItem 0x00A01B90 / destructor 0x00A01C10,
//          CVectorMap::LowerBound const 0x004365B0 (the expanded PeekTC), CTCCarrying::GetThingInPrimarySlot 0x006A1440, operator new 0x00BFEA1A, Clone (slot 11),
//          CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory 0x0069FFD0.
// The function is const in both PDBs and writes PItemRemoved: the shared header has the member without `mutable`, so the write goes through const_cast.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETCURRENTACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETINTERRUPTIONGROUPID
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SheatheItemToInventory.h"

void CCreatureActionBase::GetPrecedingAction(CCreatureActionBase*& action) const
{
    if (HasPrecedingAction()) {
        const CTCCarrying* ptc_carrying;
        PCreature->PeekTC(TCI_CARRYING, &ptc_carrying);
        const_cast<CCreatureActionBase*>(this)->PItemRemoved = ptc_carrying->GetThingInPrimarySlot();
        action = new CCreatureAction_SheatheItemToInventory(*PCreature, Clone(), GetInterruptionGroupID() + 1);
    } else {
        action = 0;
    }
}
