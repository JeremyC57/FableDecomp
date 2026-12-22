// Behaviour test for the constructor 0x00C108E0 whose object holds the unwind funclet 0x01211400: the message is copied, on the class of the genuine <stdexcept>.
#include <cstdio>
#include <cstring>
#include <new>
#include <stdexcept>

int main()
{
    std::string text("a message that is longer than the small-string buffer");
    std::logic_error e(text);
    if (!(std::strcmp(e.what(), text.c_str()) == 0)) { std::printf("01211400 FAIL 3\n"); return 1; }
    if (!(e.what() != text.c_str())) { std::printf("01211400 FAIL 4\n"); return 1; }
    if (!(sizeof(e) == 0x28)) { std::printf("01211400 FAIL 5\n"); return 1; }
    std::logic_error s(std::string("short"));
    if (!(std::strcmp(s.what(), "short") == 0)) { std::printf("01211400 FAIL 7\n"); return 1; }
    std::printf("01211400_TEST PASS\n");
    return 0;
}
