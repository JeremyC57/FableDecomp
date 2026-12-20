#include <cstdio>

class CTCInventoryItem { public:
    char pad[0x44];
    void* f44;
};

static int g_freed = 0;
static void* g_last_free = 0;
static int g_base_called = 0;

static int g_free_hook = 0;   // the CRT frees its own blocks before main: count only the frees under test
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return; g_freed++; g_last_free = p; }
class CParentDefClassBase {
public:
    virtual ~CParentDefClassBase();
};
CParentDefClassBase::~CParentDefClassBase()
{
    CTCInventoryItem* self = (CTCInventoryItem*)this; (void)self; g_base_called++;
}

// CX1 kit DEFDTOR_1: the row is now the compiler-generated destructor ??1CSpecialAbilitiesCreatureTintDef@@UAE@XZ (no free stand-in any more); the test reaches it
// through the row's own Destroy function, which calls it qualified.
class CSpecialAbilitiesCreatureTintDef;                                  // the row's class (engine/CSpecialAbilitiesCreatureTintDef.h); only its address is passed here
void DestroyCSpecialAbilitiesCreatureTintDef(CSpecialAbilitiesCreatureTintDef* def);   // defined by the row: calls the compiler-generated destructor qualified
static void CallDtor(void* object) { DestroyCSpecialAbilitiesCreatureTintDef((CSpecialAbilitiesCreatureTintDef*)object); }

int main()
{
    g_free_hook = 1;   // from here on free() is the hooked MSVCR71 free (0x00BFEA14)
    // case 1: f44 non-null -> free called, base called
    CTCInventoryItem a; a.f44 = (void*)0x1234;
    CallDtor(&a);
    bool ok1 = (g_freed == 1) && (g_last_free == (void*)0x1234) && (g_base_called == 1);

    // case 2: f44 null -> no free, base still called
    g_freed = 0; g_base_called = 0; g_last_free = 0;
    CTCInventoryItem b; b.f44 = 0;
    CallDtor(&b);
    bool ok2 = (g_freed == 0) && (g_base_called == 1);

    if (ok1 && ok2)
        printf("004583fa_TEST PASS\n");
    else
        printf("FAIL %d %d\n", (int)ok1, (int)ok2);
    return 0;
}