#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
class CCharString { public: const char* text; CCharString(const char*,long); ~CCharString(); };
inline CCharString::CCharString(const char* s,long n):text(s) { assert(n==-1); }
inline CCharString::~CCharString() {}
template<class T> class CDefPointer {
public:T* p; CDefPointer(T* value=0):p(value){} ~CDefPointer();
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
    static unsigned index[2];assert(!strcmp(name.text,"CInventoryItemDef"));long k=t-thing;assert(k>=0&&k<8);++subqueries;
    if (!(mask & (1u<<k)))return 0;index[0]=11+k;return index;
}

struct World { unsigned unused[4]; CGameDefinitionManager* definitions; };
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;
public:
    unsigned unused[9]; World* world;
};
static CMainGameComponent component;
CMainGameComponent* CMainGameComponent::PMainGameComponent=&component;
namespace NInventory {
class CItem {
    CDefPointer<const CInventoryItemDef> GetInventoryItemDef() const;
public:
    long id,quantity; void* data; void* counter; long price;
    const CInventoryItemDef* selected() const {return GetInventoryItemDef().p;}
};
}

int main() {
    vtable[14]=(unsigned)&getSubDef;
    for(unsigned j=0;j<8;++j){thing[j].vtable=item[j].vtable=vtable;thing[j].manager=&manager;thing[j].refs=item[j].refs=1;}
    CDefinitionManager::referenceServices();
    {CCharString c("CInventoryItemDef",-1);assert(c.text);}

    World world;
    world.definitions=&manager;
    component.world=&world;
    for (unsigned i=0;i<8192;++i) {
        mask=(i*83)^(i>>3);
        unsigned k=(i/17)%8;
        NInventory::CItem slot={long(1+k),long(i%4)-1,0,0,100};
        unsigned before=lookups,count=subqueries;
        bool active=slot.quantity>0, present=active && (mask&(1u<<k));
        const CInventoryItemDef* value=slot.selected();
        assert((const void*)value==(present?item+k:0));
        assert(lookups==before+active && subqueries==count+active);
        assert(thing[k].refs==1 && item[k].refs==1);
    }
    puts("005bd82e_TEST PASS 8192 empty, unavailable and resolved inventory slots");
}
