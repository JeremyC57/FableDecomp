// Links the row object: std::deque<std::pair<CCharString, long> >::push_back: a copy at the end of the last block, or the slow path when only one place is left.
#include <stdio.h>
#include <string.h>
class CCharString { public: void* Data; }; static int g_wrong, g_copies, g_slow; static const void *g_self, *g_from;
namespace std {
template<class A, class B> struct pair { A first; B second; pair() {} pair(const pair& other); };
template<class A, class B> pair<A, B>::pair(const pair& other) { ++g_copies; if (&other != g_from) ++g_wrong; first.Data = other.first.Data; second = other.second; }
template struct pair<CCharString, long>;
template<class T> class allocator;
template<class T, class A> class deque { public: void push_back(const T& t); protected: void _M_push_back_aux_v(const T& t); };
template<class T, class A> void deque<T, A>::_M_push_back_aux_v(const T& t) { ++g_slow; if (this != g_self || &t != g_from) ++g_wrong; }
}
typedef std::pair<CCharString, long> TMessage; typedef std::deque<TMessage, std::allocator<TMessage> > TMessages;
class CFill : public TMessages { public: static void Use(TMessages* m, const TMessage& t) { ((CFill*)m)->_M_push_back_aux_v(t); } };
#define CHECK(x) if (!(x)) { printf("00656e0c_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static TMessage block[18]; unsigned long head[10]; memset(head, 0, sizeof head); memset((void*)block, 0, sizeof block); g_self = head;
    CHECK(sizeof(TMessage) == 8)
    head[4] = (unsigned long)(block + 1); head[5] = (unsigned long)(block + 1); head[6] = (unsigned long)(block + 17); TMessage value; g_from = &value;
    if (g_wrong) CFill::Use((TMessages*)head, value);
    for (int i = 0; i < 15; ++i) {
        value.first.Data = &block[i]; value.second = 100 + i; ((TMessages*)head)->push_back(value);
        CHECK(g_copies == i + 1 && g_slow == 0 && head[4] == (unsigned long)(block + 2 + i) && block[1 + i].first.Data == &block[i] && block[1 + i].second == 100 + i && block[2 + i].first.Data == 0 && block[2 + i].second == 0)
    }
    ((TMessages*)head)->push_back(value); CHECK(g_copies == 15 && g_slow == 1 && head[4] == (unsigned long)(block + 16) && block[16].second == 0)
    CHECK(head[0] == 0 && head[1] == 0 && head[2] == 0 && head[3] == 0 && head[5] == (unsigned long)(block + 1) && head[6] == (unsigned long)(block + 17) && head[7] == 0 && head[8] == 0 && head[9] == 0 && g_wrong == 0)
    printf("00656e0c_TEST PASS\n");
    return 0;
}
