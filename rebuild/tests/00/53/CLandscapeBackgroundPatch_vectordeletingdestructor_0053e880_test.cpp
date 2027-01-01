// Behaviour test for std::list<long>::`scalar deleting destructor' (0x0053E880), on the row's own text: the destructor runs once on the object, then the object is freed when
// bit 0 of the flags is set (and only then), and the object is returned.
#include "../src/compiled/00/53/CLandscapeBackgroundPatch_vectordeletingdestructor_0053e880.cpp"
#include <stdio.h>
#include <stdlib.h>
static int g_step, g_destroyed, g_freed, g_times; static void *g_destroyedAt, *g_freedAt, *g_watched;
std::_List_base<long, std::allocator<long> >::~_List_base() { g_destroyed = ++g_step; g_destroyedAt = this; ++g_times; }
void __cdecl operator delete(void* p) { if (p == g_watched) { g_freed = ++g_step; g_freedAt = p; } else free(p); }
static void DeleteSite(TSelf* p) { delete p; }
// The function has no name in C++: a `delete` site calls it with flag 1; its address is read from that call.
typedef void* (__fastcall *TDeleting)(void* self, int, unsigned int flags);
static TDeleting Deleting()
{
    const unsigned char* p = (const unsigned char*)&DeleteSite;
    while (*p != 0xe8) ++p;                          // the one call of DeleteSite
    return (TDeleting)(p + 5 + *(const int*)(p + 1));
}
#define CHECK(x) if (!(x)) { printf("0053e880 FAIL: %s\n", #x); return 1; }
int main()
{
    static const unsigned int flags[8] = { 0, 1, 2, 3, 4, 5, 0xfffffffe, 0xffffffff }; TDeleting call = Deleting();
    for (int i = 0; i < 8; ++i) {
        long room[4] = { 11, 22, 33, 44 }; g_watched = room; g_step = g_destroyed = g_freed = g_times = 0; g_destroyedAt = g_freedAt = 0;
        CHECK(call(room, 0, flags[i]) == room); CHECK(g_destroyed == 1 && g_times == 1 && g_destroyedAt == room);
        CHECK(g_freed == (flags[i] & 1 ? 2 : 0) && g_freedAt == (flags[i] & 1 ? room : 0)); CHECK(room[0] == 11 && room[1] == 22 && room[2] == 33 && room[3] == 44);
    }
    printf("PASS_0053e880\n"); return 0;
}
