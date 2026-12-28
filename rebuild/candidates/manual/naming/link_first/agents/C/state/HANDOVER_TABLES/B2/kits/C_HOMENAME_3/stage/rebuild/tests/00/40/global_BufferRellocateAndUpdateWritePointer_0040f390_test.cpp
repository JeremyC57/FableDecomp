// Behaviour test for 0x0040F390: std::vector<char>::erase(first, last) -- the characters behind the range move down
// Every range of a text of ten characters, the empty one at the end too; the start and the end of the memory stay, and so do the characters behind the new end.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" char* __fastcall Function(char** data, void* edx, char* first, char* last);
#pragma comment(linker, "/alternatename:@Function@16=?erase@?$vector@DV?$allocator@D@std@@@std@@QAEPADPAD0@Z")
int main()
{
    for (int count = 0; count < 11; ++count) for (int first = 0; first <= count; ++first) for (int last = first; last <= count; ++last) {
        char text[16], want[sizeof text]; for (int i = 0; i < 16; ++i) want[i] = text[i] = (char)('a' + i); char* data[3] = { text, text + count, text + 16 };
        for (i = last; i < count; ++i) want[first + i - last] = (char)('a' + i);
        CHECK(Function(data, 0, text + first, text + last) == text + first); CHECK(data[0] == text && data[1] == text + count - (last - first) && data[2] == text + 16); CHECK(!memcmp(text, want, sizeof text));
    }
    printf(g_fails ? "0040f390_TEST FAIL\n" : "BUFFER_RELOCATE_WRITE_PASS\n");
    return g_fails ? 1 : 0;
}
