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
template<> pair<unsigned __int64,list<C2DLineF> >::pair(const pair<unsigned __int64,list<C2DLineF> >&);
}

int main()
{
    assert(sizeof(Entry)==16);
    for (unsigned seed=0;seed<4096;++seed) {
        Entry source;
        source.first=(static_cast<unsigned __int64>(seed)<<32) | ~seed;
        unsigned count=seed%23;
        fill(source.second,count);
        Entry copy(source);
        assert(copy.first==source.first);
        Lines::iterator a=source.second.begin(), b=copy.second.begin();
        for (unsigned i=0;i<count;++i,++a,++b) {
            assert(a!=source.second.end() && b!=copy.second.end());
            assert(&*a!=&*b);
            assert((*b).Point1.X==float(i) && (*b).Point1.Y==-float(i));
            assert((*b).Point2.X==float(i+1) && (*b).Point2.Y==-float(i+1));
            (*b).Point1.X=-100.0f;
            assert((*a).Point1.X==float(i));
        }
        assert(!(a!=source.second.end()) && !(b!=copy.second.end()));
    }
    puts("00a825d0_TEST PASS 4096 deep copies");
    return 0;
}
