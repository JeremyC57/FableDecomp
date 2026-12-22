// Behaviour test for std::length_error::~length_error() @ 0x00C10A10: the base destructor releases the message copy, on the class of the genuine <stdexcept>.
#include <cstdio>
#include <cstring>
#include <new>
#include <stdexcept>

#include <cstdlib>
static int g_live = 0;
void* operator new(std::size_t n) { ++g_live; return std::malloc(n); }
void operator delete(void* p) { if (p) { --g_live; std::free(p); } }

int main()
{
    int before;
    { std::string text("a message that is longer than the small-string buffer"); before = g_live; { std::length_error e(text); if (g_live <= before) before = -1; } if (g_live != before) before = -1; }
    if (!(before >= 0)) { std::printf("00c10a10 FAIL 3\n"); return 1; }
    if (!(g_live == 0)) { std::printf("00c10a10 FAIL 4\n"); return 1; }
    std::printf("DT_c10a10_OK\n");
    return 0;
}
