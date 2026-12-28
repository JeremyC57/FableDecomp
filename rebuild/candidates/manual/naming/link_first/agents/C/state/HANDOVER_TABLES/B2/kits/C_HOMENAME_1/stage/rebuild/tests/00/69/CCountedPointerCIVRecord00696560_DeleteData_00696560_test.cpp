// Behaviour test for 0x00696560: CCountedPointer<CAnimationEntry>::DeleteData(entry) -- destroys an animation entry and gives its block back
// The handle at +0x0C lets its object go (count at +4, class table slot 1 at the last one) and is empty before the block goes back. The test reads nothing of the entry after that.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __fastcall Function(void* entry);
#pragma comment(linker, "/alternatename:@Function@4=?DeleteData@?$CCountedPointer@VCAnimationEntry@@@@SIXPAX@Z")
struct Animation { void** Table; long Count; }; static Animation g_animation; static long g_entry[4]; static bool g_deleted;
static void __fastcall Gone(Animation* animation) { Log("gone"); CHECK(animation == &g_animation && animation->Count == 0 && !g_deleted); }
static void __fastcall Wrong(void*) { CHECK(false); }
void operator delete(void* block) { Log("delete"); CHECK(block == g_entry && g_entry[0] == 11 && g_entry[1] == 12 && g_entry[2] == 13 && g_entry[3] == 0); g_deleted = true; }
int main()
{
    void* table[3] = { (void*)Wrong, (void*)Gone, (void*)Wrong };
    Function(0); EXPECT("");
    for (long owners = 0; owners < 4; ++owners) {
        g_animation.Table = table; g_animation.Count = owners; g_entry[0] = 11; g_entry[1] = 12; g_entry[2] = 13; g_entry[3] = owners ? (long)&g_animation : 0; g_deleted = false;
        Function(g_entry); EXPECT(owners == 1 ? "gone delete " : "delete "); CHECK(g_animation.Count == (owners ? owners - 1 : 0));
    }
    printf(g_fails ? "00696560_TEST FAIL\n" : "00696560_TEST PASS\n");
    return g_fails ? 1 : 0;
}
