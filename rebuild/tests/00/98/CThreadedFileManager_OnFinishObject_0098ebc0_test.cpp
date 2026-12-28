// Behaviour test for 0x0098EBC0: CThreadedFileManager::OnFinishObject(object) -- a file object has been read
// With and without a callback (called with the lock given back, and cleared under the lock), kept in the queue or taken out and deleted, with and without a buffer. The test puts its own three functions into its import table, in the place of those of kernel32. It reads nothing of the object after the delete.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* manager, void* edx, void* object);
#pragma comment(linker, "/alternatename:@Function@12=?OnFinishObject@CThreadedFileManager@@AAEXPAVCFileObject@1@@Z")
extern "C" __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*);
static void Import(const char* name, void* function)
{
    char* base = GetModuleHandleA(0); long* entry = (long*)(base + *(long*)(base + *(long*)(base + 0x3C) + 0x80)); int found = 0;
    for (; entry[3]; entry += 5) for (long *names = (long*)(base + entry[0]), *slots = (long*)(base + entry[4]); *names; ++names, ++slots)
        if (*names > 0 && !strcmp(base + *names + 2, name)) { unsigned long old; CHECK(VirtualProtect(slots, 4, 4, &old)); *slots = (long)function; ++found; }
    CHECK(found == 1);
}
static char g_manager[0x180]; static char g_object[0x24], g_buffer[4]; static void* g_callbackTable[3]; static void* g_callback[1]; static bool g_locked, g_keep, g_deleted;
static void __stdcall Enter(void* section) { Log("enter"); CHECK(section == g_manager + 0x14C && !g_locked); g_locked = true; }
static void __stdcall Leave(void* section) { Log("leave"); CHECK(section == g_manager + 0x14C && g_locked); g_locked = false; }
static void* __stdcall Free(void* buffer) { Log("free"); CHECK(buffer == g_buffer && !g_deleted); return 0; }
static void __fastcall OnFileReadCompletion(void* callback, void*, bool good) { Log("callback"); CHECK(callback == g_callback && good && !g_locked && At<void*>(g_object, 0xC) == g_callback && At<long>(g_object, 0x1C) == 2); }
static void __fastcall Wrong(void*) { CHECK(false); }
extern "C" unsigned int __fastcall Erase(void* map, void*, const unsigned long* id)
{
    Log("erase"); CHECK(map == g_manager + 0x13C && id == (unsigned long*)(g_object + 0x18) && *id == 4711 && g_locked && At<long>(g_object, 0x1C) == 4 && !At<void*>(g_object, 0xC) && !At<void*>(g_manager, 0x138)); return 1;
}
void operator delete(void* block) { Log("delete"); CHECK(block == g_object && !g_deleted); g_deleted = true; }
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@KU?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@U?$_Select1st@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@@2@@std@@QAEIABK@Z=@Erase@12")
int main()
{
    g_callbackTable[0] = g_callbackTable[1] = (void*)Wrong; g_callbackTable[2] = (void*)OnFileReadCompletion; g_callback[0] = g_callbackTable;
    Import("EnterCriticalSection", (void*)Enter); Import("LeaveCriticalSection", (void*)Leave); Import("GlobalFree", (void*)Free);
    for (int k = 0; k < 8; ++k) {
        char want[sizeof g_manager]; memset(g_manager, 0x5A, sizeof g_manager); memcpy(want, g_manager, sizeof want); At<void*>(want, 0x138) = 0; memset(g_object, 0x33, sizeof g_object); g_locked = true; g_deleted = false; bool keep = (k & 2) != 0;
        At<void*>(g_object, 0xC) = k & 1 ? g_callback : 0; g_object[0x10] = keep; At<long>(g_object, 0x18) = 4711; At<long>(g_object, 0x1C) = 2; At<void*>(g_object, 0x20) = k & 4 ? g_buffer : 0;
        Function(g_manager, 0, g_object); char expected[80] = ""; if (k & 1) strcat(expected, "leave callback enter "); if (!keep) { strcat(expected, "erase "); if (k & 4) strcat(expected, "free "); strcat(expected, "delete "); } EXPECT(expected);
        CHECK(g_locked && g_deleted == !keep && !memcmp(want, g_manager, sizeof want)); if (keep) CHECK(!At<void*>(g_object, 0xC) && At<long>(g_object, 0x1C) == 4 && At<long>(g_object, 0x18) == 4711 && At<long>(g_object, 0x14) == 0x33333333);
    }
    printf(g_fails ? "0098ebc0_TEST FAIL\n" : "0098ebc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
