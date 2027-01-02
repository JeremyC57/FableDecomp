// Behaviour test of 0x00A2D050, the constructor of CMeshBankStateBlock::CAnimationStateBlock, run on the row's own object.
// Expected from the code of Fable.exe: an empty set. The header node has 20 bytes: colour red, no parent, left and right are the node itself; the count is 0 and the block has 8 bytes.
#include <cstdio>
#include <malloc.h>
#include <cstring>
struct Node { bool Black; Node* Parent; Node* Left; Node* Right; void* Value; };
extern "C" void __fastcall StubString(void*) { printf("a string is destroyed\n"); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StubString@4")
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0CAnimationStateBlock@CMeshBankStateBlock@@QAE@XZ")
int main()
{
    int g_fails = 0;
    for (int run = 0; run < 3; ++run) {
        unsigned long words[4]; memset(words, 0x5A, sizeof words); void* dirty = malloc(20); memset(dirty, 0xFF, 20); free(dirty);   // the node comes from a block that was in use
        char* level = (char*)_alloca(16); void* result = Function(&words[1]); if (level - (char*)_alloca(16) != 16) ++g_fails;
        Node* n = (Node*)words[1]; if (result != &words[1] || words[0] != 0x5A5A5A5A || words[2] != 0 || words[3] != 0x5A5A5A5A || _msize(n) != 20 || n->Black || n->Parent || n->Left != n || n->Right != n) { ++g_fails; printf("run %d: count %lu, size %u\n", run, words[2], (unsigned)_msize(n)); }
        free(n);
    }
    printf(g_fails ? "00a2d050_TEST FAIL\n" : "00a2d050_TEST PASS\n"); return g_fails ? 1 : 0;
}
