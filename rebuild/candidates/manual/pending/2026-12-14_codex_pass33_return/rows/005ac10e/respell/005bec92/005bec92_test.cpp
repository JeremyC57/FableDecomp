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
    static unsigned index[2];assert(!strcmp(name.text,"CObjectAugmentationsDef"));long k=t-thing;assert(k>=0&&k<8);++subqueries;
    if (!(mask & (1u<<k)))return 0;index[0]=11+k;return index;
}

static bool variant;
static long cap;
class CTCInventoryItem {
public:
    static bool __fastcall IsWeapon(long);
    static long __fastcall GetMaxNumberOfItems(long);
};
inline bool __fastcall CTCInventoryItem::IsWeapon(long n){assert(n>=1 && n<=8); return variant;}
inline long __fastcall CTCInventoryItem::GetMaxNumberOfItems(long n){assert(n>=1 && n<=8);return cap;}
template<class T> class CCountedPointer {public:T* data; void* info;void ReleaseData();};
namespace NInventory {
class CPerItemData {public:long *first,*last,*limit;long counters[3];bool persistent;long refs;float weight;};
class CItem {
public:
    long id,quantity;CCountedPointer<CPerItemData> extra;long price;
    void AddItem(long,long,long);
};
}

int main() {
    vtable[14]=(unsigned)&getSubDef;
    for(unsigned j=0;j<8;++j){thing[j].vtable=item[j].vtable=vtable;thing[j].manager=&manager;thing[j].refs=item[j].refs=1;}
    CDefinitionManager::referenceServices();
    {CCharString c("CInventoryItemDef",-1);assert(c.text);}

    assert(&CTCInventoryItem::IsWeapon && &CTCInventoryItem::GetMaxNumberOfItems && &CGameDefinitionManager::Get);
    for (unsigned i=0;i<8192;++i) {
        mask=(i*83)^(i>>3);
        long k=(i/17)%8;
        variant=(i&1)!=0;
        long initial=i%5,price=(i%3)?long((i*11)%181):-1;
        long count=1+(i*19)%67,paid=(7*i)%113;
        cap=initial+1+i%47;
        long accepted=count>cap-initial?cap-initial:count;
        long expected=price==-1?(initial?paid:0):(initial*paid+accepted*price)/(initial+accepted);
        long values[8]={8,6,17,22,3,5,1,11};
        item[k].slots=(i/3)%10;
        item[k].start=values;item[k].finish=values+i%9;item[k].limit=values+8;
        NInventory::CItem slot={initial?k+1:0,initial,{0,0},paid};
        unsigned before=lookups;
        slot.AddItem(k+1,count,price);
        assert(slot.id==k+1 && slot.quantity==initial+accepted && slot.price==expected);
        bool custom=!initial&&variant;
        assert(lookups==before+custom && item[k].refs==1 && thing[k].refs==1);
        assert((slot.extra.data!=0)==custom && (slot.extra.info!=0)==custom);
        if(custom) {
            NInventory::CPerItemData* d=slot.extra.data;
            assert(d->persistent && d->refs==-1 && !d->counters[0] && !d->counters[1] && !d->counters[2]);
            long slots=(mask&(1u<<k))?item[k].slots:0;
            if(slots) assert(d->last-d->first==slots);
            else assert(d->first==d->last);
            for (long j=0;j<slots;++j)assert(d->first[j]==(j<long(i%9)?values[j]:0));
            slot.extra.ReleaseData();
        }
    }
    puts("005bec92_TEST PASS 8192 prices, capacity limits and per-item vector initializations");
}
