#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_SHIELD_CTOR_PASS29
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
// Leaf: ?IsExpressionAvailable@CThingPlayerCreature@@QBE_NABVCCharString@@@Z
// Flags: /O2 /Oy /W3
// Retain the const component map lookup at 004365B0, shared with PeekTC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_EXPRESSIONS
#define FABLE_RETAIL_CEXPRESSIONDEF_DEFINDEX
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORY
#include "stlport/fable_containers.h"
#include "engine/fable_nscript_forward.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CExpressionDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefString.h"
#include "engine/CTCInventory.h"


namespace {
template<class T> union Storage {
    double alignment;
    unsigned char data[sizeof(T)];
    T& get() { return *reinterpret_cast<T*>(data); }
};
Storage<CThingPlayerCreature> player;
Storage<CGameDefinitionManager> manager;
Storage<CExpressionDef> expression;
Storage<CTCInventory> inventory;
Storage<CCharString> names[4];
const CCharString* expected;
long quantity, index;
unsigned requests, lookups, releases, queries;
bool available;
void FABLE_FASTCALL destroy(CExpressionDef* p, void*) {
    assert(p==&expression.get());
    ++releases;
}
void* virtuals[2];
void write(void* base, int offset, long value) {
    memcpy(static_cast<unsigned char*>(base)+offset,&value,sizeof(value));
}
}
inline const CGameDefinitionManager& CThing::PeekDefinitionManager() const {
    assert(this==&player.get());
    ++requests;
    return manager.get();
}
inline CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromInstantiationName(const CCharString& name) const {
    assert(this==&manager.get() && &name==expected);
    ++lookups;
    if (available) return CDefPointer<const CDefClassBase>(&expression.get());
    return CDefPointer<const CDefClassBase>();
}
inline long NInventory::CTCInventoryBase::GetNumberOfItemsOfTypeInInventory(long id) const {
    assert(this==&inventory.get() && id==index);
    ++queries;
    return quantity;
}
typedef CDefPointer<const CDefClassBase> (CDefinitionManager::*Lookup)(const CCharString&) const;
Lookup ObserveLookup() { return &CDefinitionManager::GetPDefFromInstantiationName; }
typedef long (NInventory::CTCInventoryBase::*Query)(long) const;
Query ObserveQuery() { return &NInventory::CTCInventoryBase::GetNumberOfItemsOfTypeInInventory; }
typedef const CGameDefinitionManager& (CThing::*Manager)() const;
Manager ObserveManager() { return &CThing::PeekDefinitionManager; }
int main() {
    typedef CVectorMap<ETCInterfaceType,CTCBase*>::value_type Entry;
    Entry entries[4];
    virtuals[1]=reinterpret_cast<void*>(destroy);
    void** vptr=virtuals;
    memcpy(expression.data,&vptr,sizeof(vptr));
    for (unsigned i=0;i<8192;++i) {
        available=(i&1)!=0;
        bool present=(i&2)!=0;
        unsigned slot=(i>>2)&3;
        for (unsigned k=0;k<4;++k) {
            entries[k].first=ETCInterfaceType(17+k-slot);
            entries[k].second=k==slot ? &inventory.get() : 0;
        }
        Entry* map[3]={entries,entries+4,entries+4};
        memcpy(player.data+0x44,map,sizeof(map));
        write(player.data,0x20,present ? 1L<<17 : 0);
        long refs=1+(i>>4)%3;
        write(expression.data,4,refs);
        index=long(i)*23-3000;
        write(expression.data,0x70,index);
        quantity=long((i>>6)%5)-2;
        expected=&names[i%4].get();
        requests=lookups=queries=releases=0;
        assert(player.get().IsExpressionAvailable(*expected)==(available && present && quantity>0));
        assert(requests==1 && lookups==1 && queries==unsigned(available && present));
        assert(releases==unsigned(available && refs==1));
        long left;
        memcpy(&left,expression.data+4,sizeof(left));
        assert(left==refs-long(available));
    }
    puts("006ac390_TEST PASS 8192 expression, inventory and release cases");
    return 0;
}
