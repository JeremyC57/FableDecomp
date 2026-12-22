// Behaviour test for std::logic_error::what() const @ 0x00C109A0: the short (in-object) and the long (heap) message, on the class of the genuine <stdexcept>.
#include <cstdio>
#include <cstring>
#include <new>
#include <stdexcept>

int main()
{
    std::logic_error s(std::string("short"));
    if (!(std::strcmp(s.what(), "short") == 0)) { std::printf("00c109a0 FAIL 2\n"); return 1; }
    if (!(s.what() >= (const char*)&s && s.what() < (const char*)(&s + 1))) { std::printf("00c109a0 FAIL 3\n"); return 1; }
    std::logic_error l(std::string("a message that is longer than the small-string buffer"));
    if (!(std::strcmp(l.what(), "a message that is longer than the small-string buffer") == 0)) { std::printf("00c109a0 FAIL 5\n"); return 1; }
    if (!(!(l.what() >= (const char*)&l && l.what() < (const char*)(&l + 1)))) { std::printf("00c109a0 FAIL 6\n"); return 1; }
    std::length_error n(std::string("base"));
    if (!(std::strcmp(static_cast<const std::exception&>(n).what(), "base") == 0)) { std::printf("00c109a0 FAIL 8\n"); return 1; }
    std::printf("00c109a0_TEST PASS\n");
    return 0;
}
