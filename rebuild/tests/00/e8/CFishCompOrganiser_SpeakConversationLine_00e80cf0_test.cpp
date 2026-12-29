// Behaviour test for 0x00E80CF0: CFishCompOrganiser::SpeakConversationLine(line) -- opens a conversation, adds the hero, lets the organiser say the line
// The order and the arguments of the five calls; the number of the conversation is kept; the line by value is destroyed once, after its last use.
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

extern "C" void __fastcall Function(void* self, void* edx, long line);
#pragma comment(linker, "/alternatename:@Function@12=?SpeakConversationLine@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAEXVCCharString@@@Z")
static void* g_slots[918]; static void* g_table; static char g_self[0x80], g_old[0x80]; static int g_hero; static const long* g_line;
static void __fastcall Wrong(void*) { CHECK(!"slot"); exit(1); }
static long __fastcall New(void* game, void*, void* speaker, bool a, bool b) { CHECK(game == &g_table && speaker == g_self + 8); LogF("new%d%d", a, b); return 9; }
static void* __fastcall Hero(void* game) { CHECK(game == &g_table); Log("hero"); return &g_hero; }
static void __fastcall Person(void* game, void*, long conversation, void* person) { CHECK(game == &g_table && person == &g_hero && At<long>(g_self, 0x4C) == 9); LogF("person%d", conversation); }
static void __fastcall Line(void* game, void*, long conversation, const long* line, bool a, void* speaker, void* listener) { CHECK(game == &g_table && speaker == g_self + 8 && listener == &g_hero); g_line = line; LogF("line%d,%d,%d", conversation, *line, a); }
extern "C" void __fastcall EndText(long* self) { CHECK(self == g_line); LogF("end%d", *self); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndText@4")
int main()
{
    int i; for (i = 0; i < 918; ++i) g_slots[i] = (void*)Wrong; g_slots[364] = (void*)New; g_slots[70] = (void*)Hero; g_slots[365] = (void*)Person; g_slots[366] = (void*)Line; g_table = g_slots;
    memset(g_self, 0x5A, sizeof g_self); At<void*>(g_self, 4) = &g_table; memcpy(g_old, g_self, sizeof g_old); (FillStack(), Function)(g_self, 0, 77);
    EXPECT("new00 hero person9 hero line9,77,0 end77 "); At<long>(g_old, 0x4C) = 9; CHECK(!memcmp(g_self, g_old, sizeof g_self));
    printf(g_fails ? "00e80cf0_TEST FAIL\n" : "00e80cf0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
