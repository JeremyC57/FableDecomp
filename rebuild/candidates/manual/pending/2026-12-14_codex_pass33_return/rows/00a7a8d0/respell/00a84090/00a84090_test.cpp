#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
typedef std::vector<Lines> Cells;

namespace std {
template<class T, class Alloc>
inline typename list<T,Alloc>::iterator list<T,Alloc>::erase(iterator first, iterator last)
{
    while (first != last) erase(first++);
    return last;
}
template Lines& list<C2DLineF>::operator=(const Lines&);
}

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
        unsigned n = 1 + seed % 15;
        Cells cells(n);
        for (unsigned i = 0; i < n; ++i) populate(cells[i], seed + i);
        Lines* start = cells.begin();
        unsigned first = (seed / 15) % (n + 1);
        unsigned last = first + (seed / 31) % (n + 1 - first);
        Lines* result = cells.erase(start + first, start + last);
        assert(result == start + first && cells.begin() == start);
        assert(cells.size() == n - (last - first) && cells.capacity() == n);
        for (unsigned j = 0; j < cells.size(); ++j)
            verify(cells[j], seed + (j < first ? j : j + last - first));
    }
    puts("00a84090_TEST PASS 4096 cases");
    return 0;
}
