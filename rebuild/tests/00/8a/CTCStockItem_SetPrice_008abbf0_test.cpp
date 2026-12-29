// Links the row object: CTCStockItem::SetPrice: the price is kept, the price tag is told when this is its last handle, then let go.
#include <stdio.h>
#include <string.h>
struct Primitive { long refs; virtual void s0() { ++bad; } virtual void Destroy() { ++destroyed; } virtual void s2() { ++bad; } virtual void Last(void* handle) { ++told; last = handle; refsThen = refs; }
    int bad, destroyed, told; long refsThen; void* last; };
class CTCStockItem { public: void SetPrice(long price); };
#define CHECK(x) if (!(x)) { printf("008abbf0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Primitive tag; tag.refs = 2; tag.bad = tag.destroyed = tag.told = 0; tag.last = 0;
    CHECK(((unsigned long*)&tag)[1] == 2)
    unsigned long item[9], before[9]; for (int i = 0; i < 9; ++i) before[i] = item[i] = 0x100 + i;
    item[6] = (unsigned long)&tag; before[6] = 0;
    before[4] = 150; ((CTCStockItem*)item)->SetPrice(150);                     // another handle holds the tag too
    CHECK(memcmp(item, before, sizeof item) == 0 && tag.refs == 1 && tag.told == 0 && tag.destroyed == 0)
    item[6] = (unsigned long)&tag; before[4] = 75; ((CTCStockItem*)item)->SetPrice(75);
    CHECK(memcmp(item, before, sizeof item) == 0 && tag.refs == 0 && tag.told == 1 && tag.last == item + 5 && tag.refsThen == 1 && tag.destroyed == 1)
    before[4] = 5; ((CTCStockItem*)item)->SetPrice(5);                         // no tag
    CHECK(memcmp(item, before, sizeof item) == 0 && tag.told == 1 && tag.destroyed == 1 && tag.bad == 0)
    printf("008abbf0_TEST PASS\n");
    return 0;
}
