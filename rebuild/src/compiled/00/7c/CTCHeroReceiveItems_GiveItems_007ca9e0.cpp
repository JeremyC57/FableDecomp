// CTCHeroReceiveItems::GiveItems(const vector<pair<long, CCharString> >& items, CThing& container, bool sendMessage) -- create each positive-def item at the hero, put it in limbo and queue it for display, then remember the container and start the display at its position
// Leaf: ?GiveItems@CTCHeroReceiveItems@@QAEXABV?$vector@U?$pair@JVCCharString@@@std@@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@AAVCThing@@_N@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CA9E0, 334 bytes (+ int3 padding), `ret 0Ch`, `and esp,-8` frame.
//   Ego_r.pdb: `?GiveItems@CTCHeroReceiveItems@@QAEXABV?$vector@U?$pair@JVCCharString@@@std@@...@std@@AAVCThing@@_N@Z`.
// Callees: CThing::GetPos @ 0x004C73D0, CThingObject::Create(long, const C3DVector&, long, const CRightHandedSet*,
//   unsigned long, const CCharString&) @ 0x00703210 (static __fastcall), CThing::SetInLimbo(bool) @ 0x004C8CF0, the item
//   list's out-of-line insert(iterator, const value_type&) @ 0x007CBBC0 (manifest "Inventory_AddItemNode"), the
//   CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor @ 0x00A01B10 / 0x00A01B50 / 0x00A01B90 / 0x00A01C10
//   (CIntelligentPointer<CThingObject> vtable 0x0125A858, CIntelligentPointer<CThing> 0x01238C6C),
//   CTCHeroReceiveItems::PrepareToShowItems @ 0x007CA670.
// Shape: Create's stack arguments are pushed before the GetPos call that feeds edx; the queued element is
//   `push_back(value_type(CIntelligentPointer<CThingObject>(item), false))` (temporary pointer, pair built by the
//   pointer's copy ctor, inline push_back = insert(end(), x) with the iterator built in its argument slot -- the
//   iterator needs a user copy ctor for that `push ecx ; mov eax,esp ; mov [eax],edx` shape); the
//   container is stored by assigning a CIntelligentPointer<CThing> temporary.
// Layout: retail CTCHeroReceiveItems as the landed ctor 0x007CA830 (Items +0x0c, SendMessage +0x28, PContainer +0x29;
//   the intelligent-pointer class is 1-aligned); retail CThing dead bit +0x91.
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#include <stddef.h>
class CThing;
class CThingObject;
class CBaseObject;
class CRightHandedSet;

#include "engine/C3DVector.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"

class CThingObject : public CThing {
public:
    static CThingObject* __fastcall Create(long defIndex, const C3DVector& position, long player,
                                           const CRightHandedSet* orientation, unsigned long uid,
                                           const CCharString& scriptName);   // 0x00703210
};

class CTCBase { public:
    virtual void v00();
    CThing* ParentThing;                                // +0x04
    bool ToBeRemoved;                                   // +0x08
    bool IsInGlobalUpdateTCs;                           // +0x09
};
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
typedef std::pair<CIntelligentPointer<CThingObject>, bool> SItemEntry;
#pragma pack(pop)

typedef std::list<SItemEntry, std::allocator<SItemEntry> > CItemList;
typedef std::pair<long, CCharString> SGiveItem;          // DefIndex, ScriptName
typedef std::vector<SGiveItem, std::allocator<SGiveItem> > CGiveItemVector;

class CTCHeroReceiveItems : public CTCBase { public:
    CItemList Items;                                    // +0x0c
    unsigned char PickedUpItems[0xc];                   // +0x10 STLport vector<long>
    CIntelligentPointer<CThingObject> PCurrentItem;     // +0x1c
    bool PersistCurrentItem;                            // +0x24
    bool ReceivingItems;                                // +0x25
    bool DisplayingItems;                               // +0x26
    bool ForceClear;                                    // +0x27
    bool SendMessage;                                   // +0x28
    CIntelligentPointer<CThing> PContainer;             // +0x29
private:
    void PrepareToShowItems(const C3DVector& position); // 0x007CA670
public:
    void GiveItems(const CGiveItemVector& items, CThing& container, bool sendMessage);
};

void CTCHeroReceiveItems::GiveItems(const CGiveItemVector& items, CThing& container, bool sendMessage)
{
    for (unsigned int i = 0; i < items.size(); ++i) {
        if (items[i].first > 0) {
            CThingObject* item = CThingObject::Create(items[i].first, ParentThing->GetPos(), 5, 0, 0,
                                                      items[i].second);
            if (item && !item->IsDead()) {
                item->SetInLimbo(true);
                Items.push_back(SItemEntry(CIntelligentPointer<CThingObject>(item), false));
            }
        }
    }
    SendMessage = sendMessage;
    PContainer = CIntelligentPointer<CThing>(&container);
    PrepareToShowItems(((CThing*)PContainer.GetPItem())->GetPos());
}
