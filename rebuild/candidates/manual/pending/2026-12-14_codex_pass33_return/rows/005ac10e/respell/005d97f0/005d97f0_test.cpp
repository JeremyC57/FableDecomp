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

int main() {
    vtable[14]=(unsigned)&getSubDef;
    for(unsigned j=0;j<8;++j){thing[j].vtable=item[j].vtable=vtable;thing[j].manager=&manager;thing[j].refs=item[j].refs=1;}
    CDefinitionManager::referenceServices();
    {CCharString c("CInventoryItemDef",-1);assert(c.text);}

    CTCInventoryItem::bind();
    for (unsigned i=0;i<8192;++i) {
        mask=(i*83)^(i>>3);
        long k=(i/17)%10;
        unsigned count=subqueries;
        bool valid=k<8;
        assert(CTCInventoryItem::IsWeapon(k+1)==(valid && (mask&(1u<<k))));
        assert(subqueries==count+valid);
        if (valid) assert(item[k].refs==1 && thing[k].refs==1);
    }
    puts("005d97f0_TEST PASS 8192 cache failures, absent and present game item categories");
}
