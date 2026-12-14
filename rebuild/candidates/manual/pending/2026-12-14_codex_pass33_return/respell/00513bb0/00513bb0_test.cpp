#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY

#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#include "rebuild_abi.h"
#include "engine/C2DLineF.h"
#include "engine/CArray.h"
#include <stdio.h>
#include <assert.h>

#include <string.h>
int main()
{
    for (unsigned t=0;t<2048;++t) {
        C2DLineF src[32];
        for (unsigned i=0;i<32;++i) {
            src[i].Point1=C2DVector(float(i),float(t));
            src[i].Point2=C2DVector(-float(i),-float(t));
        }
        const C2DLineF* first=src;
        unsigned n=t%33;
        C2DLineF* out=static_cast<C2DLineF*>(malloc(33*sizeof(*src)));
        memset(out,0x55,33*sizeof(*src));
        assert(std::__uninitialized_copy(first,first+n,out,std::__false_type())==out+n);
        assert(!memcmp(src,out,n*sizeof(*src)));
        assert(*reinterpret_cast<unsigned char*>(out+n)==0x55);
        free(out);
    }
    puts("00513bb0_TEST PASS (2048 cases)");
    return 0;
}
