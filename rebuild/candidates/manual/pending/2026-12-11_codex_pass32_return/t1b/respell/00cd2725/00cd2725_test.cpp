#include <stdio.h>
#include <stdlib.h>
#include "fable_compiler.h"
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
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

int main() {
    if (sizeof(Handle)!=16) return 1;

    for (int n=0;n<=9;++n) for(int first=0;first<=n;++first) for(int last=first;last<=n;++last) {
        Handle* data=static_cast<Handle*>(malloc(sizeof(Handle)*(n+1)));
        for(int i=0;i<n;++i) new(data+i) Handle(i);
        destroyed=0; std::__destroy_aux(data+first,data+last,std::__false_type());
        if (destroyed!=last-first) return 2;
        for(int i=first;i<last;++i) if(order[i-first]!=i) return 3;
        for(int i=0;i<first;++i) data[i].~Handle();
        for(int i=last;i<n;++i) data[i].~Handle();
        free(data);
    }
    puts("00cd2725_TEST PASS");
    return 0;
}
