#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CVECTORMAP_SETDIRTY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"

typedef CNavQuadTree::CNavigationLayer Layer;
typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64, Lines> Entry;

namespace std {
template<> void vector<Layer>::_M_insert_overflow(Layer*, const Layer&, const __false_type&, unsigned int, bool);
}

class Values : public std::vector<Layer> {
public:
    explicit Values(unsigned n) : std::vector<Layer>(n) {}
    void grow(unsigned pos, unsigned count, const Layer& value, bool at_end)
    {
        Layer* position = pos ? begin() + pos : begin();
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

static unsigned long node_tags[17];
static CANavQuadTreeNode* marker(unsigned id)
{
    return reinterpret_cast<CANavQuadTreeNode*>(&node_tags[id % 17]);
}

static void fill_layer(Layer& layer, unsigned id)
{
    for (unsigned i = 0; i < id % 4; ++i)
        layer.Nodes.push_back(marker(id + i));
    for (unsigned j = 0; j < id % 3; ++j) {
        Lines value;
        populate(value, id + j);
        layer.LineLists.push_back(value);
    }
    for (unsigned k = 0; k < (id / 3) % 3; ++k) {
        Entry entry;
        fill_entry(entry, id + k);
        layer.SwitchableLineLists.push_back(entry);
    }
    layer.SwitchableLineLists.SetDirty((id & 1) != 0);
}

static void check_layer(const Layer& layer, unsigned id)
{
    assert(layer.Nodes.size() == id % 4);
    assert(layer.LineLists.size() == id % 3);
    assert(layer.SwitchableLineLists.size() == (id / 3) % 3);
    for (unsigned i = 0; i < layer.Nodes.size(); ++i)
        assert(layer.Nodes[i] == marker(id + i));
    for (unsigned j = 0; j < layer.LineLists.size(); ++j)
        verify(layer.LineLists[j], id + j);
    for (unsigned k = 0; k < layer.SwitchableLineLists.size(); ++k)
        check_entry(layer.SwitchableLineLists[k], id + k);
    const unsigned char* map = reinterpret_cast<const unsigned char*>(&layer.SwitchableLineLists);
    assert(map[13] == (id & 1));
}

int main()
{
    assert(sizeof(Layer) == 40 && sizeof(Entry) == 16 && sizeof(Lines) == 4);
    for (unsigned seed = 0; seed < 4096; ++seed) {
        unsigned n = seed % 9, count = 1 + (seed / 9) % 11;
        Values values(n);
        for (unsigned i = 0; i < n; ++i) fill_layer(values[i], seed + i);
        bool at_end = (seed & 2) != 0;
        unsigned pos = at_end ? n : (seed / 11) % (n + 1);
        unsigned source = n && (seed & 1) ? (seed / 19) % n : 31;
        Layer external;
        fill_layer(external, seed + 31);
        values.grow(pos, count, source == 31 ? external : values[source], at_end);
        assert(values.size() == n + count);
        assert(values.capacity() == n + (count > n ? count : n));
        for (unsigned j = 0; j < n + count; ++j) {
            unsigned original = j < pos ? j : (j < pos + count ? source : j - count);
            check_layer(values[j], seed + original);
        }
        check_layer(external, seed + 31);
    }
    puts("00a85b90_TEST PASS 4096 cases");
    return 0;
}
