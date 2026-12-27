// Behaviour test for 0x00A5FDA0: std::__copy for CCountedPointer<CJoystick> -- assigns the pointers of a range one by one and returns the end of the copy
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CMOUSE
#define FABLE_RETAIL_CKEYBOARD
#define FABLE_RETAIL_CINPUTMANAGER_DEVICES
#include "engine/CInputEvent.h"
#include "engine/CMouseDX.h"
#include "engine/CKeyboard.h"
#include "engine/CInputManagerDX.h"
#include "engine/DirectInputDevice8.h"
#include "engine/CDateAndTime.h"
#include "engine/DirectInputDevice8.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
struct Pointer { void* object; void* info; }; typedef CCountedPointer<CJoystick> Joystick;
// Stand-ins.
CBaseClass::~CBaseClass() { }
CInputManager::~CInputManager() { Log("CInputManager::~CInputManager", this); }
bool CInputManager::SetExclusiveMode(bool) { Log("CInputManager::SetExclusiveMode", this); return false; }
void CInputManager::Update() { Log("CInputManager::Update", this); }

struct Device { void** table; int number; void* Gone(unsigned int flag) { char s[16]; sprintf(s, "device%d:%u ", number, flag); strcat(g_log, s); return this; } };
struct Direct : IDirectInput8W {
    long __stdcall QueryInterface(const _GUID&, void**) { strcat(g_log, "Query "); return 0; } long __stdcall CreateDevice(const _GUID&, IDirectInputDevice8W**, void*) { strcat(g_log, "Create "); return 0; } unsigned long __stdcall AddRef() { strcat(g_log, "AddRef "); return 0; }
    unsigned long __stdcall Release() { strcat(g_log, "DirectInput "); return 0; }
};
static void Test()
{
    static void* deviceTable[1]; union { void* at; void* (Device::*call)(unsigned int); } u; u.call = &Device::Gone; deviceTable[0] = u.at;
    Device mouse = { deviceTable, 1 }, keyboard = { deviceTable, 2 }; Direct direct; Pointer stick[3];
    for (int run = 0; run < 2; ++run) {
        char* memory = Memory(0); void* shared = Info(2);
        if (run == 0) { stick[0].object = g_blob; stick[0].info = Info(1); stick[1].object = g_blob; stick[1].info = shared; stick[2].object = 0; stick[2].info = 0;
            At<void*>(memory, 0x24) = &mouse; At<void*>(memory, 0x28) = &keyboard; At<void*>(memory, 0x80) = &direct; }
        At<void*>(memory, 0x2C) = stick; At<void*>(memory, 0x30) = run == 0 ? stick + 3 : stick; At<void*>(memory, 0x34) = stick + 3;
        ((CInputManagerDX*)memory)->CInputManagerDX::~CInputManagerDX();
        if (run == 0) { EXPECT("device1:1 device2:1 Release delete DirectInput CInputManager::~CInputManager0 "); CHECK(*(long*)shared == 1); } else EXPECT("CInputManager::~CInputManager0 ");
        CHECK(At<int>(memory, 0x24) == 0 && At<int>(memory, 0x28) == 0 && At<void*>(memory, 0x2C) == stick && At<void*>(memory, 0x30) == stick);
    }
    Memory(0); void* kept = Info(1); void* last = Info(1); int other = 0;          // 0x00A5FDA0: assigns each pointer
    Pointer from[3] = { { &other, kept }, { &other, 0 }, { &other, kept } }, to[3] = { { g_blob, last }, { g_blob, 0 }, { g_blob, kept } };
    Joystick* first = (Joystick*)from; std::random_access_iterator_tag tag;
    CHECK(std::__copy(first, first + 3, (Joystick*)to, tag, (int*)0) == (Joystick*)to + 3); EXPECT("Release delete ");
    CHECK(to[0].object == &other && to[0].info == kept && *(long*)kept == 2);
    CHECK(to[1].object == g_blob && to[1].info == 0 && to[2].object == g_blob && to[2].info == kept);     // the same count block: nothing is assigned
    CHECK(std::__copy(first, first, (Joystick*)to, tag, (int*)0) == (Joystick*)to); EXPECT("");
}

int main()
{
    Test();
    printf(g_fails ? "00a5fda0_TEST FAIL\n" : "00a5fda0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
