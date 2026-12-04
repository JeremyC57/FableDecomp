#define FABLE_RETAIL_WALLMOUNT_PERFORM_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCONTEXTSENSITIVEITEMDEF_SIZE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_CLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWALLMOUNT_ATTACHOBJECT
#define FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM_ADDTOINVENTORY
#define FABLE_RETAIL_CTCINVENTORYITEM_GETBOUGHTPRICE
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT_CHAR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK

#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_UseWallMount.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWallMount.h"
#include "engine/CTCTrophy.h"
#include "engine/CTCInventoryItem.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CContextSensitiveItemDef.h"
#include "engine/CDefinitionManager.h"

#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerGui.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
union Block { unsigned long words[320]; unsigned char bytes[1280]; };
Block action, person, item, target, targeting, wall, carrying, trophy;
unsigned long targetSlots[64];
unsigned targetCalls, pointerReads, mountChecks;
unsigned scenarioId;
struct Entry { int id; void* component; };
Entry personEntries[2], targetEntries[1], itemEntries[1];
void addEntries(Block& entity, Entry* entries, unsigned count) {
    for (unsigned i = 0; i < count; ++i) {
        unsigned id = entries[i].id;
        entity.words[8+id/32] |= 1UL << (id%32);
    }
    entity.words[0x44/4] = reinterpret_cast<unsigned long>(entries);
    entity.words[0x48/4] = reinterpret_cast<unsigned long>(entries + count);
    entity.words[0x4c/4] = entity.words[0x48/4];
}
class TargetProbe {
public:
    CThing* Read() const {
        if (this != reinterpret_cast<const TargetProbe*>(&targeting)) std::abort();
        ++targetCalls;
        return scenarioId == 3 ? 0 : reinterpret_cast<CThing*>(&target);
    }
};
unsigned long targetEntry() {
    CThing* (TargetProbe::*method)() const = &TargetProbe::Read;
    unsigned long entry;
    std::memcpy(&entry, &method, sizeof(entry));
    return entry;
}
}

CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    ++pointerReads;
    if (this == reinterpret_cast<const CBaseIntelligentPointer*>(action.bytes+8))
        return reinterpret_cast<CBaseObject*>(&person);
    if (this != reinterpret_cast<const CBaseIntelligentPointer*>(action.bytes+0xa8)) std::abort();
    return scenarioId == 0 ? 0 : reinterpret_cast<CBaseObject*>(&item);
}
template<class T> bool FABLE_FASTCALL operator!=(const CBaseObject* value, const CIntelligentPointer<T>& handle) {
    return value != handle.GetPItem();
}
template bool FABLE_FASTCALL operator!=<CThing>(const CBaseObject*, const CIntelligentPointer<CThing>&);

CCharString::CCharString(const char*, long) { std::abort(); }
CCharString::~CCharString() { std::abort(); }
bool CTCWallMount::HasObjectAttached() const {
    if (this != reinterpret_cast<const CTCWallMount*>(&wall)) std::abort();
    ++mountChecks;
    return false;
}
CThing* CTCWallMount::GetObjectAttached() { std::abort(); return 0; }
CThing* CTCWallMount::UnattachObject(long*) { std::abort(); return 0; }
bool CTCWallMount::AttachObject(CThing&, long) { std::abort(); return false; }
void CThing::SetInLimbo(bool) { std::abort(); }
const CMainGameComponent& CThing::PeekComponent() const { std::abort(); return *reinterpret_cast<const CMainGameComponent*>(&person); }
ETCInterfaceType CTCInventoryItem::GetInventoryType() const { std::abort(); return (ETCInterfaceType)8; }
long CTCInventoryItem::GetBoughtPrice() const { std::abort(); return 0; }
void CTCInventoryItem::RemoveFromInventory() { std::abort(); }
bool CTCInventoryItem::AddToInventory(NInventory::CTCInventoryBase&,bool,bool,long,bool,bool) { std::abort(); return false; }
bool NInventory::CTCInventoryBase::IsSpaceInInventoryForItem(long) const { std::abort(); return false; }
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long) { std::abort(); return CDefPointer<CDefClassBase>(); }
void CSubtitleRenderer::SetText(const CFontBank&,const CCharString&,unsigned long,float,bool,bool) { std::abort(); }
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass = CCountedPointer<CPlayerGui>();

int main() {
    for (scenarioId = 0; scenarioId < 8; ++scenarioId) {
        std::memset(&action,0,sizeof(action)); std::memset(&item,0,sizeof(item));
        std::memset(&target,0,sizeof(target)); std::memset(&person,0,sizeof(person));
        std::memset(&trophy,0,sizeof(trophy));
        targetCalls = pointerReads = mountChecks = 0;
        #ifdef _MSC_VER
        targetSlots[0x84/4] = targetEntry();
#else
        targetSlots[0x88/4] = targetEntry();
#endif
        targeting.words[0] = reinterpret_cast<unsigned long>(targetSlots);
        if (scenarioId == 1) item.bytes[0x91] = 1;
        personEntries[0].id = 8; personEntries[0].component = &targeting;
        personEntries[1].id = 0x46; personEntries[1].component = &carrying;
        targetEntries[0].id = 0xda; targetEntries[0].component = &wall;
        itemEntries[0].id = 0x39; itemEntries[0].component = &trophy;
        addEntries(person,personEntries,scenarioId == 2 ? 0 : scenarioId == 5 ? 1 : 2);
        addEntries(target,targetEntries,scenarioId == 4 ? 0 : 1);
        addEntries(item,itemEntries,1);
        trophy.bytes[0x48] = scenarioId != 6;
        CCreatureAction_UseWallMount* self = reinterpret_cast<CCreatureAction_UseWallMount*>(&action);
        self->CCreatureAction_UseWallMount::PerformAction();
        if (!pointerReads || targetCalls != unsigned(scenarioId >= 3) ||
            mountChecks != (scenarioId == 7 ? 2U : 0U)) return 1;
    }
    std::puts("00848020_TEST PASS 8 native wall-mount action paths");
    return 0;
}
