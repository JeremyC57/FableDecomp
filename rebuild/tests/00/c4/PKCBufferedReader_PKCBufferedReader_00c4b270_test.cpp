// Behaviour test of 0x00C4B270, run on the object of the row: the class table is stored, the buffers handed back, marks and memory freed, then semaphore, lock and queue destroyed
#define ROW "00c4b270"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
struct SStreamSegment { unsigned long granularity, behind, ahead; }; template<class T> class PKCStaticQueue { public: PKCStaticQueue(long capacity); ~PKCStaticQueue(); long word[5]; }; class PKCMailbox { public: PKCMailbox(void* queue, long capacity); long word[8]; };
class PKCCriticalSection { public: ~PKCCriticalSection(); }; class PKCSemaphore { public: ~PKCSemaphore(); };
class PKCBufferedReader { public: PKCBufferedReader(void* source, const SStreamSegment& segment); ~PKCBufferedReader(); virtual void OnReadComplete(bool success, unsigned char* id); void ReturnAllBuffers(); };
static int g_done; void PKCBufferedReader::OnReadComplete(bool success, unsigned char* id) { g_done = success && *id == 9; }
static const void* g_a[4]; PKCSemaphore::~PKCSemaphore() { g_a[0] = this; Step("S"); } PKCCriticalSection::~PKCCriticalSection() { g_a[1] = this; Step("L"); } template<> PKCStaticQueue<unsigned long>::~PKCStaticQueue() { g_a[2] = this; Step("Q"); }
static long g_raw[0x70 / 4]; static int g_ret; static void* g_f[2]; static int g_n; void PKCBufferedReader::ReturnAllBuffers() { CHECK((void*)this == g_raw && g_raw[0]); Throw(); ++g_ret; Step("r"); } void __cdecl operator delete(void* p) { g_f[g_n++ & 1] = p; Step("d"); }
struct Holder { PKCBufferedReader part; ~Holder() { } };
int main()
{
    g_raw[1] = 0x1111; g_raw[7] = 0x7777; ((Holder*)g_raw)->~Holder(); ORDER("rddSLQ"); CHECK(g_f[0] == (void*)0x1111 && g_f[1] == (void*)0x7777 && g_a[0] == (char*)g_raw + 0x64 && g_a[1] == g_raw + 18 && g_a[2] == g_raw + 13);
    unsigned char id = 9; void (__fastcall* slot)(void*, int, bool, unsigned char*) = *(void (__fastcall**)(void*, int, bool, unsigned char*))g_raw[0]; slot(g_raw, 0, true, &id); CHECK(g_done);
    int caught = 0; g_throw = 1; try { ((Holder*)g_raw)->~Holder(); } catch (int) { caught = 1; } CHECK(caught); ORDER("SLQ");   // the members go even when a buffer cannot be handed back
    if (g_bad) { printf("00c4b270_TEST FAIL\n"); return 1; }
    printf("00c4b270_TEST PASS\n");
    return 0;
}
