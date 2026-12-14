#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include "engine/EThreadedFilePriority.h"
#include "engine/CCountedPointer.h"
#ifdef FABLE_TEST_WITH_FIND
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL
#else
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#endif
#include "stlport/fable_map.h"
long StaticMapLoadingPriority;
static int calls;
static long requested;
class CBankFileAsyncData {
public:
    void ChangeLoadingPriority(EThreadedFilePriority level) { ++calls; requested=level; }
};
class CEngineStaticMapFileBlockManager {
public:
    struct CFileBlock {
        long RefCount;
        bool LowPriority;
        CCountedPointer<CBankFileAsyncData> LoadingData;
    };
    void* prefix[2];
    std::map<long,CFileBlock> Blocks;
    void SetBlockToHighPriority(long);
};
typedef CEngineStaticMapFileBlockManager::CFileBlock Block;
typedef std::pair<const long,Block> Pair;
typedef std::_Rb_tree_node<Pair> Node;
// Construct the test tree directly. All five levels are black and completely filled.
static Node* fill(std::_Rb_tree_node_base* parent,int lo,int hi,CBankFileAsyncData* read)
{
    if (lo>hi) return 0;
    int mid=(lo+hi)/2;
    Node* node=(Node*)malloc(sizeof(Node));
    Block b;
    b.RefCount=mid+16; b.LowPriority=true; b.LoadingData.Data=read;
    new (&node->_M_value_field) Pair(mid,b);
    node->_M_color=true;
    node->_M_parent=parent;
    node->_M_left=fill(node,lo,mid-1,read);
    node->_M_right=fill(node,mid+1,hi,read);
    return node;
}
static void release(std::_Rb_tree_node_base* p)
{
    if (!p) return;
    release(p->_M_left);
    release(p->_M_right);
    static_cast<Node*>(p)->_M_value_field.~Pair();
    free(p);
}
int main()
{
    CBankFileAsyncData read;
    CEngineStaticMapFileBlockManager manager;
    read.ChangeLoadingPriority(THREADED_FILE_PRIORITY_NORMAL);
    std::_Rb_tree_node_base* header=manager.Blocks.end()._M_node;
    header->_M_parent=fill(header,-15,15,&read);
    header->_M_left=header->_M_right=header->_M_parent;
    while(header->_M_left->_M_left) header->_M_left=header->_M_left->_M_left;
    while(header->_M_right->_M_right) header->_M_right=header->_M_right->_M_right;
    for(int i=0;i<8192;++i) {
        long key=(i*7)%31-15;
        CEngineStaticMapFileBlockManager::CFileBlock& b=manager.Blocks.find(key)->second;
        b.LowPriority=(i&1)!=0;
        StaticMapLoadingPriority=1+(i%6);
        calls=0; requested=0;
        manager.SetBlockToHighPriority(key);
        manager.SetBlockToHighPriority(key);
        if(b.LowPriority || calls!=(i&1) || b.RefCount!=key+16 || b.LoadingData.Data!=&read) return 1;
        if(requested!=((i&1)?StaticMapLoadingPriority:0)) return 1;
    }
    release(header->_M_parent);
    header->_M_parent=0;
    header->_M_left=header->_M_right=header;
    puts("00be0420_TEST PASS 8192 priority transitions");
    return 0;
}
