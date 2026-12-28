// Behaviour test for 0x00442770, std::vector<float>::resize(n, x). It links the row's object.
// A shorter size only moves the end; an equal or a longer one asks for the missing copies of x at the end, by the very address of x that was given.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Resize@16=?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@MV?$allocator@M@std@@@std@@QAEXPAMIABM@Z=@FillInsert@20")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Vector { float* First; float* Last; float* End; };
extern "C" void __fastcall Resize(Vector* vector, int, unsigned int size, const float* value);

static float g_values[12];
static Vector g_vector;
static int g_inserts;
static float* g_position;
static unsigned int g_count;
static const float* g_given;
extern "C" void __fastcall FillInsert(Vector* vector, int, float* position, unsigned int count, const float* value) { if (vector == &g_vector) ++g_inserts; g_position = position; g_count = count; g_given = value; }

int main()
{
    static const float value = 2.5f;
    for (int size = 0; size <= 10; ++size) for (int wanted = 0; wanted <= 10; ++wanted) {
        for (int i = 0; i < 12; ++i) g_values[i] = i + 0.25f;
        Vector vector = { g_values + 1, g_values + 1 + size, g_values + 12 };
        g_vector = vector; g_inserts = 0; g_position = 0; g_count = 0; g_given = 0;
        Resize(&g_vector, 0, wanted, &value);
        if (wanted < size) vector.Last = g_values + 1 + wanted;
        bool right = wanted < size ? !g_inserts : g_inserts == 1 && g_position == g_values + 1 + size && g_count == (unsigned int)(wanted - size) && g_given == &value;
        if (!right || std::memcmp(&g_vector, &vector, sizeof vector)) { std::printf("00442770_TEST FAIL line %d\n", __LINE__); return 1; }
        for (int i = 0; i < 12; ++i) if (g_values[i] != i + 0.25f) { std::printf("00442770_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00442770_TEST PASS\n");
    return 0;
}
