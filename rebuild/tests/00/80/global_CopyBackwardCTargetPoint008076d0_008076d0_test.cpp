// Links the row object: std::__copy_backward over NPlayerTargeting::CTargetPoint: back to front, the thing through SetPItem, the table word stays.
#include <stdio.h>
#include <string.h>
class CBaseObject;
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item); void* table; CBaseObject* Item; };
static int g_set; static const void* g_first;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { if (!g_set++) g_first = this; Item = item; }

namespace NPlayerTargeting { class CTargetPoint { public: unsigned long words[7]; }; }
using NPlayerTargeting::CTargetPoint;

namespace std { struct random_access_iterator_tag {};
template<class A, class B, class N> B __fastcall __copy_backward(A first, A last, B result, const random_access_iterator_tag& tag, N* distance); }
#define CHECK(x) if (!(x)) { printf("008076d0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CTargetPoint list[6]; int i, k; std::random_access_iterator_tag tag;
    for (i = 0; i < 6; ++i) for (k = 0; k < 7; ++k) list[i].words[k] = 100 * i + k;
    CHECK(std::__copy_backward(list, list + 4, list + 5, tag, (int*)0) == list + 1)
    CHECK(g_set == 4 && g_first == &list[4])
    for (i = 0; i < 6; ++i) for (k = 0; k < 7; ++k) CHECK(list[i].words[k] == (unsigned long)(100 * (k && i >= 1 && i <= 4 ? i - 1 : i) + k))
    CHECK(std::__copy_backward(list, list, list + 3, tag, (int*)0) == list + 3 && g_set == 4)
    printf("008076d0_TEST PASS\n");
    return 0;
}
