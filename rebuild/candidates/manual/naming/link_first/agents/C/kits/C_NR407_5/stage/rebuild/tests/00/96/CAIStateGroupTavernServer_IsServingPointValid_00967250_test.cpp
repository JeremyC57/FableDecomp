// Behaviour test for 0x00967250: CAIStateGroup_TavernServer::IsServingPointValid() -- the state of the seat at the table; a seat that is not taken is forgotten
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n)
{
    static Part copies[64][24]; static int calls; static unsigned long turn; int i, k = 0, left; turn = turn * 1103515245u + 12345u; left = !n || (turn >> 24) % 2 ? -1 : (int)((turn >> 16 & 0xFF) % n); ++calls; memset(thing + 0x20, 0, 36);
    if (left >= 0) {                                    // one component has its bit, but no entry in the map: Fable.exe reads the entry behind the last one then
        Part* copy = copies[calls % 64]; for (i = 0; i < n; ++i) if (i != left) copy[k++] = parts[i]; copy[k].Type = 0x7FFFFFFF; copy[k].Object = parts[left].Object; copy[k + 1].Type = copy[k + 2].Type = 0x7FFFFFFF; copy[k + 1].Object = copy[k + 2].Object = thing; for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); parts = copy; n = k;
    }
    for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n + 2;
}

// The intelligent pointer: { table, object }. The number of living pointers is counted.
struct Pointer { void* Table; void* Item; }; static int g_pointers;
extern "C" void* __fastcall MakePointer(Pointer* self) { self->Table = 0; self->Item = 0; ++g_pointers; return self; }
extern "C" void __fastcall FreePointer(Pointer* self) { CHECK(self->Table != 0); self->Item = (void*)1; --g_pointers; }
extern "C" void __fastcall SetItem(Pointer* self, void*, void* item) { self->Item = item; }
extern "C" void* __fastcall GetItem(Pointer* self) { return self->Item; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
static int Add(Part* parts, int n, long type, void* object) { parts[n].Type = type; parts[n].Object = object; return n + 1; }
static char g_table[4], g_group[0xC0], g_tableThing[0x100], g_other[4];
static bool g_gone;        // no table component: Fable.exe goes on with the place of the pointer, which holds the group itself then
static bool g_state; extern "C" bool __fastcall GetSeatState(void* self, void*, long seat) { CHECK(self == (g_gone ? g_group : g_table) && seat == 5); Log("state"); return g_state; }
#pragma comment(linker, "/alternatename:?GetSeatState@CTCTavernTable@@QAE_NJ@Z=@GetSeatState@12")
extern "C" bool __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsServingPointValid@CAIStateGroup_TavernServer@@QAE_NXZ")

int main()
{
    for (int k = 0; k < 512; ++k) {
        g_state = k & 1; memset(g_tableThing, 0, sizeof g_tableThing);
        Part b[4]; int n = 0; if (k & 8) n = Add(b, n, 0xA2, g_other); if (k & 2) n = Add(b, n, 0xB7, g_other); g_gone = (k & 48) == 48; if (!g_gone) n = Add(b, n, 0xB8, g_table); if (k & 4) n = Add(b, n, 0xB9, g_other); SetParts(g_tableThing, b, n);
        memset(g_group, 0x5A, sizeof g_group); At<void*>(g_group, 0x28) = g_tableThing; At<long>(g_group, 0x94) = 5; char want[sizeof g_group]; memcpy(want, g_group, sizeof want); if (!g_state) At<long>(want, 0x94) = -1;
        CHECK(Function(g_group) == g_state); EXPECT("state "); CHECK(!memcmp(want, g_group, sizeof want));
    }
    printf(g_fails ? "00967250_TEST FAIL\n" : "00967250_TEST PASS\n");
    return g_fails ? 1 : 0;
}
