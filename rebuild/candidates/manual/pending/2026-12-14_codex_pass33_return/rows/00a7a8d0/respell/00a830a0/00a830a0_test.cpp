#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64, Lines> Entry;

namespace std {
template<> Entry* FABLE_FASTCALL __uninitialized_fill_n(Entry*, unsigned int, const Entry&, const __false_type&);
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
        Entry source;
        fill_entry(source, seed);
        unsigned count = (seed / 5) % 11;
        std::allocator<Entry> allocator;
        Entry* output = allocator.allocate(10);
        Entry* end = std::__uninitialized_fill_n(output, count, source, std::__false_type());
        assert(end == output + count);
        check_entry(source, seed);
        populate(source.second, 1);
        for (unsigned j = 0; j < count; ++j) {
            check_entry(output[j], seed);
            output[j].~Entry();
        }
        allocator.deallocate(output, 10);
    }
    puts("00a830a0_TEST PASS 4096 cases");
    return 0;
}
