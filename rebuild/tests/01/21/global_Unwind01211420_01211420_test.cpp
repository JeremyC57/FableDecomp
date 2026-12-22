// Behaviour test for the destructor 0x00C10940 whose object holds the unwind funclet 0x01211420: the message copy is released, on the class of the genuine <stdexcept>.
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
    { std::string text("a message that is longer than the small-string buffer"); before = g_live; { std::logic_error e(text); if (g_live <= before) before = -1; } if (g_live != before) before = -1; }
    if (!(before >= 0)) { std::printf("01211420 FAIL 3\n"); return 1; }
    if (!(g_live == 0)) { std::printf("01211420 FAIL 4\n"); return 1; }
    std::printf("01211420_TEST PASS\n");
    return 0;
}
