// Behaviour test for 0x0072DD10 CTCInventoryMagic::OnItemSelected(long, bool&), linked with the row's object: only the caller's flag is cleared, the object is not used.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
extern "C" void __fastcall OnItemSelected(void* self, int, long item, unsigned char* handled);
#pragma comment(linker, "/alternatename:@OnItemSelected@16=?OnItemSelected@CTCInventoryMagic@@UAEXJAA_N@Z")

int main()
{
    unsigned char object[0x140], same[0x140], flags[5] = { 7, 7, 1, 7, 7 };
    memset(object, 0x5a, sizeof object); memcpy(same, object, sizeof same);
    OnItemSelected(object, 0, 12, &flags[2]);
    CHECK(flags[2] == 0 && flags[0] == 7 && flags[1] == 7 && flags[3] == 7 && flags[4] == 7);
    OnItemSelected(object, 0, -1, &flags[2]);                            // a flag that is clear stays clear
    CHECK(flags[2] == 0 && flags[1] == 7 && flags[3] == 7);
    OnItemSelected(0, 0, 0, &flags[4]);                                  // the object is not read
    CHECK(flags[4] == 0 && flags[3] == 7);
    CHECK(memcmp(object, same, sizeof same) == 0);
    puts("PASS_0072dd10");
    return 0;
}
