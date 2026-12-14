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

int main()
{
    for (unsigned i=0;i<4096;++i) {
        Segments src,dst;
        unsigned n=i%29, m=(i/29)%31;
        populate(src,n,19);
        populate(dst,m,75);
        if (m && i%3==0) dst.erase(dst.begin()+m/3,dst.end());
        assert(&(dst=src)==&dst);
        inspect(src,n,19);
        inspect(dst,n,19);
        if (n) assert(src.begin()!=dst.begin());
        assert(&(dst=dst)==&dst);
        inspect(dst,n,19);
    }
    puts("00515320_TEST PASS (4096 cases)");
    return 0;
}
