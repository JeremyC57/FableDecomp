// Behaviour test for 0x009F6A70 CInputEventPackage::~CInputEventPackage(), linked with the object that holds the row (the file of 0x009F5D70); the test only declares
// the destructor: every event from the first to the last is destroyed once, front to back, 0x34 bytes apart, then the block is freed once; a package without a block
// frees nothing; an empty block is freed; the destructor writes nothing into the package.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static char g_log[256]; static void Log(const char* f, long a) { char t[32]; sprintf(t, f, a); if (strlen(g_log) + strlen(t) < sizeof(g_log)) strcat(g_log, t); }
#define CHECK(c) do { if (!(c)) { printf("009f6a70_TEST FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
class CInputEvent { public: unsigned char Data[0x34]; ~CInputEvent(); };
static unsigned long g_block[6 * 0x34 / 4];                // room for six events, static: nothing of the test is released
CInputEvent::~CInputEvent() { long d = (long)this - (long)g_block; if (d % 0x34) Log("!%ld ", d); else Log("e%ld ", d / 0x34); }          // 0x00A03B30
extern "C" void __cdecl free(void* p) { if (p >= g_block && p < g_block + 6 * 0x34 / 4) Log("f%ld ", (long)p - (long)g_block); else if (p == 0) Log("f0! ", 0); }
class CInputEventPackage { public: unsigned char* First; unsigned char* Last; unsigned char* End; unsigned long Rest[9]; ~CInputEventPackage(); };     // 48 bytes: Events, then the plain members
#pragma comment(linker, "/alternatename:??0CInputEventPackage@@QAE@AAVCAFile@@@Z=_abort")                                                         // called by LoadAllEventPackages in that object, not used here
#pragma comment(linker, "/alternatename:?push_back@?$vector@VCInputEventPackage@@V?$allocator@VCInputEventPackage@@@std@@@std@@QAEXABVCInputEventPackage@@@Z=_abort")
static unsigned long g_area[14];                           // the package between two guard words
static bool Run(int from, int to, int room, const char* want)
{
    unsigned long before[14]; int i; for (i = 0; i < 14; ++i) g_area[i] = 0x5A5A5A00 + i;
    CInputEventPackage* p = (CInputEventPackage*)(g_area + 1);
    if (room < 0) p->First = p->Last = p->End = 0;
    else { p->First = (unsigned char*)g_block + from * 0x34; p->Last = (unsigned char*)g_block + to * 0x34; p->End = (unsigned char*)g_block + room * 0x34; }
    memcpy(before, g_area, sizeof(g_area)); g_log[0] = 0; p->~CInputEventPackage();
    return strcmp(g_log, want) == 0 && memcmp(before, g_area, sizeof(g_area)) == 0;
}
int main()
{
    CHECK(sizeof(CInputEventPackage) == 48 && sizeof(CInputEvent) == 0x34);
    CHECK(Run(0, 3, 6, "e0 e1 e2 f0 "));                   // three of six places are used
    CHECK(Run(1, 2, 2, "e1 f52 "));
    CHECK(Run(0, 6, 6, "e0 e1 e2 e3 e4 e5 f0 "));
    CHECK(Run(2, 2, 6, "f104 "));                          // an empty block
    CHECK(Run(0, 0, -1, ""));                              // no block
    printf("009f6a70_TEST PASS\n");
    return 0;
}
