#define FABLE_TEST_LINK_SUBJECT
#define TEST_ACTIVE
#define TEST_SELECTION
#define TEST_GROUP
#include <cassert>
#include <cstdio>
#include <cstring>
class CCharString { public: const char* text; CCharString(const char*,long); ~CCharString(); };
inline CCharString::CCharString(const char* s,long n):text(s) { assert(n==-1); }
inline CCharString::~CCharString() {}
template<class T> class CDefPointer {
public:T* p; CDefPointer(T* value=0):p(value){} ~CDefPointer() {}
};
class CDefClassBase {};
class CThingBaseDef {};
class CInventoryItemDef {};
class CDefinitionManager {public:
    CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long) const;
protected:CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long);
public:static void referenceServices() {
    typedef CDefPointer<const CDefClassBase>(CDefinitionManager::*ConstLookup)(long)const;
    typedef CDefPointer<CDefClassBase>(CDefinitionManager::*Lookup)(long);
    ConstLookup a=&CDefinitionManager::GetPDefFromGlobalIndex;
    Lookup b=&CDefinitionManager::GetPDefFromGlobalIndex;
    assert(a && b);
}};
class CGameDefinitionManager:public CDefinitionManager {public:static CGameDefinitionManager& __fastcall Get();};
struct Def { unsigned* vtable; unsigned refs; unsigned unused[5]; CDefinitionManager* manager; long reserved[2],slots,pad[5],*start,*finish,*limit;};
static Def thing[8],item[8];static unsigned vtable[16],lookups,subqueries;
static CGameDefinitionManager manager;static unsigned mask;
inline CGameDefinitionManager& __fastcall CGameDefinitionManager::Get(){return manager;}
inline CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n) const {
    assert(this==&manager);++lookups;if(n<1||n>8)return 0;++thing[n-1].refs;return reinterpret_cast<const CDefClassBase*>(&thing[n-1]);
}
inline CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n){
    assert(this==&manager && n>=11 && n<=18);++item[n-11].refs;return reinterpret_cast<CDefClassBase*>(&item[n-11]);
}
static unsigned* __fastcall getSubDef(Def* t,void*,const CCharString& name) {
    static unsigned index[2];assert(!strcmp(name.text,"CWeaponDef"));long k=t-thing;assert(k>=0&&k<8);++subqueries;
    if (!(mask & (1u<<k)))return 0;index[0]=11+k;return index;
}

class CTCInventoryItem {
    static CDefPointer<const CThingBaseDef> MostRecentThingDef;
    static bool __fastcall CacheDef(long);
public:
    static bool __fastcall IsWeapon(long);
    static void bind() {assert(&CacheDef);}
};
CDefPointer<const CThingBaseDef> CTCInventoryItem::MostRecentThingDef;
inline bool __fastcall CTCInventoryItem::CacheDef(long n){
    if(n<1 || n>8) return false;
    MostRecentThingDef.p=(const CThingBaseDef*)&thing[n-1];return true;
}

#include <cassert>
#include <cstdio>
#include <cstring>
namespace NUISystem { class CComponent; }
static void* receiver;
static long expectedItem,expectedSlot;
static unsigned writes;
namespace NInventory {
class CTCInventoryBase {
protected:
    long GetHighlightedItem() const;
public:
    static void bind() { assert(&CTCInventoryBase::GetHighlightedItem); }
};
}
#ifdef TEST_QUICK
class CTCInventory: public NInventory::CTCInventoryBase {
public:
    void SetHighlightedItemAsQuickAccessItem(long);
    void SetThingAsQuickAccessItem(long,long,bool);
};
inline void CTCInventory::SetThingAsQuickAccessItem(long item,long slot,bool assign) {
    assert(this==receiver && item==expectedItem && slot==expectedSlot && !assign);
    ++writes;
}
#endif
#ifdef TEST_ACTIVE
class CTCInventoryWeapons: public NInventory::CTCInventoryBase {
public:
    void SetHighlightedWeaponAsActiveWeapon();
    void SetThingAsActiveWeapon(long,NUISystem::CComponent*);
    virtual void OnItemSelected(long,bool&);
};
inline void CTCInventoryWeapons::SetThingAsActiveWeapon(long item,NUISystem::CComponent* entry) {
    assert(this==receiver && item==expectedItem && !entry);
    ++writes;
}
#endif
#ifdef TEST_SELECTION
#ifndef TEST_GROUP
static bool qualifies;
static bool* resultFlag;
static unsigned reads;
class CTCInventoryItem {
public:
    static bool __fastcall IsWeapon(long);
};
inline bool __fastcall CTCInventoryItem::IsWeapon(long item) {
    ++reads;
    assert(!*resultFlag && item==expectedItem);
    return qualifies;
}
#endif
#else
#ifndef TEST_GROUP
static unsigned reads;
inline long NInventory::CTCInventoryBase::GetHighlightedItem() const {
    ++reads;
    assert(this==receiver);
    return expectedItem;
}
#else
struct Item {long index;unsigned state[4];};
struct Category {
    unsigned owner[2];
    Item* first;
    Item* last;
    Item* limit;
    unsigned state[4];
    long selected;
    unsigned flags;
};
struct List {
    unsigned status[8];
    Category* begin;
    Category* end;
    Category* limit;
    unsigned state[17];
    long selected;
};
#endif
#endif
static const long values[]={0,1,-1,2,0x7fffffff,(-2147483647L-1),37,-50};
int main() {
    double image[90]={0},backup[90];
    receiver=image;
#ifdef TEST_ACTIVE
    CTCInventoryWeapons* menu=reinterpret_cast<CTCInventoryWeapons*>(image);
    assert(&CTCInventoryWeapons::SetThingAsActiveWeapon);
#endif
#ifdef TEST_QUICK
    CTCInventory* quick=reinterpret_cast<CTCInventory*>(image);
    assert(&CTCInventory::SetThingAsQuickAccessItem);
#endif
#ifdef TEST_SELECTION
#ifdef TEST_GROUP
    vtable[14]=(unsigned)&getSubDef;
    for(unsigned j=0;j<8;++j){thing[j].vtable=item[j].vtable=vtable;thing[j].manager=&manager;thing[j].refs=item[j].refs=1;}
    CDefinitionManager::referenceServices();
    { CCharString text("CInventoryItemDef",-1);assert(text.text); }
    CTCInventoryItem::bind();
#else
    assert(&CTCInventoryItem::IsWeapon);
#endif
#else
#ifdef TEST_GROUP
    Category categories[5]={0};
    Item items[5][6];
    assert(sizeof(Category)==44 && sizeof(Item)==20);
    List* list=reinterpret_cast<List*>(image);
#else
    NInventory::CTCInventoryBase::bind();
#endif
#endif
    for(unsigned i=0;i<8192;++i) {
        expectedItem=values[i%8];
        expectedSlot=values[(i/8)%8];
#ifdef TEST_SELECTION
        bool flag=(i&16)!=0;
#ifdef TEST_GROUP
        mask=(i*83)^(i>>3);
        long k=(i/17)%10;
        expectedItem=k+1;
        bool valid=k<8;
        bool qualifies=valid && (mask&(1u<<k));
        unsigned count=subqueries;
#else
        resultFlag=&flag;
        qualifies=(i&8)!=0;
        reads=0;
#endif
        memcpy(backup,image,sizeof image);
        writes=0;
        menu->CTCInventoryWeapons::OnItemSelected(expectedItem,flag);
        assert(!flag && writes==unsigned(qualifies));
#ifdef TEST_GROUP
        assert(subqueries==count+valid);
        if(valid) assert(item[k].refs==1 && thing[k].refs==1);
#else
        assert(reads==1);
#endif
#else
#ifdef TEST_GROUP
        unsigned count=(i/5)%6;
        list->begin=categories;
        list->end=list->limit=categories+count;
        list->selected=count?i%count:0;
        for(unsigned row=0;row<5;++row) {
            Category& c=categories[row];
            c.first=items[row];
            c.last=c.limit=c.first+6;
            c.selected=long((i/7+2*row)%8)-2;
            for(unsigned col=0;col<6;++col) c.first[col].index=values[(row+col+i)%8];
        }
        Category& active=categories[list->selected];
        expectedItem=count && active.selected>=0?active.first[active.selected].index:0;
#else
        reads=0;
#endif
        memcpy(backup,image,sizeof image);
#ifdef TEST_QUICK
        writes=0;
        quick->SetHighlightedItemAsQuickAccessItem(expectedSlot);
        assert(writes==unsigned(expectedItem!=0));
#endif
#ifdef TEST_ACTIVE
        writes=0;
        menu->SetHighlightedWeaponAsActiveWeapon();
        assert(writes==unsigned(expectedItem>0));
#endif
#ifndef TEST_GROUP
        assert(reads==1);
#endif
#endif
        assert(!memcmp(backup,image,sizeof image));
    }
    puts("005cbcea_GROUP PASS 8192");
}
