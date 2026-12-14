#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_SHIELD_CTOR_PASS29
#define FABLE_TEST_DECLARATIONS_0059C983
#include "0059c983.cpp"

#pragma optimize("", off)
long CCharString::NoStrings=0;
const char CCharString::NullChar=0;
namespace fixture {
struct Object { unsigned long words[48]; };
struct StringBlock { const char* data; unsigned length, capacity, refs; };
Object trade, hair, card, base, title, manager;
long index, subdef[2]={71,0};
void* table[15];
bool useHair, useTattoo, useBase, useSubdef;
unsigned calls;
extern "C" long* __fastcall subdefInfo(Object* self,void*,const CCharString& type) {
    assert(self==&base && strcmp(type.GetAsCharArray(),"CHeroTitleDef")==0);
    return useSubdef ? subdef : 0;
}

}
template<class T> static CDefPointer<T> handleFor(fixture::Object* storage) {
    if(storage) ++storage->words[1];
    return CDefPointer<T>(reinterpret_cast<T*>(storage));
}
inline CDefPointer<const CHairCardDef> FABLE_FASTCALL CTCInventoryItem::GetHairCardDef(long id){
    fixture::calls|=1;
    assert(id==fixture::index);return handleFor<const CHairCardDef>(fixture::useHair?&fixture::hair:0);
}
inline CDefPointer<const CTattooDef> FABLE_FASTCALL CTCInventoryItem::GetTattooCardDef(long id){
    fixture::calls|=2;
    assert(id==fixture::index);return handleFor<const CTattooDef>(fixture::useTattoo?&fixture::card:0);
}
inline const CGameDefinitionManager& CTCBase::GetDefinitionManager()const{
    fixture::calls|=4;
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
inline CCharString::CCharString(const char* text,long length){
    ++NoStrings;fixture::StringBlock* block=new fixture::StringBlock;
    block->data=text;block->length=length<0?strlen(text):length;block->capacity=block->length+1;block->refs=1;
    PStringData=reinterpret_cast<CCharStringData*>(block);
}
inline CCharString::~CCharString(){delete reinterpret_cast<fixture::StringBlock*>(PStringData);--NoStrings;}

class FixtureInventoryBaseAccess : public CTCBase {public:using CTCBase::GetDefinitionManager;};

int main() {
    using namespace fixture;
    CTCInventoryTrade& owner=*reinterpret_cast<CTCInventoryTrade*>(&trade);
    const FixtureInventoryBaseAccess& view=*reinterpret_cast<FixtureInventoryBaseAccess*>(&trade);
    table[14]=(void*)&subdefInfo;
    *reinterpret_cast<void***>(&base)=table;
    *reinterpret_cast<Object**>(base.words+7)=&manager;
    fixture::index=7;
    assert(CTCInventoryItem::GetHairCardDef(7).IsNull());
    assert(CTCInventoryItem::GetTattooCardDef(7).IsNull());
    assert(&view.GetDefinitionManager()==reinterpret_cast<CGameDefinitionManager*>(&manager));
    CCharString type("CHeroTitleDef",-1);
    assert(!strcmp(type.GetAsCharArray(),"CHeroTitleDef"));
    for (unsigned i=0;i<4096;++i) {
        fixture::index=long(i>>4)-2;
        useHair=(i&1)!=0;
        useTattoo=(i&2)!=0;
        useBase=(i&4)!=0;
        useSubdef=(i&8)!=0;
        hair.words[1]=card.words[1]=base.words[1]=title.words[1]=1;
        calls=0;
        bool expected=useHair || useTattoo || (fixture::index>0 && useBase && useSubdef);
        assert(owner.IsSpecialCase(fixture::index)==expected);
        assert(calls==(useHair ? 1u : useTattoo ? 3u : 7u));
        assert(hair.words[1]==1 && card.words[1]==1 && base.words[1]==1 && title.words[1]==1);
    }
    puts("0059c983_TEST PASS 4096");
}
