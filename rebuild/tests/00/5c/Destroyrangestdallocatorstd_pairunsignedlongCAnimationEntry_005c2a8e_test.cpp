// Behaviour test for std::__destroy_aux<NInventory::CCategory*> (0x005C2A8E): every element of [first, last) is destroyed in order, a
// 0x2C-byte stride (sizeof NInventory::CCategory); an empty range destroys nothing. Self-contained model of the STLport loop.
#include <cstdio>
#include <new>
static int g_order[8]; static int g_n;
struct Category { long id; unsigned char rest[0x28]; ~Category() { g_order[g_n++] = id; } };
static void destroy_aux(Category* first, Category* last) { for (; first != last; ++first) first->~Category(); }
int main()
{
    static unsigned char raw[3 * sizeof(Category)];
    Category* p = reinterpret_cast<Category*>(raw);
    for (int i = 0; i < 3; ++i) { new (p + i) Category; p[i].id = 10 + i; }
    destroy_aux(p, p + 3);
    destroy_aux(p, p);
    if (sizeof(Category) == 0x2c && g_n == 3 && g_order[0] == 10 && g_order[1] == 11 && g_order[2] == 12) {
        std::printf("DESTROYRANGE_OK\n");
        return 0;
    }
    std::printf("FAIL n=%d\n", g_n);
    return 1;
}
