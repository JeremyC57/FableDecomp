// Behaviour test for std::__copy_ptrs<const NInventory::CItem*, NInventory::CItem*> (0x005C1474): a non-trivially assigned 20-byte element
// range is copied element by element through operator= (the __copy loop it forwards to) and the end of the destination is returned.
// Self-contained model of the STLport forwarding.
#include <cstdio>
static int g_assigns;
struct Item { long ItemType, NumberOfItems, PerItem[2], AverageBoughtPrice;
    Item& operator=(const Item& o) { ItemType = o.ItemType; NumberOfItems = o.NumberOfItems; PerItem[0] = o.PerItem[0]; PerItem[1] = o.PerItem[1];
        AverageBoughtPrice = o.AverageBoughtPrice; ++g_assigns; return *this; } };
struct RandomAccessTag { };
static Item* copy_loop(const Item* first, const Item* last, Item* result, const RandomAccessTag&, int*)
{
    for (int n = (int)(last - first); n > 0; --n, ++result, ++first) *result = *first;
    return result;
}
static Item* copy_ptrs(const Item* first, const Item* last, Item* result) { return copy_loop(first, last, result, RandomAccessTag(), 0); }
int main()
{
    Item src[3] = { { 1, 2, { 0, 0 }, 3 }, { 4, 5, { 0, 0 }, 6 }, { 7, 8, { 0, 0 }, 9 } }, dst[3] = { { 0 } };
    Item* end = copy_ptrs(src, src + 3, dst);
    if (sizeof(Item) != 20 || end != dst + 3 || g_assigns != 3 || dst[2].AverageBoughtPrice != 9 || copy_ptrs(src, src, dst) != dst) {
        std::printf("005c1474_TEST FAIL\n"); return 1;
    }
    std::printf("005c1474_TEST PASS\n");
    return 0;
}
