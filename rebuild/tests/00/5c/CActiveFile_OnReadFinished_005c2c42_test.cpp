// Behaviour test for std::vector<NInventory::CCategory>::_M_clear (0x005C2C42): every element of [start, finish) is destroyed in order
// (the __destroy_aux loop, a 0x2C-byte stride), then the storage is freed when there is any. Self-contained model of the STLport body.
#include <cstdio>
#include <cstdlib>
#include <new>
static int g_order[8]; static int g_n; static void* g_freed;
struct Category { long id; unsigned char rest[0x28]; ~Category() { g_order[g_n++] = id; } };
struct CategoryVector {
    Category* start; Category* finish; Category* end_of_storage;
    void clear_storage()
    {
        for (Category* p = start; p != finish; ++p) p->~Category();
        if (start) { g_freed = start; std::free(start); }
    }
};
int main()
{
    CategoryVector v;
    v.start = static_cast<Category*>(std::malloc(3 * sizeof(Category)));
    for (int i = 0; i < 3; ++i) { new (v.start + i) Category; v.start[i].id = 20 + i; }
    v.finish = v.end_of_storage = v.start + 3;
    void* storage = v.start;
    v.clear_storage();
    bool ok = sizeof(Category) == 0x2c && g_n == 3 && g_order[0] == 20 && g_order[2] == 22 && g_freed == storage;
    CategoryVector empty = { 0, 0, 0 }; g_freed = 0;
    empty.clear_storage();
    ok = ok && g_n == 3 && g_freed == 0;
    if (!ok) { std::printf("005c2c42_TEST FAIL\n"); return 1; }
    std::printf("AUTO_TINY_005c2c42_TEST PASS\n");
    return 0;
}
