#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_CTCCARRYING_SLOTACCESS
#define FABLE_RETAIL_CTCCARRYING_REMOVEALLPRIMARY
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_SHIELD_CTOR_PASS29
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"
#include "engine/CCarrySlotDef.h"
#include "engine/CGameDefinitionManager.h"
#include <cstdio>
#include <cstring>

namespace {
template <class T> union Storage { long alignment; unsigned char bytes[sizeof(T)]; };
typedef std::pair<long,CIntelligentPointer<CThing> > SlotEntry;
Storage<CCarrySlotDef> definitions[8];
Storage<CThing> things[3];
Storage<CGameDefinitionManager> manager;
Storage<CTCCarrying> carryingStorage;
int releases;
int fetches;
long fetchedIndex;
bool removeFlag;
void* definitionCallbacks[2];

void __fastcall DeleteDefinition(CIVCountedPointeeBase*, void*) { ++releases; }

CCarrySlotDef& Definition(unsigned int i)
{
    return *reinterpret_cast<CCarrySlotDef*>(definitions[i].bytes);
}

CThing& Thing(unsigned int i)
{
    return *reinterpret_cast<CThing*>(things[i].bytes);
}

CTCCarrying& Prepare()
{
    definitionCallbacks[1] = reinterpret_cast<void*>(&DeleteDefinition);
    for (unsigned int i = 0; i < 8; ++i) {
        std::memset(definitions[i].bytes, 0, sizeof(definitions[i].bytes));
        *reinterpret_cast<void***>(definitions[i].bytes) = definitionCallbacks;
        Definition(i).IVRefCount = 1;
    }
    Definition(2).PrimarySlot = true;
    Definition(5).PrimarySlot = true;
    Definition(6).PrimarySlot = true;
    std::memset(carryingStorage.bytes, 0, sizeof(carryingStorage.bytes));
    CTCCarrying& carrying = *reinterpret_cast<CTCCarrying*>(carryingStorage.bytes);
    carrying.CarrySlots.push_back(SlotEntry(1, CIntelligentPointer<CThing>(&Thing(0))));
    carrying.CarrySlots.push_back(SlotEntry(2, CIntelligentPointer<CThing>(&Thing(1))));
    carrying.CarrySlots.push_back(SlotEntry(5, CIntelligentPointer<CThing>(0)));
    carrying.CarrySlots.push_back(SlotEntry(6, CIntelligentPointer<CThing>(&Thing(2))));
    releases = fetches = 0;
    fetchedIndex = -1;
    return carrying;
}
}

CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = reinterpret_cast<CBaseObjectPointer*>(item); }
CGameDefinitionManager& __fastcall CGameDefinitionManager::Get()
{
    return *reinterpret_cast<CGameDefinitionManager*>(manager.bytes);
}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const
{
    ++fetches;
    fetchedIndex = index;
    if (index <= 0 || index >= 8)
        return CDefPointer<const CDefClassBase>();
    CCarrySlotDef& def = Definition(index);
    def.AddRef();
    return CDefPointer<const CDefClassBase>(&def);
}
CThing* CTCCarrying::RemoveThingInCarrySlot(long slot, bool immediately)
{
    removeFlag = immediately;
    for (SlotEntry* i = CarrySlots.begin(); i != CarrySlots.end(); ++i) {
        if (i->first == slot) {
            CThing* old = i->second.Get();
            i->second.Set(0);
            return old;
        }
    }
    return 0;
}

int main()
{
    CTCCarrying& carrying = Prepare();
    if (carrying.IsCarriedThingInPrimarySlot(Thing(0)) || fetches != 1 || fetchedIndex != 1)
        return 1;
    if (!carrying.IsCarriedThingInPrimarySlot(Thing(1)) || fetches != 2 || fetchedIndex != 2)
        return 2;
    if (!carrying.IsCarriedThingInPrimarySlot(Thing(2)) || fetches != 3 || fetchedIndex != 6)
        return 3;
    Storage<CThing> missing;
    if (carrying.IsCarriedThingInPrimarySlot(*reinterpret_cast<CThing*>(missing.bytes)) || fetches != 3 || releases)
        return 4;
    carrying.CarrySlots.clear();
    std::puts("006a1490_TEST PASS");
    return 0;
}
