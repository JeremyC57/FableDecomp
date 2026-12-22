// Behaviour test for std::logic_error's deleting destructor @ 0x00C109B0, called through the exception base: object and message are freed, on the class of the genuine <stdexcept>.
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
    { std::exception* e = new std::logic_error(std::string("a message that is longer than the small-string buffer")); if (g_live < 1) return 1; delete e; }
    if (!(g_live == 0)) { std::printf("00c109b0 FAIL 2\n"); return 1; }
    std::printf("PASS_00c109b0\n");
    return 0;
}
