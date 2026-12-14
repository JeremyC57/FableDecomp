#define FABLE_TEST_LINK_SUBJECT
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
class CTCInventoryItem {
    static long MostRecentDefIndexCached;
    static CDefPointer<const CThingBaseDef> MostRecentThingDef;
    static CDefPointer<const CInventoryItemDef> MostRecentInventoryItemDef;
    static bool __fastcall CacheDef(long);
public:
    static bool run(long n) { return CacheDef(n); }
    static bool state(long n,void* thing,void* item) {return n==MostRecentDefIndexCached && thing==MostRecentThingDef.p && item==MostRecentInventoryItemDef.p;}
};
long CTCInventoryItem::MostRecentDefIndexCached=0;
CDefPointer<const CThingBaseDef> CTCInventoryItem::MostRecentThingDef;
CDefPointer<const CInventoryItemDef> CTCInventoryItem::MostRecentInventoryItemDef;
struct Def { unsigned* vtable; unsigned refs; unsigned unused[5]; CDefinitionManager* manager;};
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
int main() {
    vtable[14]=(unsigned)&getSubDef;
    for(unsigned j=0;j<8;++j){thing[j].vtable=item[j].vtable=vtable;thing[j].manager=&manager;thing[j].refs=item[j].refs=1;}
    CDefinitionManager::referenceServices();assert(&CGameDefinitionManager::Get);
    // Exercise both inline string services in the independent fixture object.
    {CCharString c("CInventoryItemDef",-1);assert(c.text);}
    long cached=0;
    for(unsigned i=0;i<8192;++i) {
        mask=(i*137u)^(i>>3);long n=(i%5 && cached && i%3==0)?cached:long((i*11u+i/53)%12)-1;
        unsigned prevLookups=lookups,prevSubqueries=subqueries;bool hit=n>0&&n==cached;
        bool has=n>=1&&n<=8;bool ok=hit||(has && (mask&(1u<<(n-1))));
        assert(CTCInventoryItem::run(n)==ok);
        if(hit){assert(prevLookups==lookups && prevSubqueries==subqueries);}
        if(ok)cached=n;
        assert(CTCInventoryItem::state(cached,cached?thing+cached-1:0,cached?item+cached-1:0));
        for(unsigned j=0;j<8;++j){assert(thing[j].refs==1u+(cached==long(j+1)));assert(item[j].refs==1u+(cached==long(j+1)));}
    }
    puts("005d94b0_TEST PASS 8192 cache hits, misses and definition reference transitions");
}
