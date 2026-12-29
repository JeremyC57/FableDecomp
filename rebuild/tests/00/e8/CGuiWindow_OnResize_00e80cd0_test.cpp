// Behaviour test for 0x00E80CD0: CFishCompOrganiser::AbortActiveConversation() -- removes the running conversation, if there is one
// Conversation = -1 calls nothing; every other number goes to slot 367 with false; the organiser stays as it was.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?AbortActiveConversation@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAEXXZ")
static void* g_slots[918]; static void* g_table; static char g_self[0x80], g_old[0x80];
static void __fastcall Wrong(void*) { CHECK(!"slot"); exit(1); }
static void __fastcall Remove(void* game, void*, long conversation, bool flag) { CHECK(game == &g_table); LogF("remove%d,%d", conversation, flag); }
int main()
{
    static const long numbers[] = { -1, 0, 1, 42, -2, 0x7FFFFFFF }; int i; for (i = 0; i < 918; ++i) g_slots[i] = (void*)Wrong; g_slots[367] = (void*)Remove; g_table = g_slots;
    for (i = 0; i < 6; ++i) {
        memset(g_self, 0x5A, sizeof g_self); At<void*>(g_self, 4) = &g_table; At<long>(g_self, 0x4C) = numbers[i]; memcpy(g_old, g_self, sizeof g_old); (FillStack(), Function)(g_self);
        char want[60]; if (i) sprintf(want, "remove%d,0 ", numbers[i]); else want[0] = 0; EXPECT(want); CHECK(!memcmp(g_self, g_old, sizeof g_self));
    }
    printf(g_fails ? "00e80cd0_TEST FAIL\n" : "RESIZE_OK\n");
    return g_fails ? 1 : 0;
}
