#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CNAVQUADTREE_UPDATELINES
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
#include "engine/CNavQuadTree.h"
#include "engine/C2DBoxI.h"

inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CNavQuadTree::~CNavQuadTree() {}

typedef std::list<C2DLineF> CellLines;
namespace std {
template<class T, class Alloc>
inline typename list<T,Alloc>::iterator list<T,Alloc>::erase(iterator first, iterator last)
{
    while (first != last) erase(first++);
    return last;
}
template CellLines& list<C2DLineF>::operator=(const CellLines&);
}

typedef std::vector<CellLines> LineLists;
typedef std::vector<C2DLineF> Lines;
template void std::vector<std::list<C2DLineF> >::resize(unsigned int);
typedef void (CNavQuadTree::*Initialiser)(LineLists&, const Lines&) const;
typedef void (CNavQuadTree::*Updater)(LineLists&, const Lines&, const C2DBoxI&) const;
static Initialiser initialise;
static Updater updater;
static LineLists* expected_lists;
static Lines* expected_lines;
static long width, height;
static unsigned calls;

inline void CNavQuadTree::UpdateLines(LineLists& lists, const Lines& lines, const C2DBoxI& area) const
{
    assert(&lists == expected_lists && &lines == expected_lines);
    assert(area.TLX == 0 && area.TLY == 0 && area.BRX == width && area.BRY == height);
    assert(lists.size() == (unsigned long)(width * height));
    ++calls;
}

template<Initialiser member, Updater dependency> struct Fixture {
    struct Init { Init() { initialise = member; updater = dependency; } };
    static Init init;
};
template<Initialiser m, Updater u> typename Fixture<m, u>::Init Fixture<m, u>::init;
template struct Fixture<&CNavQuadTree::InitialiseLines, &CNavQuadTree::UpdateLines>;

int main()
{
    CNavQuadTree instance;
    CNavQuadTree* tree = &instance;
    LineLists lists;
    Lines input;
    C2DLineF line;
    line.Point1 = C2DVector(17.0f, 3.0f);
    line.Point2 = C2DVector(23.0f, 5.0f);
    input.push_back(line);
    expected_lists = &lists;
    expected_lines = &input;
    assert(initialise && updater);
    for (int i = 0; i < 4096; ++i) {
        float w = (float)((i * 31) % 131) + 0.75f;
        float h = (float)((i * 97) % 139) + 0.25f;
        tree->MapWidth = w;
        tree->MapHeight = h;
        width = (long)w / 8;
        height = (long)h / 8;
        bool preserve_first = !lists.empty() && width && height;
        if (!lists.empty() && lists.front().empty()) lists.front().push_back(line);
        (tree->*initialise)(lists, input);
        assert(calls == (unsigned)i + 1 && input.size() == 1 && input.front().Point1.X == 17.0f);
        if (preserve_first) assert(!lists.front().empty() && lists.front().front().Point1.X == 17.0f);
        for (unsigned j = 1; j < lists.size(); ++j) assert(lists[j].empty());
    }
    puts("00a7a5e0_TEST PASS 4096 grid sizes");
    return 0;
}
