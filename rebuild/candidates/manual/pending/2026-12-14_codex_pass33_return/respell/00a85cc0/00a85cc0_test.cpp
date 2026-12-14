#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include <new>
#include <stdio.h>
#include <assert.h>
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DCOORDI_TOFLOAT
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_CNAVIGATIONPOSITION_CTORS
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CNavQuadTree.h"
typedef CNavQuadTree::CNavigationLayer NavigationLayer;

typedef CANavQuadTreeNode* Node;
typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64,Lines> LinePair;
namespace std {
// The three external assignment services are used by the in-place insert.
// Only Nodes contains data. Empty lists and maps must stay empty.
template<class T,class A> inline vector<T,A>& vector<T,A>::operator=(const vector<T,A>& rhs) {
    if (&rhs!=this) {
        this->~vector();
        new(this) vector(rhs);
    }
    return *this;
}
template vector<Node>& vector<Node>::operator=(const vector<Node>&);
template vector<Lines>& vector<Lines>::operator=(const vector<Lines>&);
template vector<LinePair>& vector<LinePair>::operator=(const vector<LinePair>&);
}
struct Layers : std::vector<NavigationLayer> {
    Layers(int n, int space) {
        _M_start=_M_finish=_M_end_of_storage.allocate(n+space+1);
        _M_end_of_storage._M_data=_M_start+n+space;
        for(int j=0;j<n;++j) {
            new(_M_finish) NavigationLayer;
            ++_M_finish;
        }
    }
};
int main() {
    unsigned long tags[12]={0};
    int cases=0;
    for(int n=0;n<=8;++n) for(int i=0;i<=n;++i)
    for(int extra=0;extra<=6;++extra) for(int count=0;count<=7;++count) {
        Layers data(n,extra);
        NavigationLayer value;
        Node marker=reinterpret_cast<Node>(&tags[10]);
        value.Nodes.push_back(marker); value.Nodes.push_back(0);
        for(int j=0;j<n;++j) data[j].Nodes.push_back(reinterpret_cast<Node>(tags+j));
        NavigationLayer* prior=data.begin();
        data._M_fill_insert(data.begin()+i,count,value);
        assert(data.size()==n+count);
        assert((data.begin()==prior)==(count<=extra));
        for(int j=0;j<n+count;++j) {
            NavigationLayer& r=data[j];
            assert(r.LineLists.empty() && r.SwitchableLineLists.empty());
            if(j<i || j>=i+count) {
                int index=(j<i)?j:j-count;
                assert(r.Nodes.size()==1 && r.Nodes[0]==reinterpret_cast<Node>(tags+index));
            } else {
                assert(r.Nodes.size()==2 && r.Nodes[0]==marker && !r.Nodes[1]);
                assert(r.Nodes.begin()!=value.Nodes.begin());
                r.Nodes[0]=0;
            }
        }
        assert(value.Nodes[0]==marker);
        ++cases;
    }
    printf("00a85cc0_TEST PASS %d inserts\n",cases);
    return 0;
}
