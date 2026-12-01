// CCreatureAction_OpenChest::PerformAction() -- when the chest thing is alive: open its CTCChest component, tell the creature's interface-8 component (virtual slot 34) to stop with 0, and queue a CEventOpenedChest(chest) on the creature's entity-events component
// Leaf: ?PerformAction@CCreatureAction_OpenChest@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008448E0, length 332 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PChest +0xa8, PCreature +8), CVectorMap::LowerBound @ 0x0040F020 (inlined
// `p = 0; if (HasTC) p = GetTC` lookups: 0x3C = CTCChest, bit 28 of +0x24; 8, bit 8 of +0x20 (`test ch,1`); 0x42 = CTCEntityEvents, bit 2
// of +0x28), CTCChest::Open @ 0x00750540, the interface-8 component's virtual slot 34 (+0x88, one argument), operator new @ 0x00BFEA1A
// (0x10-byte event), CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 and SetPItem @ 0x00A01B90 (the event's inline
// CIntelligentPointer<CThing> member, vtable 0x01238C6C), CTCEntityEvents::AddEvent(NEntityEvents::CEventBase*) @ 0x008113C0.
// Vtable: NEntityEvents::CEventOpenedChest 0x01274258 (RTTI).
// Shape: IS_THING_ALIVE on PChest; every component is a zero-preloaded `if (HasTC) GetTC` (the three `xor reg,reg`); the `new` null
// test selects 0 for AddEvent and the two AddEvent calls are not merged (the landed CCreatureAction_ShowItemToThing 0x00845270 shape).
// NF566 (2026-12-01; NF554-1 slot-named row, bin hdr_new_slot): onto engine/CCreatureAction_OpenChest.h (FABLE_RETAIL_CCREATUREACTION_OPENCHEST:
//   slot 3 public virtual, PChest +0xa8) over the retail CCreatureActionBase (FULL_MEMBERS: PCreature +0x08), engine/CThing.h /
//   engine/CThingCreatureBase.h. Ego_r.pdb 0x0051F540 / FableWin.pdb ?PerformAction@CCreatureAction_OpenChest@@UAEXXZ. Slot reading
//   (NF563-2): Ego_r vftable 0x0108311C slot 3 is the same name; retail slots 2 (0x00692DB0 EditUpdate) and 4 (0x00842B60 FinishAction) are
//   agree_pdb. Second check (NF542-2): Ego_r's twin calls Open, the slot-34 virtual, operator new, the intelligent-pointer ctor / SetPItem and
//   AddEvent (twice) at the same points. The event classes keep HEAD's row-local models (no engine header). Was the row-local
//   ?PerformAction@CCreatureAction_OpenChest@@QAEXXZ.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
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
#define FABLE_RETAIL_CCREATUREACTION_OPENCHEST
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
#include "engine/CCreatureAction_OpenChest.h"
struct CIntelligentThingPointer : CBaseIntelligentPointer {   // vtable 0x01238C6C
    FABLE_FORCEINLINE CIntelligentThingPointer(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
};
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!((CThing*)p.GetPItem())->IsDead())
            return true;
    }
    return false;
}
class CTCChest { public:
    void Open();                                // 0x00750540
};
struct CTCInterface8 {                          // the creature's interface-8 component
#define VF(n) virtual void v##n();
#define VF10(p) VF(p##0) VF(p##1) VF(p##2) VF(p##3) VF(p##4) VF(p##5) VF(p##6) VF(p##7) VF(p##8) VF(p##9)
    VF10(0) VF10(1) VF10(2) VF(30) VF(31) VF(32) VF(33)
    virtual void Stop(long mode);               // slot 34 (+0x88)
};
namespace NEntityEvents {
class __declspec(novtable) CEventBase { public:
    virtual void v00();
    long m_data;                                // +0x04
    CEventBase() : m_data(0) {}
};
}
namespace NEntityEvents {
struct CEventOpenedChest : NEntityEvents::CEventBase {         // 0x10 bytes, vtable 0x01274258
    CIntelligentThingPointer Chest;             // +0x08
    CEventOpenedChest(CThing* chest) : Chest(chest) {}
};
}
class CTCEntityEvents { public:
    void AddEvent(NEntityEvents::CEventBase* event);           // 0x008113C0
};
void CCreatureAction_OpenChest::PerformAction()
{
    if (IS_THING_ALIVE(PChest)) {
        CTCChest* chest = 0;
        {
            CThing* chestThing = ((CThing*)PChest.GetPItem());
            if (chestThing->HasTC(TCI_CONTAINER))
                chest = ((CTCChest*)&chestThing->GetTC(TCI_CONTAINER));
        }
        chest->Open();
        CTCInterface8* movement = 0;
        {
            CThing* creature = ((CThing*)PCreature.GetPItem());
            if (creature->HasTC(TCI_TARGETING))
                movement = ((CTCInterface8*)&creature->GetTC(TCI_TARGETING));
        }
        movement->Stop(0);
        CTCEntityEvents* events = 0;
        {
            CThing* creature = ((CThing*)PCreature.GetPItem());
            if (creature->HasTC(TCI_ENTITY_EVENTS))
                events = ((CTCEntityEvents*)&creature->GetTC(TCI_ENTITY_EVENTS));
        }
        events->AddEvent(new NEntityEvents::CEventOpenedChest(((CThing*)PChest.GetPItem())));
    }
}