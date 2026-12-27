// Behaviour test for 0x0065E5A4 std::find<const EVillageTaskType*, EVillageTaskType>, linked with the row object: the three arguments go to
// __find with a random-access tag, and its result comes back.
#include <cstdio>

enum EVillageTaskType { };
namespace std {
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class I, class T> I __fastcall __find(I first, I last, const T& value, const random_access_iterator_tag&);   // 0x0065D9EE
template <class I, class T> I __fastcall find(I first, I last, const T& value);                                        // the row
}

typedef const EVillageTaskType* TIterator;
static TIterator g_first = 0, g_last = 0; static const void* g_value = 0; static const void* g_tag = 0; static int g_calls = 0;
namespace std {
template <> TIterator __fastcall __find(TIterator first, TIterator last, const EVillageTaskType& value, const random_access_iterator_tag& tag)
{
    g_first = first; g_last = last; g_value = &value; g_tag = &tag; ++g_calls;
    return first + 1;
}
}

int main()
{
    EVillageTaskType tasks[3] = { (EVillageTaskType)5, (EVillageTaskType)6, (EVillageTaskType)7 };
    EVillageTaskType value = (EVillageTaskType)6;
    TIterator first = tasks, last = tasks + 3;
    TIterator found = std::find(first, last, value);
    if (g_calls != 1 || g_first != first || g_last != last || g_value != &value) { std::printf("BAD_P\n"); return 1; }
    if (g_tag == 0 || found != first + 1) { std::printf("BAD_LOCAL\n"); return 1; }
    std::printf("UMOVE_0065e5a4_OK\n");
    return 0;
}
