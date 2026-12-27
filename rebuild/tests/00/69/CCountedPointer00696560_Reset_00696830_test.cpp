// Behaviour test for 0x00696830: CCountedPointer<CAnimationEntry>::Reset(CAnimationEntry*) -- lets the old entry go and takes the new one
// It links the row's own object. Owners 0 to 3 before, a new entry or none, and memory that runs out; the function that destroys the entry comes before its block goes back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails; static char g_log[1024]; static char g_object[0x300];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_object)); }      // with the offset in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
extern "C" void __fastcall Function(void* pointer, void* edx, void* entry);
#pragma comment(linker, "/alternatename:@Function@12=?Reset@?$CCountedPointer@VCAnimationEntry@@@@QAEXPAVCAnimationEntry@@@Z")
struct Info { long Count; void (__fastcall* Gone)(void*); void* Data; };
static char g_old[16], g_new[16]; static Info g_oldInfo, g_newInfo; static bool g_noMemory;
void* operator new(unsigned int size) { Log("new"); CHECK(size == 12); if (g_noMemory) return 0; memset(&g_newInfo, 0xCD, sizeof g_newInfo); return &g_newInfo; }
void operator delete(void* block) { Log("delete"); CHECK(block == &g_oldInfo); }
static void __fastcall Gone(void* data) { Log("gone"); CHECK(data == g_old && g_oldInfo.Count == 0); }
extern "C" void __fastcall DeleteData(void*) { CHECK(false); }
#pragma comment(linker, "/alternatename:?DeleteData@?$CCountedPointer@VCAnimationEntry@@@@SIXPAX@Z=@DeleteData@4")
int main()
{
    for (int owners = 0; owners < 4; ++owners) for (int take = 0; take < 3; ++take) {
        memset(g_object, 0xAB, sizeof g_object); g_noMemory = take == 2; void* entry = take ? g_new : 0; char expected[80] = "";
        g_oldInfo.Count = owners; g_oldInfo.Gone = Gone; g_oldInfo.Data = g_old; At<void*>(g_object, 0) = owners ? g_old : 0; At<void*>(g_object, 4) = owners ? &g_oldInfo : 0;
        Function(g_object, 0, entry); if (owners == 1) strcat(expected, "gone delete "); if (take) strcat(expected, "new "); EXPECT(expected);
        CHECK(!owners || g_oldInfo.Count == owners - 1); CHECK(At<void*>(g_object, 0) == entry && At<void*>(g_object, 4) == (take == 1 ? &g_newInfo : 0));
        if (take == 1) CHECK(g_newInfo.Count == 1 && g_newInfo.Gone == DeleteData && g_newInfo.Data == g_new);
        for (int i = 8; i < (int)sizeof g_object; ++i) CHECK((unsigned char)g_object[i] == 0xAB);
    }
    printf(g_fails ? "00696830_TEST FAIL\n" : "00696830_TEST PASS\n");
    return g_fails ? 1 : 0;
}
