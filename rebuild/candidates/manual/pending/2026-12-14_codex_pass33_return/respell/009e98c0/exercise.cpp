#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_C
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TEST_GROUP
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
typedef std::vector<unsigned char> Buffer;
typedef std::back_insert_iterator<Buffer> Writer;
namespace std {
template<> Writer& back_insert_iterator<Buffer>::operator=(const unsigned char&);
}
#ifndef TEST_GROUP
static unsigned overflows;
namespace std {
template<> inline void vector<unsigned char>::_M_insert_overflow(
    iterator where,const unsigned char& value,const __true_type&,size_type length,bool atEnd) {
    assert(where==end() && length==1 && atEnd && capacity()==size());
    unsigned n=size(), next=n?n*2:1;
    unsigned char* copy=static_cast<unsigned char*>(malloc(next));
    assert(copy);
    if(n) memcpy(copy,begin(),n);
    copy[n]=value;
    free(begin());
    _M_set(copy,copy+n+1,copy+next);
    ++overflows;
}
}
#endif
int main() {
    assert(sizeof(Buffer)==12 && sizeof(Writer)==4);
#ifndef TEST_GROUP
    { Buffer warm; warm.push_back(1); }
    assert(overflows==1);
#endif
    for(unsigned j=0;j<128;++j) {
        Buffer values;
        Writer writer(values);
        unsigned char reference[128];
        unsigned capacity=0;
        for(unsigned i=0;i<128;++i) {
            unsigned char local=static_cast<unsigned char>(i*17+j*5);
            bool alias=i>0 && (j&1)!=0;
            const unsigned char& value=alias?values[(i*5+j)%i]:local;
            reference[i]=value;
            bool full=i==capacity;
#ifndef TEST_GROUP
            overflows=0;
#endif
            Writer& result=writer.operator=(value);
            if(full) capacity=i?2*i:1;
            assert(&result==&writer && values.size()==i+1 && values.capacity()==capacity);
            assert(memcmp(values.begin(),reference,i+1)==0);
#ifndef TEST_GROUP
            assert(overflows==unsigned(full));
#endif
        }
    }
#ifdef TEST_GROUP
    puts("009e98c0_GROUP PASS 16384");
#else
    puts("009e98c0_TEST PASS 16384");
#endif
}
