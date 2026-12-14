#define FABLE_TEST_LINK_SUBJECT
#include <new>
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavQuadTree.h"
typedef CNavQuadTree::CNavigationLayer Layer;

typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64,Lines> Group;
namespace std {
template<> void FABLE_FASTCALL __destroy_aux(Layer*,Layer*,const __false_type&);
}

int main() {
    assert(sizeof(Layer)==40);
    for (unsigned seed=0;seed<4096;++seed) {
        union { unsigned long align; unsigned char buf[8*sizeof(Layer)]; } storage;
        Layer* first=reinterpret_cast<Layer*>(&storage);
        for (unsigned i=0;i<8;++i) {
            Layer& item=*new(first+i) Layer;
            CANavQuadTreeNode* node=0;
            for (unsigned j=0;j<(seed+i)%5;++j) item.Nodes.push_back(node);
            Lines lines;
            for (unsigned j=0;j<(seed+2*i)%4;++j) {
                C2DLineF line;
                line.Point1.X=float(i); line.Point1.Y=float(j);
                line.Point2.X=-float(i); line.Point2.Y=-float(j);
                lines.push_back(line);
                item.LineLists.push_back(lines);
            }
            for (unsigned j=0;j<(seed+3*i)%3;++j) {
                Group g(seed+i+j,lines);
                item.SwitchableLineLists.push_back(g);
            }
        }
        unsigned lo=seed%5,hi=lo+(seed/5)%(9-lo);
        std::__destroy_aux(first+lo,first+hi,std::__false_type());
        for (unsigned k=0;k<8;++k) {
            if (k>=lo && k<hi) continue;
            Layer& item=first[k];
            assert(item.Nodes.size()==(seed+k)%5);
            assert(item.LineLists.size()==(seed+2*k)%4);
            assert(item.SwitchableLineLists.size()==(seed+3*k)%3);
            for (unsigned j=0;j<item.LineLists.size();++j) {
                assert(item.LineLists[j].size()==j+1);
                assert(item.LineLists[j].front().Point1.X==float(k));
            }
            for (unsigned j=0;j<item.SwitchableLineLists.size();++j) {
                assert(item.SwitchableLineLists[j].first==seed+k+j);
                assert(item.SwitchableLineLists[j].second.size()==item.LineLists.size());
            }
            item.~Layer();
        }
    }
    puts("00a85930_TEST PASS 4096 layer lifetimes");
    return 0;
}
