// Links the row object: std::_Destroy over CTCSmokeGenerator::CGenerationPos ends the pointer at +0x0c of each entry, front to back.
#include <stdio.h>
#include <string.h>
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); };
static int g_destroyed; static const void* g_gone[8];
CBaseIntelligentPointer::~CBaseIntelligentPointer() { if (g_destroyed < 8) g_gone[g_destroyed] = this; ++g_destroyed; }
class CTCSmokeGenerator { public: class CGenerationPos { public: float pos[3]; unsigned long smoke[2]; }; };
namespace std { template<class I> void __fastcall _Destroy(I first, I last); }
#define CHECK(x) if (!(x)) { printf("00722e80_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CTCSmokeGenerator::CGenerationPos list[4];
    CHECK(sizeof list[0] == 0x14)
    std::_Destroy(list, list);
    CHECK(g_destroyed == 0)
    std::_Destroy(list, list + 3);
    CHECK(g_destroyed == 3)
    for (int i = 0; i < 3; ++i) CHECK(g_gone[i] == list[i].smoke)
    std::_Destroy(list + 3, list + 4);
    CHECK(g_destroyed == 4 && g_gone[3] == list[3].smoke)
    printf("00722e80_TEST PASS\n");
    return 0;
}
