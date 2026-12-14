#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#include "rebuild_abi.h"
#include "engine/C2DLineF.h"
#include "engine/CArray.h"
#include <stdio.h>
#include <assert.h>

namespace {
typedef std::vector<C2DLineF> Segments;
typedef CArray<C2DLineF> Lines;
void populate(Segments& dest,unsigned n,unsigned key)
{
    for (unsigned i=0; i<n; ++i) {
        C2DLineF line;
        line.Point1.X=float(key);
        line.Point1.Y=float(i);
        line.Point2.X=-float(key);
        line.Point2.Y=-float(i);
        dest.push_back(line);
    }
}
void inspect(const Segments& src,unsigned size,unsigned key)
{
    assert(src.size()==size);
    for (unsigned i=0;i<size;++i) {
        assert(src[i].Point1.X==float(key) && src[i].Point1.Y==float(i));
        assert(src[i].Point2.X==-float(key) && src[i].Point2.Y==-float(i));
    }
}
}

#ifndef FABLE_TEST_WITH_ASSIGNMENT
namespace std {
template<> inline Segments& vector<C2DLineF>::operator=(const Segments& other)
{
    if (this!=&other) {
        clear();
        for (unsigned i=0; i<other.size(); ++i) push_back(other[i]);
    }
    return *this;
}
}
#endif

namespace std {
template<> Lines* FABLE_FASTCALL __copy_backward(Lines*,Lines*,Lines*,const random_access_iterator_tag&,int*);
}

int main()
{
    Segments empty;
    empty=empty;
    for (unsigned t=0;t<4096;++t) {
        Lines items[16];
        unsigned n=t%9, shift=(t/9)%8;
        for (unsigned j=0; j<16; ++j)
            populate(items[j],(j+t/72)%5,j+1);

        Lines* result=std::__copy_backward(items,items+n,items+n+shift,
                                           std::random_access_iterator_tag(),(int*)0);
        assert(result==items+shift);
        for (unsigned k=0; k<16; ++k) {
            unsigned source=(k>=shift && k<shift+n) ? k-shift : k;
            inspect(items[k],(source+t/72)%5,source+1);
        }
    }
    puts("00a74d90_TEST PASS (4096 cases)");
    return 0;
}
