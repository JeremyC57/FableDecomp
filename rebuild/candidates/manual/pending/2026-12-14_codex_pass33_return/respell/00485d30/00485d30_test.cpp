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
#define FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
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

#ifndef FABLE_TEST_REAL_POINTERS
template Handle* __fastcall std::__uninitialized_fill_n(Handle*,unsigned int,const Handle&,const std::__false_type&);
#endif
int main(){
    Handle empty;
    assert(sizeof(Handle)==8 && word(&empty,1)==0);
    for(unsigned trial=0;trial<4096;++trial){
        unsigned count=trial%75;
        Handles values(count);
        assert(values.size()==count);
        for(unsigned i=0;i<count;++i){
            assert(word(&values[i],0)==word(&empty,0));
            assert(!word(&values[i],1));
        }
    }
    puts("00485d30_TEST PASS 4096 empty-handle vectors");
    return 0;
}
