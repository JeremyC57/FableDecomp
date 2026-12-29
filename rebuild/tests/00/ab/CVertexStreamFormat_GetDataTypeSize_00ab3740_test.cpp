// Behaviour test for 0x00AB3740, CVertexStreamFormat::GetDataTypeSize(type). It links the row's object.
// Bytes of one element of each type; a value outside 0 to 13 gives 0.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=?GetDataTypeSize@CVertexStreamFormat@@SIKW4EVertexStreamDataType@@@Z")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@U_D3DVERTEXELEMENT9@@V?$allocator@U_D3DVERTEXELEMENT9@@@std@@@std@@QAEXPAU_D3DVERTEXELEMENT9@@IABU3@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?D3DTypes@CVertexShaderInput@@0QBJB=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
static const unsigned long g_sizes[16] = { 4, 8, 12, 16, 4, 4, 8, 4, 2, 4, 6, 8, 4, 4, 0, 0 };      // jump table of 0x00AB3740: types 0 to 13, everything above counts 0
extern "C" unsigned long __fastcall Run(unsigned long type);
#define CHECK(x) if (!(x)) { std::printf("00ab3740_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    for (unsigned long t = 0; t < 1000; ++t) CHECK(Run(t) == (t < 16 ? g_sizes[t] : 0));
    CHECK(Run(0x7ffffffful) == 0); CHECK(Run(0x80000000ul) == 0); CHECK(Run(0xfffffffful) == 0);
    std::printf("00ab3740_TEST PASS\n");
    return 0;
}
