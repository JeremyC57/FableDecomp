#include <stdlib.h>
struct Node { unsigned char color, pad[3]; Node* parent; Node* left; Node* right; };
struct Map { Node* h; unsigned long n; unsigned long c; };
extern "C" Map* __fastcall M(Map* s) { Node* h = (Node*)malloc(0x18); s->h = h; s->n = 0; h->color = 0; h->parent = 0; h->left = h; h->right = h; ((char*)&s->c)[1] = 0; return s; }
#pragma comment(linker, "/alternatename:??0?$map@W4EOpinionReactionType@@_NU?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAE@XZ=@M@4")
