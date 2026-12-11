#include <stdio.h>
#include <stdlib.h>
struct Node { unsigned char colour; unsigned char unused[3]; Node* parent; Node* left; Node* right; unsigned long value; };
struct Tree { Node* head; unsigned long count; unsigned long comparator_storage; };
extern "C" Tree* __fastcall constructTree(Tree*,void*, const char*,const char*);
#pragma comment(linker,"/alternatename:@constructTree@16=??0?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAE@ABU?$less@K@1@ABV?$allocator@K@1@@Z")
int main() {
    char compare=0, allocator=0;
    for(unsigned i=0;i<128;++i) {
        Tree tree={0,i+1,0};
        if(constructTree(&tree,0,&compare,&allocator)!=&tree) return 2;
        Node* n=tree.head;
        if(!n || n->colour || n->parent || n->left!=n || n->right!=n || tree.count) return 3;
        free(n);
    }
    puts("00A394D0 PASS (128 red sentinel initializations)");
    return 0;
}
