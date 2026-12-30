// Behaviour test for 0x0054DAE0 NUISystem::CActionParamString's deleting destructor, linked with the row's object and reached as the engine reaches it, through slot 0 of the object the row's file makes: the string member is
// destroyed once, the object is freed only with bit 0 of the flags, and the object comes back.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static const char* g_words = "";
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables


class CWideString { public: CWideString(const CWideString& other); ~CWideString(); const void* Data; };
static int g_live = 0; static const void* g_destroyed = 0;
CWideString::CWideString(const CWideString& other) : Data(other.Data) { ++g_live; }                       // 0x0099B720
CWideString::~CWideString() { --g_live; g_destroyed = Data; }                                              // 0x0099B510
static char g_room[32]; static int g_deletes = 0; static void* g_deleted = 0; static size_t g_size = 0;
void* __cdecl operator new(size_t size) { g_size = size; memset(g_room, 0x5a, sizeof g_room); return g_room; }
void __cdecl operator delete(void* p) { ++g_deletes; g_deleted = p; }
typedef void* (__fastcall* DELETER)(void* self, int, unsigned flags);

void* NewActionParamString(CWideString& value);

int main()
{
    int text = 0; CWideString value(*(const CWideString*)&g_room); value.Data = &text; g_live = 0;
    void* object = NewActionParamString(value);
    CHECK(object == g_room && g_size == 12 && g_live == 1 && ((void**)object)[1] == (void*)4 && ((void**)object)[2] == &text);   // type word 4 (a string), the string
    DELETER destroy = *(DELETER*)*(void**)object;
    CHECK(destroy(object, 0, 0) == object && g_live == 0 && g_destroyed == &text && g_deletes == 0);
    object = NewActionParamString(value); CHECK(g_live == 1);
    CHECK(destroy(object, 0, 1) == object && g_live == 0 && g_destroyed == &text && g_deletes == 1 && g_deleted == object);
    g_live = 0;
    puts("0054dae0_TEST PASS");
    return 0;
}
