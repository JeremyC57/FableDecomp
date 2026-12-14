#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <new>
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64,Lines> Entry;
static void fill(Lines& lines, unsigned count)
{
    for (unsigned i=0; i<count; ++i) {
        C2DLineF line;
        line.Point1.X = float(i);
        line.Point1.Y = -float(i);
        line.Point2.X = float(i+1);
        line.Point2.Y = -float(i+1);
        lines.push_back(line);
    }
}

namespace std {
template<> void FABLE_FASTCALL __destroy_aux(Lines*,Lines*,const __false_type&);
}
int main()
{
    assert(sizeof(Lines)==4);
    for (unsigned seed=0;seed<4096;++seed) {
        union { unsigned long align; unsigned char bytes[10*sizeof(Lines)]; } storage;
        Lines* first=reinterpret_cast<Lines*>(&storage);
        unsigned lo=seed%4, hi=lo+(seed/4)%(11-lo);
        unsigned count[10];
        for (unsigned i=0;i<10;++i) {
            new (first+i) Lines;
            count[i]=(seed+i)%9;
            fill(first[i],count[i]);
        }
        std::__destroy_aux(first+lo,first+hi,std::__false_type());
        for (unsigned j=0;j<10;++j) {
            if (j>=lo && j<hi) continue;
            unsigned n=0;
            for (Lines::iterator it=first[j].begin();it!=first[j].end();++it,++n)
                assert((*it).Point1.X==float(n));
            assert(n==count[j]);
            first[j].~Lines();
        }
    }
    puts("00a827d0_TEST PASS 4096 ranges");
    return 0;
}
