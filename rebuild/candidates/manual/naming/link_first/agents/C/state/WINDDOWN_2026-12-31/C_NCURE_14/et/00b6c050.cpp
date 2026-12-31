// Links the row's object: std::vector<CVertexShader>::erase(first, last). The elements behind last are assigned to the places from first on (the shader of a place loses a user and is deleted by its table entry 0 when that was the last
// one, the assigned one gets a user), the places left over are ended by their own table entry 0, and first comes back.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Shader { void* const* Table; unsigned long a[3]; long Refs; };
struct Element { void* const* Table; Shader* Item; };
struct Vector { Element *first, *last, *end; };
static int g_ended = 0, g_deleted = 0; static Shader g_shaders[6]; static Element g_row[7];
static void __fastcall Release(Shader* item) { if (item && --item->Refs == 0) ++g_deleted; }
static void* __fastcall DeleteShader(Shader* self, int, unsigned int flags) { CHECK(flags == 1 && self->Refs == 0); ++g_deleted; return self; }
static void* __fastcall EndElement(Element* self, int, unsigned int flags) { CHECK(flags == 0); ++g_ended; Release(self->Item); self->Item = 0; self->Table = 0; return self; }
static void* const g_shader_table[1] = { (void*)DeleteShader }; static void* const g_table[1] = { (void*)EndElement };
extern "C" Element* __fastcall Row(Vector* self, int, Element* first, Element* last);
#pragma comment(linker, "/alternatename:@Row@16=?erase@?$vector@VCVertexShader@@V?$allocator@VCVertexShader@@@std@@@std@@QAEPAVCVertexShader@@PAV3@0@Z")
int main()
{
    int n, a, b, extra, i, k;
    for (n = 0; n < 7; ++n) for (a = 0; a <= n; ++a) for (b = a; b <= n; ++b) for (extra = 0; extra < 2; ++extra) {
        if (a == b && b < n && !extra) continue;                                       // an element assigned to itself lets its shader go before it takes it
        Vector v = { g_row, g_row + n, g_row + 7 }; g_ended = g_deleted = 0;
        for (i = 0; i < 6; ++i) { g_shaders[i].Table = g_shader_table; g_shaders[i].Refs = 1 + extra; }                 // extra: one user outside of the vector
        for (i = 0; i < 7; ++i) { g_row[i].Table = g_table; g_row[i].Item = i < n ? &g_shaders[i] : 0; }
        CHECK(Row(&v, 0, g_row + a, g_row + b) == g_row + a); CHECK(v.first == g_row && v.last == g_row + n - (b - a) && v.end == g_row + 7 && g_ended == b - a && g_deleted == (extra ? 0 : b - a));
        for (i = k = 0; i < n; ++i) { bool gone = i >= a && i < b; if (!gone) CHECK(g_row[k++].Item == &g_shaders[i]); CHECK(g_shaders[i].Refs == extra + !gone); }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b6c050_TEST PASS\n");
    return 0;
}
