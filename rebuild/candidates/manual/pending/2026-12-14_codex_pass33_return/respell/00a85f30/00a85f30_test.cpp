#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include <stdio.h>
#include <assert.h>
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavQuadTree.h"
typedef CNavQuadTree::CNavigationLayer Layer;

#ifndef FABLE_PASS33_LAYER_NATIVE
namespace std {
template void vector<Layer>::resize(unsigned int,const Layer&);
}
#endif
int main()
{
    assert(sizeof(Layer)==40);
    std::vector<Layer> layers;
    for(unsigned seed=0;seed<4096;++seed) {
        unsigned old=layers.size(), next=(seed*7+seed/13)%17;
        layers.resize(next);
        assert(layers.size()==next);
        for (unsigned i=0;i<next;++i) {
            Layer& layer=layers[i];
            if (i>=old) {
                assert(layer.Nodes.empty() && layer.LineLists.empty() && layer.SwitchableLineLists.empty());
                CANavQuadTreeNode* p=0;
                layer.Nodes.push_back(p);
                std::list<C2DLineF> lines;
                C2DLineF line;
                line.Point1.X=float(i); line.Point1.Y=0;
                line.Point2.X=0; line.Point2.Y=float(i);
                lines.push_back(line);
                layer.LineLists.push_back(lines);
                layer.SwitchableLineLists.push_back(std::pair<unsigned __int64,std::list<C2DLineF> >(i,lines));
            }
            assert(layer.Nodes.size()==1 && !layer.Nodes[0]);
            assert(layer.LineLists.size()==1 && layer.LineLists[0].front().Point1.X==float(i));
            assert(layer.SwitchableLineLists.size()==1 && layer.SwitchableLineLists[0].first==i);
            assert(layer.SwitchableLineLists[0].second.front().Point2.Y==float(i));
        }
    }
    puts("00a85f30_TEST PASS 4096 layer resizes");
    return 0;
}
