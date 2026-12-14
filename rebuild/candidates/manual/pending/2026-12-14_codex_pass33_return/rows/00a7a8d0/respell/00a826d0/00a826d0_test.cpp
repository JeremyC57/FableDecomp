#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;

static void populate(Lines& lines, unsigned id)
{
    for (unsigned j = 0; j < id % 5; ++j) {
        C2DLineF line;
        line.Point1 = C2DVector((float)id, (float)j);
        line.Point2 = C2DVector(-(float)j, -(float)id);
        lines.push_back(line);
    }
}

static void verify(const Lines& lines, unsigned id)
{
    unsigned count = 0;
    for (Lines::const_iterator it = lines.begin(); it != lines.end(); ++it, ++count) {
        assert((*it).Point1.X == (float)id && (*it).Point1.Y == (float)count);
        assert((*it).Point2.X == -(float)count && (*it).Point2.Y == -(float)id);
    }
    assert(count == id % 5);
}

int main()
{
    assert(sizeof(Lines) == 4 && sizeof(C2DLineF) == 16);
    for (unsigned seed = 0; seed < 4096; ++seed) {
        Lines source;
        populate(source, seed);
        unsigned n = seed % 17;
        std::allocator<Lines> alloc;
        Lines* first = alloc.allocate(16);
        Lines* end = std::__uninitialized_fill_n(first, n, source, std::__false_type());
        assert(end == first + n);
        verify(source, seed);
        populate(source, 2);
        for (unsigned i = 0; i < n; ++i) {
            verify(first[i], seed);
            first[i].~Lines();
        }
        alloc.deallocate(first, 16);
    }
    puts("00a826d0_TEST PASS 4096 cases");
    return 0;
}
