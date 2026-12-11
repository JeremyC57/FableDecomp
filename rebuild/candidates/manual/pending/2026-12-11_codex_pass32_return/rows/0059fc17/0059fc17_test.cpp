#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "0059fc17.cpp"
#else
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#endif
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
extern "C" bool __fastcall tradeSpecial(Object*,void*,long);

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
    bool got=tradeSpecial(&trade,0,index);
    if (got!=want) { printf("scenario %u expects %d got %d\n",iteration,want,got); abort(); }
    assert(hair.words[1]==1 && card.words[1]==1 && base.words[1]==1 && title.words[1]==1);
    assert(worn[0].words[1]==1 && worn[1].words[1]==1);
}
}
int main() {
    fixture::table[14]=(void*)&fixture::subdefInfo;
    for (unsigned i=0;i<32768;++i) fixture::check(i);
    puts("32768 inventory scenarios");
    puts("0059fc17_TEST PASS");
}
