#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#include <new>
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_SHIELD_CTOR_PASS29
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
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

typedef CDefPointer<const CTattooDef> Handle;
struct Item {void** methods; unsigned refs; unsigned destroys;};
static void FABLE_FASTCALL finish(Item* item, void*) {
    assert(item->refs==0);
    ++item->destroys;
}
int main() {
    void* method[2]={0,(void*)&finish};
    for (unsigned i=0;i<4096;++i) {
        unsigned storage[10];
        memset(storage,0xa5,sizeof storage);
        Handle* first=reinterpret_cast<Handle*>(storage+1);
        unsigned count=i%9;
        Item objects[8];
        for(unsigned j=0;j<count;++j) {
            objects[j].methods=method;
            objects[j].refs=1+((i>>j)&1);
            objects[j].destroys=0;
            if((i+j)%3==0)new(first+j) Handle;
            else new(first+j) Handle(reinterpret_cast<const CTattooDef*>(objects+j));
        }
        std::__destroy_aux(first,first+count,std::__false_type());
        for(unsigned j=0;j<count;++j) {
            unsigned refs=((i>>j)&1)+((i+j)%3==0);
            assert(objects[j].refs==refs);
            assert(objects[j].destroys==unsigned(refs==0));
            assert(storage[j+1]==0);
        }
        assert(storage[0]==0xa5a5a5a5 && storage[count+1]==storage[0]);
    }
    puts("00580a0b_TEST PASS 4096 ranges");
    return 0;
}
