// Behaviour test for 0x009C7D90: NGameText::CTextEntry::Sizeof() -- the memory of a text entry with its strings, tags and file data
// The sizes of the four strings, eight bytes for each place of the tag array (its capacity, not its length), and the file data when there is some.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" unsigned long __fastcall Function(const void* entry);
#pragma comment(linker, "/alternatename:@Function@4=?Sizeof@CTextEntry@NGameText@@QBEKXZ")
static char g_entry[0x50], g_data[4]; static unsigned long g_sizes[5];
extern "C" unsigned long __fastcall StringSize(const void* string) { int n = ((const char*)string - g_entry - 0x1C) / 4; CHECK(n >= 0 && n < 3 && (const char*)string == g_entry + 0x1C + n * 4); Log(n == 0 ? "bank" : n == 1 ? "narrator" : "sound"); return g_sizes[n]; }
extern "C" unsigned long __fastcall WideSize(const void* string) { Log("text"); CHECK(string == g_entry + 0x28); return g_sizes[3]; }
extern "C" unsigned long __fastcall DataSize(const void* data) { Log("data"); CHECK(data == g_data); return g_sizes[4]; }
#pragma comment(linker, "/alternatename:?Sizeof@CCharString@@QBEKXZ=@StringSize@4")
#pragma comment(linker, "/alternatename:?Sizeof@CWideString@@QBEKXZ=@WideSize@4")
#pragma comment(linker, "/alternatename:?Sizeof@CBankFileAsyncData@@QBEKXZ=@DataSize@4")
int main()
{
    for (int seed = 1; seed < 40; ++seed) for (int tags = 0; tags < 30; tags += 7) for (int k = 0; k < 2; ++k) {
        for (int i = 0; i < 5; ++i) g_sizes[i] = 4 + seed * (i * i + 3); memset(g_entry, 0, sizeof g_entry); char* first = (char*)0x500000; At<char*>(g_entry, 0x2C) = first; At<char*>(g_entry, 0x30) = first + 8 * (tags / 2); At<char*>(g_entry, 0x34) = first + 8 * tags; At<void*>(g_entry, 0x38) = k ? g_data : 0;
        unsigned long want = 0x44 + (g_sizes[0] - 4) + (g_sizes[1] - 4) + (g_sizes[2] - 4) + (g_sizes[3] - 4) + 8 * tags + (k ? g_sizes[4] : 0); CHECK(Function(g_entry) == want); EXPECT(k ? "bank narrator sound text data " : "bank narrator sound text ");
    }
    printf(g_fails ? "009c7d90_TEST FAIL\n" : "009c7d90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
