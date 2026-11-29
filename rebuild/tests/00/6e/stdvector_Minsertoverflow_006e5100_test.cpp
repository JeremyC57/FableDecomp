// 006e5100 std::vector<CAnimInit>::_M_insert_overflow
// Flags: default
// Leaf: ?_M_insert_overflow@?$vector@VCAnimInit@@V?$allocator@VCAnimInit@@@std@@@std@@IAEXPAVCAnimInit@@ABV3@ABU__false_type@2@I_N@Z
// Inline-budget: retail expands both eleven-word range copies in the growth function.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_CTCTALK_ANIM_RESERVE_CONST_PASS31
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#include "engine/CAnimInit.h"
#include "stlport/fable_containers.h"

#include <stdio.h>

class SampleVector : public std::vector<CAnimInit> {
public:
    CAnimInit* Copy(unsigned cap,const CAnimInit* first,const CAnimInit* last) {
        return _M_allocate_and_copy(cap,first,last);
    }
    void Release(CAnimInit* data,unsigned length) {
        _M_end_of_storage.deallocate(data,length);
    }
    void Grow(int pos,const CAnimInit& element,unsigned count,bool atEnd) {
        _M_insert_overflow(begin()+pos,element,std::__false_type(),count,atEnd);
    }
};

static void Set(CAnimInit& a,int seed) {
    a.UpdateMode=static_cast<EAnimUpdateMode>(seed%5);
    a.Type=static_cast<unsigned char>(seed+2);a.Looping=(seed%2)==0;
    a.Anim=seed*3;a.Speed=seed*0.5f;a.Alpha=seed*0.25f;a.LastAlpha=-a.Alpha;
    a.Frame.Current=seed+1.0f;a.Frame.Last=seed-2.0f;a.Flags=seed+5;
    a.TypeFlags=2*seed+7;a.Priority=seed-10;
}
static bool Equal(const CAnimInit& a,const CAnimInit& b) {
    return a.UpdateMode==b.UpdateMode && a.Type==b.Type && a.Looping==b.Looping &&
        a.Anim==b.Anim && a.Speed==b.Speed && a.Alpha==b.Alpha && a.LastAlpha==b.LastAlpha &&
        a.Frame.Current==b.Frame.Current && a.Frame.Last==b.Frame.Last &&
        a.Flags==b.Flags && a.TypeFlags==b.TypeFlags && a.Priority==b.Priority;
}

int main() {
    CAnimInit records[9];
    for(int i=0;i<9;++i) Set(records[i],i+11);
    for(int n=0;n<=7;++n){
    SampleVector values;
    for(int pos=0;pos<=n;++pos) for(int copies=1;copies<=n+3;++copies) for(int pick=-1;pick<n;++pick) {
        SampleVector value;value.reserve(n+1);
        for(int i=0;i<n;++i)value.push_back(records[i]);
        const CAnimInit& item=pick<0?records[8]:value[pick];
        value.Grow(pos,item,copies,pos==n);
        if(value.size()!=n+copies || value.capacity()!=unsigned(n+(n>copies?n:copies)))return 30;
        for(int i=0;i<n+copies;++i){
            int expected=i<pos?i:(i<pos+copies?(pick<0?8:pick):i-copies);
            if(!Equal(value[i],records[expected]))return 31;
        }
    }
    }
    puts("006e5100_TEST PASS");return 0;
}
