// Behaviour test for std::vector<NInventory::CCategory>::~vector (0x005C2C1F): the elements are destroyed first (the range destroy),
// then the storage is freed only when allocated. Self-contained model of the STLport destructor.
#include <cstdio>
#include <cstdlib>
#include <new>
static int g_destroyed; static int g_frees;
struct Category { unsigned char body[0x2c]; ~Category() { ++g_destroyed; } };
struct CategoryVector {
    Category* start; Category* finish; Category* end_of_storage;
    ~CategoryVector()
    {
        for (Category* p = start; p != finish; ++p) p->~Category();
        if (start) { std::free(start); ++g_frees; }
    }
};
int main()
{
    {
        CategoryVector v;
        v.start = static_cast<Category*>(std::malloc(2 * sizeof(Category)));
        new (v.start) Category; new (v.start + 1) Category;
        v.finish = v.start + 2; v.end_of_storage = v.finish;
    }
    if (g_destroyed != 2 || g_frees != 1) return 1;
    { CategoryVector empty = { 0, 0, 0 }; }
    if (g_destroyed != 2 || g_frees != 1) return 1;
    std::printf("AUTO_TINY_005c2c1f_TEST PASS\n");
    return 0;
}
