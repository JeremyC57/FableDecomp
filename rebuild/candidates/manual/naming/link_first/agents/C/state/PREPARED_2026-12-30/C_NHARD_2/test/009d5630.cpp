// Links the row's object: CBankFileAsyncData::ChangeLoadingPriority(priority). Expected: a load that the threaded file knows (its number is not 0) gets the new priority there; without a number nothing happens.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" void __fastcall Row(void* self, int, int priority);
#pragma comment(linker, "/alternatename:@Row@12=?ChangeLoadingPriority@CBankFileAsyncData@@QAEXW4EThreadedFilePriority@@@Z")
static int g_calls, g_priority; static unsigned long g_uid; static void* g_file;
#pragma comment(linker, "/alternatename:?SetObjectPriority@CThreadedFile@@QAEXKW4EThreadedFilePriority@@@Z=@SetPriority@16")
extern "C" void __fastcall SetPriority(void* self, int, unsigned long uid, int priority) { ++g_calls; g_file = self; g_uid = uid; g_priority = priority; }
int main()
{
    static char data[0x60], bank[0x200], file[2]; int i;
    for (i = 0; i < 12; ++i) {
        std::memset(data, 0x11, sizeof data); std::memset(bank, 0x22, sizeof bank); unsigned long uid = i % 3 == 0 ? 0 : i % 3 == 1 ? 77 + i : 0x80000000u;
        At<unsigned long>(data, 0x18) = uid; At<void*>(data, 0x28) = bank; At<void*>(bank, 0x110) = &file[i & 1]; g_calls = 0;
        Row(data, 0, i); CHECK(g_calls == (uid != 0)); if (uid) CHECK(g_uid == uid && g_priority == i && g_file == &file[i & 1]);
        CHECK(At<unsigned long>(data, 0x18) == uid && At<void*>(data, 0x28) == bank);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("PARITY_OK\n");
    return 0;
}
