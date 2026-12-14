#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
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
        unsigned n = 1 + seed % 13, capacity = n + (seed / 13) % 8;
        unsigned pos = (seed / 7) % (n + 1), count = (seed / 31) % 10;
        unsigned source = (seed / 17) % n;
        Cells cells(capacity);
        while (cells.size() > n) cells.pop_back();
        for (unsigned i = 0; i < n; ++i) populate(cells[i], seed + i);
        Lines* start = cells.begin();
        cells._M_fill_insert(start + pos, count, cells[source]);
        assert(cells.size() == n + count);
        if (n + count <= capacity) assert(cells.begin() == start && cells.capacity() == capacity);
        else assert(cells.capacity() == n + (count > n ? count : n));
        for (unsigned j = 0; j < n + count; ++j) {
            unsigned original = j < pos ? j : (j < pos + count ? source : j - count);
            verify(cells[j], seed + original);
        }
        if (count) {
            populate(cells[pos], 1);
            verify(cells[source < pos ? source : source + count], seed + source);
        }
    }
    puts("00a84690_TEST PASS 4096 cases");
    return 0;
}
