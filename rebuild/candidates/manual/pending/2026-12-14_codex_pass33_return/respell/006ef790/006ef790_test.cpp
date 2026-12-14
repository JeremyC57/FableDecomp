#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThingCreatureBase;
namespace std {
typedef map<unsigned __int64,CThingCreatureBase*>::const_iterator AttackerIterator;
template<> AttackerIterator& AttackerIterator::operator++();
}

#include <stdio.h>
typedef std::_Rb_tree_node_base Node;
static void connect(Node* tree,int low,int high,Node*& link,Node* parent)
{
    if (low==high) { link=0; return; }
    int mid=(low+high)/2;
    link=&tree[mid]; link->_M_parent=parent;
    connect(tree,low,mid,link->_M_left,link);
    connect(tree,mid+1,high,link->_M_right,link);
}
int main()
{
    Node tree[127],head;
    for (int n=1;n<=127;++n) {
        connect(tree,0,n,head._M_parent,&head);
        head._M_left=tree;
        head._M_right=tree+n-1;
        for (int k=0;k<n;++k) {
            std::AttackerIterator it;
            it._M_node=tree+k;
            if (&++it!=&it || it._M_node!=(k+1==n?&head:tree+k+1)) return 1;
        }
    }
    puts("006ef790_TEST PASS 8128 balanced successors");
    return 0;
}
