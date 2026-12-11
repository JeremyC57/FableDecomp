#include <stdio.h>
#include <stdlib.h>
#include "fable_compiler.h"
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#endif
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "stlport/fable_containers.h"

static int order[128], destroyed;
class CScriptGameResourceObjectScriptedThingBase {
public:
    int index;
    int second, third;
    explicit CScriptGameResourceObjectScriptedThingBase(int i) : index(i),second(3),third(5) {}
    virtual ~CScriptGameResourceObjectScriptedThingBase() { order[destroyed++]=index; }
};
typedef CScriptGameResourceObjectScriptedThingBase Handle;

class Probe : public std::vector<Handle> {
public:
    void prepare(int n, int spare) {
        int capacity=n+spare;
        _M_start=capacity?static_cast<Handle*>(malloc(sizeof(Handle)*capacity)):0;
        _M_finish=_M_start;
        _M_end_of_storage._M_data=_M_start+capacity;
        for (int i=0;i<n;++i) { new(_M_finish) Handle(i); ++_M_finish; }
    }
    void release() {
        _M_clear();
        _M_start=0;
        _M_finish=0;
        _M_end_of_storage._M_data=0;
    }
};

int main() {
    if (sizeof(Handle)!=16) return 1;

    for (int n=0;n<=9;++n) for(int spare=0;spare<=3;++spare) {
        destroyed=0;
        {
            Probe p; p.prepare(n,spare);
            p.release();
        }
        if (destroyed!=n) return 2;
        for(int i=0;i<n;++i) if(order[i]!=i) return 3;
    }
    puts("00cd325f_TEST PASS");
    return 0;
}
