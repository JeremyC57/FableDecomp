// Link test for 0x00A84FB0: the source object's vector<pair<unsigned __int64, list<C2DLineF> > >::push_back copy-
// constructs in place while there is room and calls _M_insert_overflow(finish, x, tag, 1, true) when full; the pair copy
// constructor (0x00A825D0) and _M_insert_overflow (0x00A84C20) are supplied here.
//
// Test taken from the Codex pass 33 unit rows/00a7a8d0/respell/00a84fb0: the landed test does not link or pass against the respelt object. The comments above are the landed test's.
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64, Lines> Entry;

template void std::vector<Entry>::_M_insert_overflow(Entry*, const Entry&, const std::__false_type&, unsigned int, bool);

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

static unsigned __int64 key(unsigned id)
{
    return (static_cast<unsigned __int64>(id + 1) << 40) + id;
}

static void fill_entry(Entry& entry, unsigned id)
{
    entry.first = key(id);
    populate(entry.second, id);
}

static void check_entry(const Entry& entry, unsigned id)
{
    assert(entry.first == key(id));
    verify(entry.second, id);
}

int main()
{
    assert(sizeof(Entry) == 16 && sizeof(Lines) == 4);
    for (unsigned seed = 0; seed < 4096; ++seed) {
        std::vector<Entry> values;
        unsigned n = 1 + seed % 14;
        for (unsigned i = 0; i < n; ++i) {
            Entry source;
            fill_entry(source, seed + i);
            values.push_back(source);
            populate(source.second, 1);
            assert(values.size() == i + 1);
            check_entry(values.back(), seed + i);
        }
        unsigned source_index = (seed / 3) % n;
        values.push_back(values[source_index]);
        assert(values.size() == n + 1);
        check_entry(values.back(), seed + source_index);
        populate(values.back().second, 1);
        for (unsigned j = 0; j < n; ++j) check_entry(values[j], seed + j);
    }
    puts("00a84fb0_TEST PASS 4096 cases");
    return 0;
}
