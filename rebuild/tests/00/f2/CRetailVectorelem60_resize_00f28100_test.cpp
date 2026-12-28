// Behaviour test for 0x00F28100, std::vector<CArenaWaveDef>::resize(n, x). It links the row's object.
// A shorter size erases the tail; an equal or a longer one asks for the missing copies of x at the end, by the very address of x that was given.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Resize@16=?resize@?$vector@VCArenaWaveDef@@V?$allocator@VCArenaWaveDef@@@std@@@std@@QAEXIABVCArenaWaveDef@@@Z")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCArenaWaveDef@@V?$allocator@VCArenaWaveDef@@@std@@@std@@QAEPAVCArenaWaveDef@@PAV3@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@VCArenaWaveDef@@V?$allocator@VCArenaWaveDef@@@std@@@std@@QAEXPAVCArenaWaveDef@@IABV3@@Z=@FillInsert@20")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Wave { unsigned char Body[0x3C]; };
struct Vector { Wave* First; Wave* Last; Wave* End; };
extern "C" void __fastcall Resize(Vector* vector, int, unsigned int size, const Wave* value);

static Wave g_waves[12], g_value;
static Vector g_vector;
static int g_erases, g_inserts;
static Wave* g_from;
static Wave* g_to;
static unsigned int g_count;
static const Wave* g_given;
extern "C" Wave* __fastcall Erase(Vector* vector, int, Wave* first, Wave* last) { if (vector == &g_vector) ++g_erases; g_from = first; g_to = last; return first; }
extern "C" void __fastcall FillInsert(Vector* vector, int, Wave* position, unsigned int count, const Wave* value) { if (vector == &g_vector) ++g_inserts; g_from = position; g_count = count; g_given = value; }

int main()
{
    for (int size = 0; size <= 10; ++size) for (int wanted = 0; wanted <= 10; ++wanted) {
        Vector vector = { g_waves + 1, g_waves + 1 + size, g_waves + 12 };
        g_vector = vector; g_erases = g_inserts = 0; g_from = g_to = 0; g_count = 0; g_given = 0;
        Resize(&g_vector, 0, wanted, &g_value);
        bool right = wanted < size ? g_erases == 1 && !g_inserts && g_from == g_waves + 1 + wanted && g_to == g_waves + 1 + size
                                   : !g_erases && g_inserts == 1 && g_from == g_waves + 1 + size && g_count == (unsigned int)(wanted - size) && g_given == &g_value;
        if (!right || std::memcmp(&g_vector, &vector, sizeof vector)) { std::printf("00f28100_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00f28100_TEST PASS\n");
    return 0;
}
