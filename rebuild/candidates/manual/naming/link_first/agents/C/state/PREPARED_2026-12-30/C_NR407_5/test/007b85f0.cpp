// Behaviour test for 0x007B85F0: CTCTavernTable::SetFood(seat, food) -- the pointer of the seat is set to the food, or to nothing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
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

extern "C" void __fastcall Function(void* self, void*, long seat, void* food);
#pragma comment(linker, "/alternatename:@Function@16=?SetFood@CTCTavernTable@@QAEXJPAVCThingObject@@@Z")

int main()
{
    static char table[0x60]; static Pointer food[6]; char apple[4];
    for (long seat = 0; seat < 6; ++seat) for (int k = 0; k < 2; ++k) {
        int i; for (i = 0; i < 6; ++i) { food[i].Table = &food; food[i].Item = (void*)(0x100 + i); } memset(table, 0x5A, sizeof table); At<void*>(table, 0x28) = food; char before[sizeof table]; memcpy(before, table, sizeof table);
        Function(table, 0, seat, k ? apple : 0); CHECK(g_pointers == 0 && !memcmp(before, table, sizeof table));
        for (i = 0; i < 6; ++i) CHECK(food[i].Table == &food && food[i].Item == (i == seat ? k ? (void*)apple : 0 : (void*)(0x100 + i)));
    }
    printf(g_fails ? "007b85f0_TEST FAIL\n" : "007b85f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
