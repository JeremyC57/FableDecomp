// Behaviour test for 0x0065E5A4 std::find<const EVillageTaskType*, EVillageTaskType>, linked with the row's object: the three arguments go on to
// std::__find with a random access tag, and its result comes back. std::__find stands here.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
enum EVillageTaskType { VILLAGE_TASK_TORCH, VILLAGE_TASK_PATROL, VILLAGE_TASK_PICK_CROPS };
namespace std {
struct random_access_iterator_tag { };
template <class I, class T> I __fastcall __find(I first, I last, const T& value, const random_access_iterator_tag& tag);
template <class I, class T> I __fastcall find(I first, I last, const T& value);
}
typedef const EVillageTaskType* TIterator;
static int g_calls = 0; static const void *g_first = 0, *g_last = 0, *g_value = 0, *g_tag = 0;
namespace std {
template <> TIterator __fastcall __find(TIterator first, TIterator last, const EVillageTaskType& value, const random_access_iterator_tag& tag)     // 0x0065D9EE
{
    ++g_calls; g_first = first; g_last = last; g_value = &value; g_tag = &tag;
    return first + 1;
}
}
int main()
{
    EVillageTaskType tasks[3] = { VILLAGE_TASK_TORCH, VILLAGE_TASK_PATROL, VILLAGE_TASK_PICK_CROPS }, value = VILLAGE_TASK_PICK_CROPS;
    TIterator first = tasks, last = tasks + 3; int local;
    TIterator found = std::find(first, last, value);
    CHECK(g_calls == 1 && g_first == tasks && g_last == tasks + 3 && g_value == &value); CHECK(found == tasks + 1);
    CHECK((unsigned)((char*)&local - (char*)g_tag) < 0x1000);        // the tag stands on the stack
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0065e5a4_TEST PASS\n");
    return 0;
}
