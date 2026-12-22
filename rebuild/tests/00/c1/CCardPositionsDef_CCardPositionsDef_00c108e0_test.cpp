// Behaviour test for std::logic_error::logic_error(const std::string&) @ 0x00C108E0: the message is copied, on the class of the genuine <stdexcept>.
#include <cstdio>
#include <cstring>
#include <new>
#include <stdexcept>

int main()
{
    std::string text("a message that is longer than the small-string buffer");
    std::logic_error e(text);
    if (!(std::strcmp(e.what(), text.c_str()) == 0)) { std::printf("00c108e0 FAIL 3\n"); return 1; }
    if (!(e.what() != text.c_str())) { std::printf("00c108e0 FAIL 4\n"); return 1; }
    if (!(sizeof(e) == 0x28)) { std::printf("00c108e0 FAIL 5\n"); return 1; }
    std::logic_error s(std::string("short"));
    if (!(std::strcmp(s.what(), "short") == 0)) { std::printf("00c108e0 FAIL 7\n"); return 1; }
    std::printf("00c108e0_TEST PASS\n");
    return 0;
}
