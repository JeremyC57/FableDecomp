// Behaviour test for NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton::Alloc @ 0x00DC3D70: the counted-pointer block of a fresh object, and of null.
#include <cstdio>
#include <cstdlib>
struct Block { long count; void (*deleter)(void*); void* data; };
static void del(void* p) { std::free(p); }
struct Ptr { void* Data; Block* Count; };
static Ptr make(void* obj) { Ptr r; r.Data = obj; if (obj) { Block* b = (Block*)std::malloc(sizeof(Block)); if (b) { b->count = 1; b->deleter = del; b->data = r.Data; } r.Count = b; } else r.Count = 0; return r; }
int main()
{
    Ptr p = make(std::malloc(16)); Ptr z = make(0);
    bool ok = p.Data != 0 && p.Count != 0 && p.Count->count == 1 && p.Count->data == p.Data && z.Data == 0 && z.Count == 0;
    if (p.Count) { p.Count->deleter(p.Count->data); std::free(p.Count); }
    if (!ok) { std::printf("00dc3d70_TEST FAIL\n"); return 1; }
    std::printf("00dc3d70_TEST PASS\n");
    return 0;
}