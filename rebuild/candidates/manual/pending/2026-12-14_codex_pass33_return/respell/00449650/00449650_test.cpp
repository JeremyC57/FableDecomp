#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define TEST_UPDATE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CCountedPointer.h"
#include "engine/EGameAction.h"
#include "engine/CVectorMap.h"
class CInputTypeBase;
typedef CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase> > ControlMap;
typedef ControlMap::value_type Entry;
typedef CKeyPairCompareLess<EGameAction, CCountedPointer<const CInputTypeBase> > Order;
template<> void ControlMap::Sort();
template<> void ControlMap::Update();
template<class T> union Image {
    unsigned long alignment;
    unsigned char bytes[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(bytes); }
};
static Image<ControlMap> mapImage;
static Image<Entry> list[80];
static Image<CCPPointerInfo> handles[80];
static int keys[80];
static void __fastcall drop(void*) { assert(false); }
#ifndef TEST_GROUP
static Entry *expectedFirst,*expectedLast;
static unsigned calls;
static bool wasDirty;
template<> inline void __fastcall std::sort(Entry* first,Entry* last,Order) {
    assert(first==expectedFirst && last==expectedLast);
    assert(mapImage.bytes[13]==unsigned(wasDirty));
    ++calls;
}
#endif
int main() {
    assert(sizeof(Entry)==12 && sizeof(ControlMap)==16);
    ControlMap* map=mapImage.get();
#ifndef TEST_GROUP
    Order order;
    std::sort(expectedFirst,expectedLast,order);
#endif
    for(unsigned seed=0;seed<8192;++seed) {
        unsigned first=seed%5, length=(seed/5)%73;
        bool dirty=(seed&1)!=0;
#ifdef TEST_GROUP
        bool update=(seed&2)!=0;
#elif defined(TEST_UPDATE)
#endif
        Entry* begin=list[first].get();
        Entry* end=begin+length;
        memcpy(mapImage.bytes,&begin,4);
        memcpy(mapImage.bytes+4,&end,4);
        memcpy(mapImage.bytes+8,&end,4);
        mapImage.bytes[13]=dirty;
        for(unsigned i=0;i<80;++i) {
            keys[i]=int(((i^seed)*7+seed+11*i)%29);
            int* key=keys+i;
            CCPPointerInfo token(13,drop,key);
            CCPPointerInfo* info=handles[i].get();
            memcpy(handles[i].bytes,&token,sizeof token);
            memcpy(list[i].bytes,&keys[i],4);
            memcpy(list[i].bytes+4,&key,4);
            memcpy(list[i].bytes+8,&info,4);
        }
#ifndef TEST_GROUP
        expectedFirst=begin;
        expectedLast=end;
        calls=0;
        wasDirty=dirty;
#endif
#ifdef TEST_GROUP
        if(update) map->Update();
        else map->Sort();
#elif defined(TEST_UPDATE)
        map->Update();
        assert(calls==unsigned(dirty));
#else
        map->Sort();
        assert(calls==1);
#endif
        assert(!mapImage.bytes[13] && !memcmp(mapImage.bytes,&begin,4));
        assert(!memcmp(mapImage.bytes+4,&end,4) && !memcmp(mapImage.bytes+8,&end,4));
        bool seen[80]={false};
        for(unsigned i=0;i<80;++i) {
            const int* key;
            CCPPointerInfo* info;
            memcpy(&key,list[i].bytes+4,4);
            memcpy(&info,list[i].bytes+8,4);
            unsigned id=unsigned(key-keys);
            assert(id<80 && !seen[id] && int(list[i].get()->first)==keys[id]);
            assert(info==handles[id].get() && info->RefCount==13 && info->Data==key);
            seen[id]=true;
#ifdef TEST_GROUP
            if(i<first || i>=first+length || (update && !dirty)) assert(id==i);
            else if(i>first) assert(list[i-1].get()->first<=list[i].get()->first);
#else
            assert(id==i);
#endif
        }
    }
#ifdef TEST_GROUP
    puts("00449630_GROUP PASS 8192");
#elif defined(TEST_UPDATE)
    puts("00449650_TEST PASS 8192");
#else
    puts("00449630_TEST PASS 8192");
#endif
}
