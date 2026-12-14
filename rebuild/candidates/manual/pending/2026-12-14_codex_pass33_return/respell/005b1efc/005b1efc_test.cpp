#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <new>
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_SHIELD_CTOR_PASS29
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CARDDEFS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_TYPENAME
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTattooDef.h"
#include "engine/CGameDefinitionManager.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroMorph.h"

#include "engine/CTCInventoryItem.h"

long CCharString::NoStrings=0;
const char CCharString::NullChar=0;
namespace fixture {
struct Object { unsigned long words[48]; };
struct StringBlock { const char* data; unsigned length, capacity, refs; };
static Object parent[5], child[5], manager, morph;
static long descriptor[5][2];
static void* methods[16];
static bool present, available;
static unsigned queries;
static long* __fastcall query(Object* self,void*,const CCharString& type) {
    StringBlock* str;
    memcpy(&str,&type,sizeof str);
    assert(!strcmp(str->data,"CTattooDef"));
    assert(self>=parent && self<parent+5);
    ++queries;
    return available ? descriptor[self-parent] : 0;
}
static void reset(unsigned index) {
    methods[14]=(void*)&query;
    queries=0;
    for(int j=0;j<5;++j) {
        descriptor[j][0]=j+1;
        parent[j].words[0]=(unsigned long)methods;
        parent[j].words[1]=child[j].words[1]=1;
        parent[j].words[7]=(unsigned long)&manager;
        reinterpret_cast<unsigned char*>(&child[j])[0x3d]=((index>>j)&1)!=0;
        child[j].words[16]=(index+1)*8+j+1;
    }
}
template<class T> static CDefPointer<T> acquire(Object* p) {
    if(p) ++p->words[1];
    return CDefPointer<T>(reinterpret_cast<T*>(p));
}
}

inline CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get() {
    return *reinterpret_cast<CGameDefinitionManager*>(&fixture::manager);
}
inline CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const {
    assert(index==7);
    return fixture::acquire<const CDefClassBase>(fixture::present ? fixture::parent : 0);
}
inline CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    assert(this==reinterpret_cast<CDefinitionManager*>(&fixture::manager));
    assert(index>=1 && index<=5);
    return fixture::acquire<CDefClassBase>(fixture::child+index-1);
}
inline CCharString::CCharString(const char* text,long length) {
    ++NoStrings;
    fixture::StringBlock* block=new fixture::StringBlock;
    block->data=text;
    block->length=length<0 ? strlen(text) : length;
    block->capacity=block->length+1;
    block->refs=1;
    PStringData=reinterpret_cast<CCharStringData*>(block);
}
inline CCharString::~CCharString() {
    delete reinterpret_cast<fixture::StringBlock*>(PStringData);
    --NoStrings;
}

typedef CDefPointer<const CTattooDef> Handle;
typedef std::vector<Handle> Handles;
struct Range { fixture::Object** first; fixture::Object** last; fixture::Object** limit; };
struct ManagerAccess : CGameDefinitionManager { using CDefinitionManager::GetPDefFromGlobalIndex; };


int main() {
    using namespace fixture;
    reset(0);
    available=true;
    present=false;
    {
        ManagerAccess* access=reinterpret_cast<ManagerAccess*>(&CGameDefinitionManager::Get());
        assert(static_cast<const ManagerAccess*>(access)->GetPDefFromGlobalIndex(7).IsNull());
        assert(!access->GetPDefFromGlobalIndex(1).IsNull());
        CCharString probe("CTattooDef");
    }
    for (unsigned i=0;i<4096;++i) {
        reset(i);

        available=(i&1)!=0;
        unsigned j=(i>>1)%5;
        const CDefClassBase* base=reinterpret_cast<const CDefClassBase*>(parent+j);
        {
            Handle found;
            assert(base->GetSubDef(&found)==available && queries==1);
            assert(found.IsNull()==!available);
            if(available)assert(found.operator->()==reinterpret_cast<CTattooDef*>(child+j));
        }

        for(int j=0;j<5;++j) assert(parent[j].words[1]==1 && child[j].words[1]==1);
    }
    puts("005b1efc_TEST PASS 4096 cases");
    return 0;
}
