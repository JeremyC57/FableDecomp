#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;

class Cells : public std::vector<Lines> {
public:
    void grow(unsigned pos, unsigned count, const Lines& value, bool at_end)
    {
        Lines* position = pos ? begin() + pos : begin();
        _M_insert_overflow(position, value, std::__false_type(), count, at_end);
    }
};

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
        Cells cells;
        unsigned n = seed % 14, count = 1 + (seed / 14) % 18;
        for (unsigned i = 0; i < n; ++i) {
            Lines value;
            populate(value, seed + i);
            cells.push_back(value);
        }
        Lines external;
        populate(external, seed + 31);
        bool at_end = (seed & 2) != 0;
        unsigned pos = at_end ? n : (seed / 11) % (n + 1);
        unsigned source = n && (seed & 1) ? (seed / 19) % n : 31;
        cells.grow(pos, count, source == 31 ? external : cells[source], at_end);
        assert(cells.size() == n + count);
        assert(cells.capacity() == n + (count > n ? count : n));
        populate(external, 1);
        for (unsigned j = 0; j < n + count; ++j) {
            unsigned original = j < pos ? j : (j < pos + count ? source : j - count);
            verify(cells[j], seed + original);
        }
    }
    puts("00a84270_TEST PASS 4096 cases");
    return 0;
}
