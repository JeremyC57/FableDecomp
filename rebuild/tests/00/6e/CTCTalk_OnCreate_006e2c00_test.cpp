// Behaviour test for 0x006E2C00: CTCTalk::OnCreate() -- a talker without a voice gets one of the voices of its creature definition by chance
// A voice that is there already, an empty one and none; 0, 1 and 5 voices; without a creature definition nothing changes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CCreatureDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the creature's definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnCreate@CTCTalk@@UAEXXZ")
static char g_self[0x80], g_thing[0x80]; static long g_voices[6] = { 501, 502, 503, 504, 505, 506 }; static unsigned long g_seed, g_range, g_pick; extern "C" { char g_table[4]; } static Text g_five = { "Voice", 5 }, g_none = { "", 0 };
extern "C" unsigned long* __fastcall GetSeed(const void* self) { CHECK(self == g_self); return &g_seed; }
extern "C" unsigned long __fastcall Random(unsigned long range, unsigned long* seed) { CHECK(seed == &g_seed && range == g_range); Log("random"); return g_pick; }
extern "C" void* __fastcall GetString(void* table, void*, Text** result, long index) { CHECK(table == g_table && index == g_voices[g_pick]); Log("voice"); Text* t = new Text; t->Chars = "New"; t->Length = index; *result = t; ++g_strings; return result; }
extern "C" void* __fastcall Assign(Text** self, void*, Text** other) { CHECK((char*)self == g_self + 0x38); Log("assign"); g_five = **other; *self = &g_five; return self; }
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CTCBase@@IBEPAKXZ=@GetSeed@4")
#pragma comment(linker, "/alternatename:?GFRandom@@YIKKPAK@Z=@Random@8")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@GetString@16")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_table")
int main()
{
    static const int sizes[] = { 0, 1, 5 };
    for (int voice = 0; voice < 3; ++voice) for (int has = 0; has < 2; ++has) for (int s = 0; s < 3; ++s) for (int count = 0; count < 2; ++count) for (g_pick = 0; g_pick < (unsigned long)(sizes[s] ? sizes[s] : 1); ++g_pick) {
        g_range = sizes[s]; SetLookup(has != 0, count); At<long*>(g_def[0], 0x6C) = g_voices; At<long*>(g_def[0], 0x70) = g_voices + g_range; At<long*>(g_def[0], 0x74) = g_voices + g_range + 1; g_five.Chars = "Voice"; g_five.Length = 5; At<void*>(g_self, 4) = g_thing; At<void*>(g_thing, 0x70) = g_base[0]; Text* before = voice == 0 ? 0 : voice == 1 ? &g_none : &g_five; At<Text*>(g_self, 0x38) = before;
        bool empty = voice < 2, takes = empty && has && g_range; char want[100]; sprintf(want, "%s%s", takes ? "random voice assign " : "", empty && has && !count ? "def-gone " : ""); Function(g_self); EXPECT(want); LOOKED(empty ? 1 : 0, count);
        Text* now = At<Text*>(g_self, 0x38); CHECK(takes ? now == &g_five && now->Length == (unsigned long)g_voices[g_pick] : now == before);
    }
    printf(g_fails ? "006e2c00_TEST FAIL\n" : "006e2c00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
