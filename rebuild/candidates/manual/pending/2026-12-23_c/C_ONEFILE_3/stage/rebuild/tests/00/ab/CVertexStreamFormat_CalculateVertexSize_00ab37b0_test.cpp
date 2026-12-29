// Behaviour test for 0x00AB37B0, CVertexStreamFormat::CalculateVertexSize() const. It links the row's object.
// The sum of the sizes of all elements: element list at +4, eight bytes each, the type second. An empty list counts 0.
// Every type counts at every place of the list; the format and the list are not written.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=?CalculateVertexSize@CVertexStreamFormat@@QBEKXZ")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@U_D3DVERTEXELEMENT9@@V?$allocator@U_D3DVERTEXELEMENT9@@@std@@@std@@QAEXPAU_D3DVERTEXELEMENT9@@IABU3@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?D3DTypes@CVertexShaderInput@@0QBJB=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
static const unsigned long g_sizes[16] = { 4, 8, 12, 16, 4, 4, 8, 4, 2, 4, 6, 8, 4, 4, 0, 0 };      // jump table of 0x00AB3740: types 0 to 13, everything above counts 0
struct Element { unsigned long Register; unsigned long DataType; };
struct Format { void* VTable; Element* Start; Element* Finish; Element* End; };
extern "C" unsigned long __fastcall Run(const Format* format);
#define CHECK(x) if (!(x)) { std::printf("00ab37b0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    Element e[40], kept[40];
    for (int seed = 0; seed < 16; ++seed) for (int from = 0; from < 3; ++from) for (int n = 0; n <= 33; ++n) {
        for (int i = 0; i < 40; ++i) { e[i].Register = 0x01010101ul * (i + seed); e[i].DataType = (seed + i * 7) % 16; }
        std::memcpy(kept, e, sizeof e); Format f = { 0, e + from, e + from + n, e + 40 }, g = f;
        unsigned long sum = 0; for (int k = 0; k < n; ++k) sum += g_sizes[(seed + (from + k) * 7) % 16];
        CHECK(Run(&f) == sum); CHECK(!std::memcmp(&f, &g, sizeof f) && !std::memcmp(kept, e, sizeof e));
    }
    Format none = { 0, 0, 0, 0 }; CHECK(Run(&none) == 0);
    std::printf("00ab37b0_TEST PASS\n");
    return 0;
}
