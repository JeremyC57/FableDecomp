#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_COPY_DECL
#include "engine/CEnginePrimitiveHandle.h"
#include "stlport/fable_containers.h"

typedef CEnginePrimitiveHandle Handle;
typedef std::vector<Handle> Handles;
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
static unsigned word(const void* p,int i){
    unsigned result;
    memcpy(&result,static_cast<const unsigned char*>(p)+4*i,4);
    return result;
}

int main(){
    unsigned storage[2*32+1];
    Handle* first=reinterpret_cast<Handle*>(storage);
    for(unsigned trial=0;trial<4096;++trial){
        const unsigned count=trial%33;
        memset(storage,0x5e,sizeof(storage));
        Handle example;
        unsigned fake[3]={0,7,0};
        if(trial&1){
            void* ptr=fake;
            memcpy(reinterpret_cast<unsigned char*>(&example)+4,&ptr,4);
        }
        {
            Handle copied(example);
            assert(word(&copied,0)==word(&example,0));
            assert(word(&copied,1)==word(&example,1));
            assert(fake[1]==7+(trial&1));
        }
        assert(fake[1]==7);
        Handle* end=std::__uninitialized_fill_n(first,count,example,std::__false_type());
        assert(end==first+count && storage[count*2]==0x5e5e5e5e);
        assert(fake[1]==7+((trial&1)?count:0));
        for(unsigned i=0;i<count;++i){
            assert(word(first+i,0)==word(&example,0));
            assert(word(first+i,1)==word(&example,1));
            first[i].~Handle();
        }
        assert(fake[1]==7);
    }
    puts("0043f6c0_TEST PASS 4096 counted-handle fills");
    return 0;
}
