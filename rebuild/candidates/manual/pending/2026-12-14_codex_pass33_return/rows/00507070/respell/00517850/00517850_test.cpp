#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
class CStaticMapGenerationVisibiilityInfo {public:struct CMapDesc {~CMapDesc();};};
struct Node {long color;Node *parent,*left,*right;long key;};
struct Storage {unsigned guard;Node* head;unsigned count;unsigned compare;unsigned final;};
static unsigned seed;
static Node* tree(unsigned n,Node* parent){
    if(!n)return 0;Node* node=static_cast<Node*>(malloc(sizeof(Node)));assert(node);
    seed=seed*1664525u+1013904223u;unsigned left=seed%n;
    node->color=seed&1;node->parent=parent;node->left=tree(left,node);node->right=tree(n-left-1,node);node->key=seed;return node;
}
int main(){unsigned total=0;for(unsigned k=0;k<8192;++k){seed=k+37;unsigned n=(k%4)?(k%33):0;Storage s;s.guard=s.final=seed;s.compare=0x9231625;s.count=n;
    s.head=(n||k&1)?static_cast<Node*>(malloc(sizeof(Node))):0;
    if(s.head){s.head->color=0;s.head->parent=tree(n,s.head);s.head->left=s.head->right=s.head;}
    unsigned guard=s.guard;reinterpret_cast<CStaticMapGenerationVisibiilityInfo::CMapDesc*>(&s.head)->~CMapDesc();
    assert(s.guard==guard&&s.final==guard&&s.compare==0x9231625&&!s.count);total+=n;
}
printf("8192 native map descriptor destruction cases, %u randomized tree nodes\n00517850_TEST PASS\n",total);return 0;}
