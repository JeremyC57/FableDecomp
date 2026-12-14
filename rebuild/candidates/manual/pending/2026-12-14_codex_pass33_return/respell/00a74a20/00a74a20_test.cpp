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

int main()
{
    for (unsigned t=0;t<2048;++t) {
        unsigned n=t%9;
        Lines src[8];
        for (unsigned i=0; i<8; ++i) populate(src[i],(t/9+i)%7,i);
        Lines* out=static_cast<Lines*>(malloc(9*sizeof(Lines)));
        unsigned char* sentinel=reinterpret_cast<unsigned char*>(out+n);
        *sentinel=0x55;
        Lines* end=std::__uninitialized_fill_n(out,n,src[0],std::__false_type());
        assert(end==out+n && *sentinel==0x55);
        for (unsigned j=0;j<n;++j) {
            unsigned index=0;
            inspect(out[j],(t/9+index)%7,index);
            if (!out[j].empty()) assert(out[j].begin()!=src[index].begin());
            out[j].~Lines();
        }
        free(out);
    }
    puts("00a74a20_TEST PASS (2048 cases)");
    return 0;
}
