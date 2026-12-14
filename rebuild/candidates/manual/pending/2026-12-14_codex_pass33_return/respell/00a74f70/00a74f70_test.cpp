#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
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

namespace {
typedef std::vector<C2DLineF> Segments;
typedef CArray<C2DLineF> Lines;
struct Provision : Segments {
    static void reserve(Segments& dest, unsigned n)
    {
        if (!n) return;
        C2DLineF* Segments::*begin = &Provision::_M_start;
        C2DLineF* Segments::*end = &Provision::_M_finish;
        std::_STLP_alloc_proxy<C2DLineF*,C2DLineF,std::allocator<C2DLineF> > Segments::*limit =
            &Provision::_M_end_of_storage;
        dest.*begin=dest.*end=std::allocator<C2DLineF>().allocate(n);
        (dest.*limit)._M_data=dest.*begin+n;
        for(unsigned i=0;i<n;++i) new ((dest.*end)++) C2DLineF;
    }
};
void populate(Segments& dest,unsigned n,unsigned key)
{
    Provision::reserve(dest,n);
    for (unsigned i=0; i<n; ++i) {
        C2DLineF line;
        line.Point1.X=float(key);
        line.Point1.Y=float(i);
        line.Point2.X=-float(key);
        line.Point2.Y=-float(i);
        dest[i]=line;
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

namespace {
struct LayerVector : std::vector<Lines> {
    void release() { _M_clear(); _M_set(0,0,0); }
};
}
int main()
{
    for (unsigned t=0;t<2048;++t) {
        LayerVector outer;
        outer.resize(t%11,Lines());
        for (unsigned i=0;i<outer.size();++i) {
            populate(outer[i],(i+t/11)%9,i);
            inspect(outer[i],(i+t/11)%9,i);
        }
        outer.release();
        assert(outer.empty());
    }
    puts("00a74f70_TEST PASS (2048 cases)");
    return 0;
}
