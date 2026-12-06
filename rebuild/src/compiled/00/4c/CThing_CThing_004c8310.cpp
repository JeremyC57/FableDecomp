// CThing::~CThing() -- thing destructor: drop the thing count, purge this thing's entries from CThing::TCsToBeRemoved, delete every component
//   (clearing its presence bit), empty the component map and unregister from the current thing manager; then the members' and CClass /
//   CBaseObject's destruction
// Leaf: ??1CThing@@MAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C8310, 412 bytes (the bitset range-error block at 0x004C849A ends it); vtable store 0x01239ABC.
// Name: Ego_r.pdb `??1CThing@@MAE@XZ` (protected virtual) + FableWin.pdb; locals from Ego_d.pdb (egod_locals.py): `remove_tc_it` (its own
//   scope) and `n` (long, compared against the unsigned size(): `jbe` / `jb`).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 and ~CBaseIntelligentPointer 0x00A01C10 (list erase), free 0x00BFEA14, the
//   component's slots 21 GetInterfaceType and 0 (scalar deleting destructor), CClass::Unregister 0x00A37160 on CThing::PCurrentThingManager
//   0x013B8A1C, ~CCharString 0x0099EAE0 (x3), CBaseObject::~CBaseObject 0x0099A430 (tail jump), puts / abort (STLport's
//   __stl_throw_out_of_range("bitset") from the inline bitset::reset).
// Data: CThing::TCsToBeRemoved 0x013B8A24 (q11218 spelling); the live thing count CThing::NoThings 0x013B8A20 (Ego_d.pdb
//   ?NoThings@CThing@@2JA, one PDB set; agent BEH19 rsC respell of the stand-in g_thingCount, with the ctor 0x004C9030).
// Port (NF92, q11218 binder): was a local model of STLport (list / vector / bitset), CTCBase, CVectorMap, CCharString, CDefPointer, CClass
//   and a 30-member CThing binding 0x013B8A24 under its own type; now on the shared headers with NF92 opt-ins FABLE_RETAIL_CTHING_DTOR
//   (engine/CThing.h, the destructor's declaration) and FABLE_RETAIL_STLP_BITSET_RESET (stlport/fable_containers.h, reset inline).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_NOTHINGS
#define FABLE_RETAIL_CTHING_TCSTOBEREMOVED
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BITSET_RESET
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingManager.h"
// Agent BEH24 (2026-12-06, the 0x004C9030 unit; landing beh23_rsN ruling 3, the ??_GCThing census): this TU stores the CThing vptr, so it emits
//   ??_7CThing and a ??_GCThing. Without CThing::operator delete in reach that copy called the global ??3@YAXPAX@Z (symeq: not retail's
//   0x004CD3E0, which calls the MSVCR71 operator delete[] import in place). Thing.cpp defines operator delete 0x004C73B0 before both the
//   destructor and the constructor, so the operator delete row is included here as in the ctor row 0x004C9030 (option S; optimize reset
//   after it): the copy is now identical to 0x004C9030's / 0x004CD3E0's, and the destructor's own bytes are unchanged.
#include "../src/compiled/00/4c/global_operatornew_004c73b0.cpp"
#pragma optimize("", on)

CThing::~CThing()
{
    --NoThings;
    AddingTCsPermitted = false;
    {
        std::list<std::pair<CIntelligentPointer<CThing>, CTCBase*> >::iterator remove_tc_it = TCsToBeRemoved.begin();
        while (remove_tc_it != TCsToBeRemoved.end()) {
            if (remove_tc_it->first.GetPItem() == this)
                remove_tc_it = TCsToBeRemoved.erase(remove_tc_it);
            else
                ++remove_tc_it;
        }
    }
    for (long n = 0; n < Components.size(); ++n) {
        UsingComponents.reset(Components[n].second->GetInterfaceType());
        delete Components[n].second;
        Components[n].second = 0;
    }
    AddingTCsPermitted = true;
    Components.clear();
    Unregister(*GetPCurrentThingManager());
}
