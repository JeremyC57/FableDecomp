// Behaviour test for 0x00471CC5 std::vector<COpinionDeedReactionDef>::operator=(const vector&): grow (new block, old one cleared), shrink, fill in place, self assignment.
// Links with the row's object: operator= is declared only. _M_allocate_and_copy, _M_clear and the element's copy constructor, assignment and virtual destructor are counting stubs.
#include <stdio.h>

class COpinionDeedReactionDef {
public:
    COpinionDeedReactionDef() { }
    virtual ~COpinionDeedReactionDef();
    unsigned long Words[19];
    COpinionDeedReactionDef(const COpinionDeedReactionDef&);
    COpinionDeedReactionDef& operator=(const COpinionDeedReactionDef&);
};
typedef COpinionDeedReactionDef Element;
typedef char ElementSize[sizeof(Element) == 80 ? 1 : -1];
static int g_copied = 0, g_assigned = 0, g_destroyed = 0, g_allocated = 0, g_cleared = 0;
static const Element* g_gone[8];
Element::COpinionDeedReactionDef(const Element& other) { ++g_copied; Words[18] = other.Words[18]; }
Element& Element::operator=(const Element& other) { ++g_assigned; Words[18] = other.Words[18]; return *this; }
Element::~COpinionDeedReactionDef() { if (g_destroyed < 8) g_gone[g_destroyed] = this; ++g_destroyed; }

static Element g_block[3];
namespace std {
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    vector& operator=(const vector&);
protected:
    template <class _ForwardIter> _Tp* _M_allocate_and_copy(unsigned int, _ForwardIter, _ForwardIter);
    void _M_clear();
};
template <> vector<Element>& vector<Element>::operator=(const vector<Element>&);      // the row's object defines it
template <> template <> Element* vector<Element>::_M_allocate_and_copy<const Element*>(unsigned int n, const Element* first, const Element* last)
{
    ++g_allocated;
    if (n != 3 || last - first != 3) return 0;
    for (int i = 0; i < 3; ++i) g_block[i].Words[18] = first[i].Words[18];
    return g_block;
}
template <> void vector<Element>::_M_clear() { ++g_cleared; }
}

static bool Same(const std::vector<Element>& v, const Element* from, int n)
{
    if (v._M_finish - v._M_start != n) return false;
    for (int i = 0; i < n; ++i) if (v._M_start[i].Words[18] != from[i].Words[18]) return false;
    return true;
}
#define CHECK(c) if (!(c)) { printf("FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static Element data[3], other[5];
    std::vector<Element> source, target;
    for (int i = 0; i < 3; ++i) data[i].Words[18] = 100 + i;
    for (int j = 0; j < 5; ++j) other[j].Words[18] = 50 + j;
    source._M_start = data; source._M_finish = source._M_end_of_storage = data + 3;

    target._M_start = 0; target._M_finish = 0; target._M_end_of_storage = 0;      // grow: no room
    CHECK(&(target = source) == &target);
    CHECK(g_allocated == 1 && g_cleared == 1 && g_assigned == 0 && target._M_start == g_block && target._M_end_of_storage == g_block + 3 && Same(target, data, 3));

    target = target;                                                              // self assignment
    CHECK(g_allocated == 1 && g_cleared == 1 && g_assigned == 0 && g_copied == 0 && g_destroyed == 0);

    target._M_start = other; target._M_finish = target._M_end_of_storage = other + 5;   // shrink: three assigned, two destroyed
    target = source;
    CHECK(g_assigned == 3 && g_copied == 0 && g_destroyed == 2 && g_gone[0] == other + 3 && g_gone[1] == other + 4 && Same(target, data, 3));

    g_assigned = 0;                                                               // fill in place: one assigned, two copy-constructed
    target._M_finish = other + 1;
    target = source;
    CHECK(g_assigned == 1 && g_copied == 2 && g_destroyed == 2 && Same(target, data, 3) && target._M_end_of_storage == other + 5);
    CHECK(g_allocated == 1 && g_cleared == 1);

    printf("00471cc5_TEST PASS\n");
    return 0;
}
