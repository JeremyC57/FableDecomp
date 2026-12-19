#include <cstdio>
#include "rebuild_abi.h"

class CPatchTesselationEdgeStrip;
// CX1 kit DEFDTOR_1: the row is now the compiler-generated destructor ??1CSpecialAbilitiesTurncoatSpellDef@@UAE@XZ (no free stand-in any more); the test reaches it
// through the row's own Destroy function, which calls it qualified.
class CSpecialAbilitiesTurncoatSpellDef;                                  // the row's class (engine/CSpecialAbilitiesTurncoatSpellDef.h); only its address is passed here
void DestroyCSpecialAbilitiesTurncoatSpellDef(CSpecialAbilitiesTurncoatSpellDef* def);   // defined by the row: calls the compiler-generated destructor qualified
static void CallDtor(void* object) { DestroyCSpecialAbilitiesTurncoatSpellDef((CSpecialAbilitiesTurncoatSpellDef*)object); }

static int g_freed = 0;
// spy on the MSVCR71 free thunk (0x00BFEA14) the source calls; it never releases (test objects live on the stack)
static int g_armed = 0;   // armed only around the call under test (CRT start-up/exit frees are ignored)
extern "C" void __cdecl free(void* p_) { void* p = (void*)p_; if (!g_armed) return; if (p) ++g_freed; }

class CPatchTesselationEdgeStrip { public:
    char pad00[0x3c];
    void* p3c;
    char pad40[0x48 - 0x40];
    void* p48;
    char pad4c[0x54 - 0x4c];
    void* p54;
    char pad58[0x60 - 0x58];
    void* p60;
    char pad64[0x6c - 0x64];
    void* p6c;
};

static int g_base = 0;
class CParentDefClassBase {
public:
    virtual ~CParentDefClassBase();
};
CParentDefClassBase::~CParentDefClassBase()
{
     ++g_base;
}

int main() {
    CPatchTesselationEdgeStrip obj;
    obj.p3c = (void*)1;
    obj.p48 = (void*)2;
    obj.p54 = 0;          // exercise the null-skip path
    obj.p60 = (void*)4;
    obj.p6c = (void*)5;
    g_armed = 1; CallDtor(&obj); g_armed = 0;
    if (g_freed == 4 && g_base == 1) {
        printf("OK_00457ae4_DTOR\n");
    } else {
        printf("FAIL freed=%d base=%d\n", g_freed, g_base);
    }
    return 0;
}