#ifdef FABLE_TEST_WITH_INVENTORY_OWNERS
#include "compatibility/inventory_fixture.inc"
#else
#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_SHIELD_CTOR_PASS29
#define FABLE_TEST_DECLARATIONS_0059FC17
#define FABLE_RETAIL_TEST_ACCESS_0059FC17
#include "0059fc17.cpp"
struct Fixture0059fc17 { static bool invoke(void* object,long index) {return static_cast<CTCInventoryTrade*>(object)->AlreadyHaveSpecial(index);} };


#pragma optimize("", off)
long CCharString::NoStrings=0;
const char CCharString::NullChar=0;

// This fixture creates flat 32-bit engine objects using the donor layouts.
// Test service entry points have the VC7.1 argument and result-buffer ABI.
namespace fixture {
struct Object { unsigned long words[48]; };
struct Entry { int key; Object* component; };
struct Modifier { long index; bool rendered; };
template<class T> struct Vector { T* first; T* last; T* capacity; };
struct StringBlock { const char* data; unsigned length, capacity, refs; };

Object trade, thing, hero, morph, mods, hair, card, worn[2], base, title, manager;
Entry components[3];
Modifier hairstyles[3];
Vector<Modifier> categories[3];
StringBlock names[]={{"red",3,4,1},{"red",3,4,1},{"tan",3,4,1},{"blue",4,5,1}};
void* table[15];
long subdef[2]={71,0};
unsigned wornCount, mask;
long index;
bool useHair, useTattoo, isPermanentArea, useBase, useSubdef;

template<class T> T& field(Object& o, unsigned offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&o)+offset);
}
Object** acquire(Object** out,Object* value) {
    if (value) ++value->words[1];
    *out=value;
    return out;
}
extern "C" Object** __fastcall hairLookup(Object** out,long id) {
    assert(id==index);
    return acquire(out,useHair ? &hair : 0);
}
extern "C" Object** __fastcall tattooLookup(Object** out,long id) {
    assert(id==index);
    return acquire(out,useTattoo ? &card : 0);
}
extern "C" void __fastcall tattooList(Object* self,void*,Vector<Object*>* out) {
    assert(self==&morph && !out->first && !out->last);
    if (!wornCount) return;
    out->first=static_cast<Object**>(malloc(wornCount*sizeof(Object*)));
    assert(out->first);
    out->last=out->capacity=out->first+wornCount;
    for (unsigned i=0;i<wornCount;++i) acquire(out->first+i,worn+i);
}
extern "C" long __fastcall permanentArea(Object* self,void*) {
    assert(self==&morph && wornCount==1);
    return isPermanentArea;
}
extern "C" Object* __fastcall definitionManager(Object* self,void*) {
    assert(self==&trade);
    return &manager;
}
extern "C" Object** __fastcall lookupBase(Object* self,void*,Object** out,long id) {
    assert(self==&manager && id==index && id>0);
    return acquire(out,useBase ? &base : 0);
}
extern "C" Object** __fastcall lookupTitle(Object* self,void*,Object** out,long id) {
    assert(self==&manager && id==71 && useSubdef);
    return acquire(out,&title);
}
extern "C" long* __fastcall subdefInfo(Object* self,void*,const CCharString& type) {
    assert(self==&base && strcmp(type.GetAsCharArray(),"CHeroTitleDef")==0);
    return useSubdef ? subdef : 0;
}

unsigned dice=3127;
unsigned draw(unsigned size) {
    dice=dice*1664525ul+1013904223ul;
    return (dice>>8)%size;
}
void component(int bit,int id,Object& obj,unsigned& count) {
    if (mask&(1<<bit)) {
        thing.words[8+id/32]|=1ul<<(id%32);
        components[count].key=id;
        components[count++].component=&obj;
    }
}
void tattoo(Object& obj) {
    obj.words[1]=1;
    field<long>(obj,0x34)=long(draw(4))-1;
    field<bool>(obj,0x3c)=draw(5)==0;
    field<bool>(obj,0x3d)=draw(2)!=0;
    obj.words[0x40/4]=1<<draw(4);
    obj.words[0x48/4]=draw(4);
    int name=draw(5);
    field<StringBlock*>(obj,0x4c)=name<4 ? names+name : 0;
}
bool overlaps(const Object& a,const Object& b) {
    unsigned common=a.words[16]&b.words[16], x=a.words[18], y=b.words[18];
    return common && (common!=8 || !x || !y || (x&y));
}
bool ownTattoo(Object& existing) {
    if (existing.words[13]!=card.words[13])
        return field<bool>(existing,0x3d) && overlaps(existing,card);
    if (field<long>(card,0x34)!=-1) return true;
    StringBlock* x=field<StringBlock*>(existing,0x4c);
    StringBlock* y=field<StringBlock*>(card,0x4c);
    return x&&y ? strcmp(x->data,y->data)==0 : x==y;
}
void check(unsigned iteration) {
    mask=draw(8); useHair=draw(2)!=0; useTattoo=draw(2)!=0;
    index=long(draw(6))-1; useBase=draw(2)!=0; useSubdef=draw(2)!=0;
    isPermanentArea=draw(2)!=0; wornCount=draw(3);
    // The original reads the out-pointer after ignoring GetTC's return in both
    // paths. Build the required owner components when those queries can run.
    if (useTattoo) mask|=1;
    if (index>0 && useBase && useSubdef) mask|=2;
    memset(&thing,0,sizeof(thing)); unsigned count=0;
    component(0,3,morph,count); component(1,41,hero,count); component(2,94,mods,count);
    Vector<Entry>& map=field<Vector<Entry> >(thing,0x44);
    map.first=components; map.last=map.capacity=components+count;
    field<Object*>(trade,4)=&thing;
    hair.words[1]=base.words[1]=title.words[1]=1;
    field<void**>(base,0)=table; field<Object*>(base,0x1c)=&manager;
    field<long>(hero,0x14)=draw(3) ? 17 : index;
    field<long>(hair,0x28)=long(draw(4));
    Vector<Vector<Modifier> >& slots=field<Vector<Vector<Modifier> > >(mods,0x30);
    slots.first=categories; slots.last=slots.capacity=categories+3;
    unsigned hairCount=draw(4);
    categories[0].first=hairstyles; categories[0].last=categories[0].capacity=hairstyles+hairCount;
    bool haveHair=false;
    for (unsigned k=0;k<hairCount;++k) {
        hairstyles[k].index=long(draw(4));
        if (hairstyles[k].index==field<long>(hair,0x28)) haveHair=true;
    }
    tattoo(card); tattoo(worn[0]); tattoo(worn[1]);
    bool want=useHair && (mask&4) && haveHair;
    if (!want) {
        bool titleMatch=index>0 && useBase && useSubdef && (mask&2) && field<long>(hero,0x14)==index;
        if (useTattoo && (mask&1)) {
            bool removes=field<bool>(card,0x3c);
            if (!wornCount || removes)
                want=removes && (!wornCount || (wornCount==1 && isPermanentArea));
            else {
                want=titleMatch;
                for (unsigned i=0;i<wornCount;++i) want=ownTattoo(worn[i])||want;
            }
        } else want=titleMatch;
    }
    bool got=Fixture0059fc17::invoke(&trade,index);
    if (got!=want) { printf("scenario %u expects %d got %d\n",iteration,want,got); abort(); }
    assert(hair.words[1]==1 && card.words[1]==1 && base.words[1]==1 && title.words[1]==1);
    assert(worn[0].words[1]==1 && worn[1].words[1]==1);
}
}
static void validateFixtureServices();
int main() {
    validateFixtureServices();
    fixture::table[14]=(void*)&fixture::subdefInfo;
    for (unsigned i=0;i<32768;++i) fixture::check(i);
    puts("32768 inventory scenarios");
    puts("0059fc17_TEST PASS");
}

// Typed out-of-line services used by the optimized subject.
template<class T> static CDefPointer<T> handleFor(fixture::Object* storage) {
    if(storage) ++storage->words[1];
    return CDefPointer<T>(reinterpret_cast<T*>(storage));
}
inline CDefPointer<const CHairCardDef> FABLE_FASTCALL CTCInventoryItem::GetHairCardDef(long id){
    assert(id==fixture::index);return handleFor<const CHairCardDef>(fixture::useHair?&fixture::hair:0);
}
inline CDefPointer<const CTattooDef> FABLE_FASTCALL CTCInventoryItem::GetTattooCardDef(long id){
    assert(id==fixture::index);return handleFor<const CTattooDef>(fixture::useTattoo?&fixture::card:0);
}
bool CTCHeroAttachableAppearanceModifiers::IsWearingAppearanceModifier(long index,EHeroAttachableAppearanceModifierType type)const{
    assert(this==reinterpret_cast<CTCHeroAttachableAppearanceModifiers*>(&fixture::mods)&&type==APPEARANCE_HAIR);
    for(fixture::Modifier* p=fixture::categories[0].first;p!=fixture::categories[0].last;++p)
        if(p->index==index)return true;
    return false;
}
inline void CTCHeroMorph::GetTattoos(std::vector<CDefPointer<const CTattooDef> >& tattoos)const {
    fixture::tattooList(reinterpret_cast<fixture::Object*>(const_cast<CTCHeroMorph*>(this)),0,
        reinterpret_cast<fixture::Vector<fixture::Object*>*>(&tattoos));
}
inline long CTCHeroMorph::HasAPermanentTattooCoveringArea()const{
    return fixture::permanentArea(reinterpret_cast<fixture::Object*>(const_cast<CTCHeroMorph*>(this)),0);
}
inline const CGameDefinitionManager& CTCBase::GetDefinitionManager()const{
    assert(this==reinterpret_cast<CTCBase*>(&fixture::trade));return *reinterpret_cast<CGameDefinitionManager*>(&fixture::manager);
}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long id)const{
    assert(this==reinterpret_cast<CDefinitionManager*>(&fixture::manager)&&id==fixture::index&&id>0);
    return handleFor<const CDefClassBase>(fixture::useBase?&fixture::base:0);
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long id){
    assert(this==reinterpret_cast<CDefinitionManager*>(&fixture::manager)&&id==71&&fixture::useSubdef);
    return handleFor<CDefClassBase>(&fixture::title);
}
typedef CDefPointer<const CTattooDef> TattooHandle;
template<> void FABLE_FASTCALL std::__destroy_aux(TattooHandle* first,TattooHandle* last,const std::__false_type&){
    for(;first!=last;++first)first->~TattooHandle();
}
inline CCharString::CCharString(const char* text,long length){
    ++NoStrings;fixture::StringBlock* block=new fixture::StringBlock;
    block->data=text;block->length=length<0?strlen(text):length;block->capacity=block->length+1;block->refs=1;
    PStringData=reinterpret_cast<CCharStringData*>(block);
}
inline CCharString::~CCharString(){delete reinterpret_cast<fixture::StringBlock*>(PStringData);--NoStrings;}

class FixtureInventoryBaseAccess : public CTCBase {public:using CTCBase::GetDefinitionManager;};
static void validateFixtureServices() {
    fixture::index=7;fixture::useHair=false;fixture::useTattoo=false;
    assert(CTCInventoryItem::GetHairCardDef(7).IsNull());
    assert(CTCInventoryItem::GetTattooCardDef(7).IsNull());
    const CTCHeroMorph& m=*reinterpret_cast<CTCHeroMorph*>(&fixture::morph);
    fixture::Vector<fixture::Object*> empty={0,0,0};
    fixture::wornCount=0;m.GetTattoos(*reinterpret_cast<std::vector<CDefPointer<const CTattooDef> >*>(&empty));assert(!empty.first);
    fixture::wornCount=1;fixture::isPermanentArea=true;assert(m.HasAPermanentTattooCoveringArea()==1);
    const FixtureInventoryBaseAccess& base=*reinterpret_cast<FixtureInventoryBaseAccess*>(&fixture::trade);
    assert(&base.GetDefinitionManager()==reinterpret_cast<CGameDefinitionManager*>(&fixture::manager));
    CCharString name("CTattooDef",-1);assert(strcmp(name.GetAsCharArray(),"CTattooDef")==0);
}

#endif
