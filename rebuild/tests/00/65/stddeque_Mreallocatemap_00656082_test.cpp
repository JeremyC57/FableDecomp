// Links the row object: deque<pair<CCharString, long> >::_M_reallocate_map: a map with room is only moved to its middle, another one is replaced by a larger one; both ends point at their nodes again.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
class CCharString;
namespace std {
template<class A, class B> struct pair;
template<class T> class allocator;
template<class T, class A> class deque { public: void Grow(unsigned int nodes, bool front) { _M_reallocate_map(nodes, front); } protected: void _M_reallocate_map(unsigned int nodes, bool front); };
static int g_up, g_down;
void* __fastcall __copy_trivial(const void* first, const void* last, void* result) { ++g_up; memmove(result, first, (char*)last - (char*)first); return result; }
void* __fastcall __copy_trivial_backward(const void* first, const void* last, void* result) { ++g_down; size_t n = (char*)last - (char*)first; memmove((char*)result - n, first, n); return (char*)result - n; }
}
typedef std::deque<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > > TDeque;
// start: cur, first, last, node; finish: the same four; map; map size
static unsigned long g_words[10]; static char g_block[8][128];
static void Fill(unsigned size, unsigned at, unsigned used)
{
    char** map = (char**)malloc(4 * size); for (unsigned i = 0; i < size; ++i) map[i] = (char*)(0x1000 + i); for (unsigned k = 0; k < used; ++k) map[at + k] = g_block[k];
    g_words[8] = (unsigned long)map; g_words[9] = size; g_words[0] = 11; g_words[4] = 22; g_words[1] = g_words[2] = g_words[5] = g_words[6] = 0;
    g_words[3] = (unsigned long)(map + at); g_words[7] = (unsigned long)(map + at + used - 1); std::g_up = std::g_down = 0;
}
#define CHECK(x) if (!(x)) { printf("00656082_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    for (unsigned size = 1; size <= 24; ++size) for (unsigned used = 1; used <= 6 && used <= size; ++used) for (unsigned at = 0; at + used <= size; ++at)
        for (unsigned add = 1; add <= 5; ++add) for (int front = 0; front < 2; ++front) {
            Fill(size, at, used); char** old = (char**)g_words[8]; ((TDeque*)g_words)->Grow(add, front != 0);
            char** map = (char**)g_words[8]; unsigned want, now = g_words[9]; bool same = size > 2 * (used + add);
            if (same) { want = (size - (used + add)) / 2 + (front ? add : 0); CHECK(map == old && now == size && std::g_up == (want < at) && std::g_down == (want >= at)) }
            else { unsigned grown = size + (size > add ? size : add) + 2; want = (grown - (used + add)) / 2 + (front ? add : 0); CHECK(now == grown && std::g_up == 1 && std::g_down == 0) }
            CHECK((char**)g_words[3] == map + want && (char**)g_words[7] == map + want + used - 1)
            for (unsigned k = 0; k < used; ++k) CHECK(map[want + k] == g_block[k])
            if (same) for (unsigned i = 0; i < size; ++i) if ((i < want || i >= want + used) && (i < at || i >= at + used)) CHECK(map[i] == (char*)(0x1000 + i))
            CHECK((char*)g_words[1] == g_block[0] && (char*)g_words[2] == g_block[0] + 128 && (char*)g_words[5] == g_block[used - 1] && (char*)g_words[6] == g_block[used - 1] + 128)
            CHECK(g_words[0] == 11 && g_words[4] == 22) free(map);
        }
    printf("00656082_TEST PASS\n");
    return 0;
}
