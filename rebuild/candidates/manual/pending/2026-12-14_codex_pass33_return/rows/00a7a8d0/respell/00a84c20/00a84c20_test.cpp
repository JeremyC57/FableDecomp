#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64, Lines> Entry;

class Values : public std::vector<Entry> {
public:
    explicit Values(unsigned n) : std::vector<Entry>(n) {}
    void grow(unsigned pos, unsigned count, const Entry& value, bool at_end)
    {
        Entry* position = pos ? begin() + pos : begin();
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
        unsigned n = seed % 9, count = 1 + (seed / 9) % 11;
        Values values(n);
        for (unsigned i = 0; i < n; ++i) fill_entry(values[i], seed + i);
        bool at_end = (seed & 2) != 0;
        unsigned pos = at_end ? n : (seed / 11) % (n + 1);
        unsigned source = n && (seed & 1) ? (seed / 19) % n : 31;
        Entry external;
        fill_entry(external, seed + 31);
        values.grow(pos, count, source == 31 ? external : values[source], at_end);
        assert(values.size() == n + count);
        assert(values.capacity() == n + (count > n ? count : n));
        for (unsigned j = 0; j < n + count; ++j) {
            unsigned original = j < pos ? j : (j < pos + count ? source : j - count);
            check_entry(values[j], seed + original);
        }
        check_entry(external, seed + 31);
    }
    puts("00a84c20_TEST PASS 4096 cases");
    return 0;
}
