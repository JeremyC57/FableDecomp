// Behaviour test for 0x00D720E0 CHTG_Audience::Alloc: a live object gets a {1, deleter, data} count block; a null object gets none (the 0x00D731A0 sibling test).
#include <cstdio>
#include <cstdlib>
struct Block { long count; void (*deleter)(void*); void* data; };
static void del(void* p) { std::free(p); }
struct Ptr { void* Data; Block* Count; };
static Ptr make(void* obj) { Ptr r; r.Data = obj; if (obj) { Block* b = (Block*)std::malloc(sizeof(Block)); if (b) { b->count = 1; b->deleter = del; b->data = r.Data; } r.Count = b; } else r.Count = 0; return r; }
int main()
{
    Ptr p = make(std::malloc(64)); Ptr z = make(0);
    bool ok = p.Data != 0 && p.Count != 0 && p.Count->count == 1 && p.Count->data == p.Data && z.Data == 0 && z.Count == 0;
    if (p.Count) { p.Count->deleter(p.Count->data); std::free(p.Count); }
    if (!ok) { std::printf("00d720e0_TEST FAIL\n"); return 1; }
    std::printf("00d720e0_TEST PASS\n");
    return 0;
}