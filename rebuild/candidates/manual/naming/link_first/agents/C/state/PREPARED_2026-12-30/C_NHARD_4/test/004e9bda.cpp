// Behaviour test for 0x004E9BDA std::__copy_ptrs<const CShopItemDef*, CShopItemDef*>, linked with the row's object: each element: the base part by CDefClassBase::operator=, then Type and Item (+0x28..+0x47); the end of the written range is returned.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
struct E;
struct STable { void (__fastcall *Destroy)(E* self, void*, int flag); };  // slot 0 of the class table
struct E { STable* Table; long Words[17]; };                              // 0x48 bytes, as CShopItemDef
static void __fastcall DestroyItem(E* self, void*, int flag) { LOG('D', self, flag, 0); }
static STable g_table = { DestroyItem };
static void Put(E& e, long tag) { e.Table = &g_table; for (int i = 0; i < 17; ++i) e.Words[i] = tag * 100 + i; }
static bool Holds(const E& e, long tag) { for (int i = 0; i < 17; ++i) if (e.Words[i] != tag * 100 + i) return false; return e.Table == &g_table; }
struct SVector { E* Start; E* Finish; E* End; };                        // the three words of STLport's vector
extern "C" E* __fastcall AssignBase(E* self, void*, const E& from) { LOG('B', self, &from, 0); return self; }   // the base part (+0x00..0x27) is its own function
#pragma NAME("??4CDefClassBase@@QAEAAV0@ABV0@@Z", "@AssignBase@12")
extern "C" E* __fastcall Copy(const E* first, const E* last, E* to, const char*);
#pragma NAME("@Copy@16", "??$__copy_ptrs@PBVCShopItemDef@@PAV1@@std@@YIPAVCShopItemDef@@PBV1@0PAV1@ABU__false_type@0@@Z")

int main()
{
    static E from[7], to[9];
    for (int n = 0; n <= 6; ++n) {
        g_case = n; g_calls = 0; int i;
        for (i = 0; i < 7; ++i) Put(from[i], 20 + i);
        for (i = 0; i < 9; ++i) Put(to[i], 40 + i);
        E* r = Copy(from, from + n, to + 1, 0);
        CHECK(r == to + 1 + n && g_calls == n);
        for (i = 0; i < n; ++i) {
            CHECK(IS(i, 'B', to + 1 + i, from + i, 0));
            CHECK(memcmp((char*)&to[1 + i] + 0x28, (char*)&from[i] + 0x28, 0x20) == 0);
            for (int k = 0; k < 9; ++k) CHECK(to[1 + i].Words[k] == (41 + i) * 100 + k);          // the base part is left to its function
        }
        CHECK(Holds(to[0], 40)); for (i = n + 1; i < 9; ++i) CHECK(Holds(to[i], 40 + i));
    }
    puts("004e9bda_TEST PASS");
    return 0;
}
