// Behaviour test for the copy constructor 0x00C13A00 whose object holds the unwind funclet 0x012118C0: the message is copied and the vtable set, on the class of the genuine <stdexcept>.
#include <cstdio>
#include <cstring>
#include <new>
#include <stdexcept>

int main()
{
    std::logic_error a((std::string("a message that is longer than the small-string buffer")));
    std::logic_error b(a);
    if (!(std::strcmp(b.what(), a.what()) == 0)) { std::printf("012118c0 FAIL 3\n"); return 1; }
    if (!(b.what() != a.what())) { std::printf("012118c0 FAIL 4\n"); return 1; }
    if (!(*(void**)&b == *(void**)&a)) { std::printf("012118c0 FAIL 5\n"); return 1; }
    if (!(sizeof(b) == 0x28)) { std::printf("012118c0 FAIL 6\n"); return 1; }
    std::printf("012118c0_TEST PASS\n");
    return 0;
}
