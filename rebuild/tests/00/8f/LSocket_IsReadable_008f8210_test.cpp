// Behaviour test for 0x008F8210, on the row's own source: LSocket::IsReadable: the time-out handed to select, and true only for one ready socket that is in the set.
#define __stdcall __cdecl                               // select and __WSAFDIsSet come from this file
#include "../src/compiled/00/8f/LSocket_IsReadable_008f8210.cpp"
#undef __stdcall
#include <stdio.h>

static int g_result, g_isset; static long g_usec; static unsigned int g_fd, g_count;
extern "C" int __cdecl TestSelect(int, fd_set* r, fd_set* w, fd_set* e, const timeval* t)
{
    g_fd = r->fd_array[0]; g_count = r->fd_count; g_usec = t ? t->tv_usec : -1; if (w || e || (t && t->tv_sec)) g_count = 99; return g_result;
}
extern "C" int (__cdecl* _imp__select)(int, fd_set*, fd_set*, fd_set*, const timeval*) = TestSelect;
extern "C" int __cdecl __WSAFDIsSet(unsigned int fd, fd_set* set) { return g_isset && set->fd_array[0] == fd; }

int main()
{
    int fails = 0;
    using namespace LHNetworkLib;
    static char raw[sizeof(LSocket)]; LSocket* s = (LSocket*)raw; *(unsigned int*)(raw + 0x38) = 77;
    g_result = 1; g_isset = 1;
    if (!s->IsReadable(0) || g_usec != 50 || g_fd != 77 || g_count != 1) fails |= 1;
    if (!s->IsReadable(20) || g_usec != 20000) fails |= 2;
    if (!s->IsReadable(-1) || g_usec != -1) fails |= 4;     // no time limit
    g_isset = 0; if (s->IsReadable(0)) fails |= 8;
    g_isset = 1; g_result = 0; if (s->IsReadable(0)) fails |= 16;
    g_result = -1; if (s->IsReadable(-1)) fails |= 32;
    printf(fails ? "008f8210_TEST FAIL %d\n" : "008f8210_TEST PASS\n", fails);
    return fails;
}
