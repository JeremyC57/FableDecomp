#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;

namespace std {
template<class T, class Alloc>
inline typename list<T,Alloc>::iterator list<T,Alloc>::erase(iterator first, iterator last)
{
    while (first != last) erase(first++);
    return last;
}
template Lines& list<C2DLineF>::operator=(const Lines&);
}

namespace std {
template<> void FABLE_FASTCALL fill(Lines*, Lines*, const Lines&);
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
        Lines cells[10];
        for (unsigned i = 0; i < 10; ++i) populate(cells[i], seed + i);
        unsigned first = seed % 11, last = first + (seed / 11) % (11 - first);
        unsigned source = (seed / 121) % 10;
        std::fill(cells + first, cells + last, cells[source]);
        for (unsigned j = 0; j < 10; ++j)
            verify(cells[j], seed + (first <= j && j < last ? source : j));
        populate(cells[source], 1);
        for (unsigned k = first; k < last; ++k)
            if (k != source) verify(cells[k], seed + source);
    }
    puts("00a82620_TEST PASS 4096 cases");
    return 0;
}
