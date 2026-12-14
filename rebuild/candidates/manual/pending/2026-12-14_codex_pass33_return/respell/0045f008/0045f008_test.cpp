#define FABLE_TEST_LINK_SUBJECT
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"

struct Numbers : std::vector<float> {
    float* grow(unsigned n,const float* first,const float* last) {
        return _M_allocate_and_copy(n,first,last);
    }
};
static int copies;
namespace std {
template<class I,class O> O FABLE_FASTCALL __uninitialized_copy(I first,I last,O out,const __true_type&)
{
    ++copies;
    while (first!=last) *out++=*first++;
    return out;
}
template float* FABLE_FASTCALL __uninitialized_copy<const float*,float*>(const float*,const float*,float*,const __true_type&);
}
int main()
{
    Numbers receiver;
    float values[65];
    for (int i=0;i<65;++i) values[i]=(i-31)*.4375f;
    for (unsigned n=0;n<=64;++n) for (unsigned k=0;k<=n;++k) {
        int before=copies;
        float* dst=receiver.grow(n, values, values+k);
        if (copies!=before+1 || receiver.size()!=0 || !!dst!=!!n || dst==values) return 2;
        if (k && memcmp(dst,values,k*sizeof(float))) return 3;
        if (k<n) dst[n-1]=3.5f;
        if (dst) free(dst);
    }
    printf("%d fresh ranges\n",copies);
    puts("0045f008_TEST PASS");
    return 0;
}
