#include <stdlib.h>
struct Node { unsigned long color; Node* parent; Node* left; Node* right; };
extern "C" void __fastcall M(void* s, void*, Node* x) { if (x) { Node* r = x->right; Node* y = x->left; free(x); M(s,0,r); M(s,0,y); } }
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@W4EOpinionDeedType@@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@U?$less@W4EOpinionDeedType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@2@@Z=@M@12")
