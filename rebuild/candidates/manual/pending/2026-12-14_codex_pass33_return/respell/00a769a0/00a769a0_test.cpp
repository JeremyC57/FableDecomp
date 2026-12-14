#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavQuadTree.h"

typedef std::vector<CANavQuadTreeNode*> Cells;
typedef void (CNavQuadTree::*Method)(Cells&) const;
static Method connect;
template<Method member> struct Fixture {
    struct Init { Init() { connect=member; } };
    static Init init;
};
template<Method member> typename Fixture<member>::Init Fixture<member>::init;
template struct Fixture<&CNavQuadTree::CalculateNeighbours>;

static unsigned width, next_cell, expected, horizontal, vertical;
static Cells* active;
struct Cell {
    virtual void unused00() { assert(false); }
    virtual void unused01() { assert(false); }
    virtual void unused02() { assert(false); }
    virtual void unused03() { assert(false); }
    virtual void unused04() { assert(false); }
    virtual void unused05() { assert(false); }
    virtual void unused06() { assert(false); }
    virtual void unused07() { assert(false); }
    virtual void unused08() { assert(false); }
    virtual void unused09() { assert(false); }
    virtual void unused10() { assert(false); }
    virtual void unused11() { assert(false); }
    virtual void unused12() { assert(false); }
    virtual void unused13() { assert(false); }
    virtual void unused14() { assert(false); }
    virtual void unused15() { assert(false); }
    virtual void unused16() { assert(false); }

    virtual void SetUpNeighbours(ENavQuadTreeNeighbours direction,CANavQuadTreeNode* other)
    {
        assert(next_cell && (*active)[next_cell-1]==reinterpret_cast<CANavQuadTreeNode*>(this));
        if (int(direction)==2) {
            assert(expected & 2);
            assert(other==(*active)[next_cell]);
            expected &= ~2U;
            ++horizontal;
        } else {
            assert(int(direction)==1 && expected==1);
            assert(other==(*active)[next_cell-width-1]);
            expected=0;
            ++vertical;
        }
    }
    virtual void CalculateChildrenNeighbours()
    {
        assert(!expected && next_cell<active->size());
        assert((*active)[next_cell]==reinterpret_cast<CANavQuadTreeNode*>(this));
        ++next_cell;
        expected=(next_cell%width ? 2U : 0U) | (next_cell>width ? 1U : 0U);
    }
};
int main()
{
    Cell nodes[1024];
    union { unsigned long align; unsigned char bytes[sizeof(CNavQuadTree)]; } tree;
    CNavQuadTree* world=reinterpret_cast<CNavQuadTree*>(&tree);
    assert(connect);
    unsigned count=0;
    for (width=1;width<=32;++width) {
        for (unsigned height=0;height<=32;++height) {
            memset(&tree,0,sizeof tree);
            world->MapWidth=32.0f*width;
            Cells cells;
            active=&cells;
            for (unsigned i=0;i<width*height;++i)
                cells.push_back(reinterpret_cast<CANavQuadTreeNode*>(&nodes[i]));
            next_cell=expected=horizontal=vertical=0;
            (world->*connect)(cells);
            assert(next_cell==width*height && !expected);
            assert(horizontal==height*(width-1));
            assert(vertical==(height ? width*(height-1) : 0));
            ++count;
        }
    }
    printf("00a769a0_TEST PASS %u grids\n",count);
    return 0;
}
