#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_OPINION_SOURCE_POP_PASS33
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCOpinionSource.h"
#include "engine/COpinionReactionManager.h"

namespace {
CTCOpinionSource* component;
unsigned updates;
long expected;
bool accepted;
template<class M> void require(M method) {assert(method!=0);}
}
inline bool CTCOpinionSource::SetupFromDef(long index)
{
    assert(this==component && index==expected);
    ++updates;
    return accepted;
}

int main()
{
    unsigned long image[sizeof(CTCOpinionSource)/4]={0};
    component=reinterpret_cast<CTCOpinionSource*>(image);
    require(&CTCOpinionSource::SetupFromDef);
    for (unsigned i=0;i<8192;++i) {
        long data[32], original[32];
        for (unsigned j=0;j<32;++j) original[j]=data[j]=long(i*65537u+j*0x80000001u);
        unsigned count=i%33;
        long* pointers[]={data,data+count,data+32};
        memcpy(image+3,pointers,sizeof(pointers));
        expected=count>1 ? data[count-2] : 0;
        accepted=(i&2)!=0;
        updates=0;
        for (unsigned left=count;;--left) {
            bool ok=component->PopCurrentSourceDef();
            assert(ok==(left>0));
            if (left) --pointers[1];
            assert(component->IsClearOfDefs()==(left<=1));
            assert(!memcmp(image+3,pointers,sizeof(pointers)));
            assert(!memcmp(data,original,sizeof(data)) && image[2]==0 && image[6]==0);
            if (!left) break;
            assert(updates==count-(left>1 ? left-1 : 1));
            if (left>2) expected=data[left-3];
        }
        assert(updates==(count ? count-1 : 0));
    }
    puts("00771510_TEST PASS 8192 source stacks through repeated empty pops");
    return 0;
}
