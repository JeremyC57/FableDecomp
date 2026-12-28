// Behaviour test for 0x00658FA2: CTCVillage::GetNextGuardTypeAndIncrement() -- the definition of the next guard: the counter walks through the list of guard types with their quantities; else the plain guard
// Lists of the same length, of different lengths, empty; a counter before, inside and behind the sum; a definition without village people is not reached in the game (the function would read a null pointer).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" long __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?GetNextGuardTypeAndIncrement@CTCVillage@@QAEJXZ")
static void* g_table[32]; static void* g_manager[2]; static char g_base[0x40], g_def[0xC4], g_thing[0x80], g_self[0xB0]; static int g_strings; static long g_info[2] = { 0x1234, -1 };
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static long g_held;                              // what the test says others hold of the thing's definition: the row's own handle is one more while it looks up
static void* __fastcall GetInfo(void* base, void*, Text** name) { CHECK(base == g_base && !strcmp((*name)->Chars, "CVillagePeopleDef") && At<long>(g_base, 4) == g_held + 1); Log("look"); return g_info; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == 0x1234); *result = g_def; ++At<long>(g_def, 4); return result; }
static void __fastcall Delete(void* d) { Log(d == g_base ? "base-gone" : d == g_def ? "def-gone" : "?"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")
static void SetList(int offset, long* values, int n) { At<long*>(g_def, offset) = values; At<long*>(g_def, offset + 4) = values + n; At<long*>(g_def, offset + 8) = values + n + 1; }
int main()
{
    long types[5] = { 701, 702, 703, 704, 799 }, quantities[5] = { 2, 0, 3, 1, 50 }; int i;                 // the last one stands behind the list
    for (i = 0; i < 32; ++i) g_table[i] = (void*)Wrong; g_table[1] = (void*)Delete; g_table[14] = (void*)GetInfo;
    for (int nt = 0; nt <= 4; ++nt) for (int nq = 0; nq <= 4; ++nq) for (long counter = -1; counter < 9; ++counter) for (int held = 0; held < 4; ++held) {
        long base = g_held = held & 1, def = held >> 1;
        memset(g_base, 0, sizeof g_base); memset(g_def, 0x11, sizeof g_def); memset(g_thing, 0x5A, sizeof g_thing); memset(g_self, 0x5A, sizeof g_self);
        At<void*>(g_base, 0) = At<void*>(g_def, 0) = g_table; At<long>(g_base, 4) = base; At<long>(g_def, 4) = def; At<void*>(g_base, 0x1C) = g_manager; At<long>(g_def, 0x94) = 4711;
        SetList(0xA8, types, nt); SetList(0xB4, quantities, nq); At<void*>(g_thing, 0x70) = g_base; At<void*>(g_self, 4) = g_thing; At<long>(g_self, 0xA4) = counter;
        char after[sizeof g_self]; memcpy(after, g_self, sizeof after); At<long>(after, 0xA4) = counter + 1;
        long want = 4711; if (nt && nt == nq) { long left = counter; int k = 0; while ((left -= quantities[k]) >= 0 && k < nt - 1) ++k; want = types[k]; }
        CHECK(Function(g_self) == want); char ran[40]; sprintf(ran, "look %s%s", base ? "" : "base-gone ", def ? "" : "def-gone "); EXPECT(ran);
        CHECK(!memcmp(after, g_self, sizeof after) && At<long>(g_base, 4) == base && At<long>(g_def, 4) == def && g_strings == 0);
    }
    printf(g_fails ? "00658fa2_TEST FAIL\n" : "00658fa2_TEST PASS\n");
    return g_fails ? 1 : 0;
}
