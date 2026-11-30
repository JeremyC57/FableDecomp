// behaviour test for 0x00458C66 CMeleeCombatAbilityDef::~CMeleeCombatAbilityDef (the implicit destructor): ~CHeroAbilityStatPackage at
// +0x68 (an empty STLport tree: clear() does nothing when the count is 0, then the header node is freed), the ValidWeaponClasses storage
// at +0x50 freed when non-null, then ~CParentDefClassBase (tail jump). Links against the row object (??1CMeleeCombatAbilityDef@@UAE@XZ).
#include <stdio.h>

class CParentDefClassBase {
public:
    virtual ~CParentDefClassBase();
};
class CMeleeCombatAbilityDef : public CParentDefClassBase {
public:
    virtual ~CMeleeCombatAbilityDef();                    // defined by the row object
};

static int g_base = 0;
static int g_free = 0;
static void* g_freed[4];
static int g_free_hook = 0;   // the CRT frees its own blocks before main: count only the frees under test
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return;
    if (g_free < 4) g_freed[g_free] = p;
    g_free++;
}
CParentDefClassBase::~CParentDefClassBase()
{
    g_base++;
}

int main()
{
    g_free_hook = 1;
    unsigned char buf[0x80];
    unsigned char header[0x14];
    for (int i = 0; i < 0x80; ++i) buf[i] = 0;
    for (int j = 0; j < 0x14; ++j) header[j] = 0;
    CMeleeCombatAbilityDef* obj = (CMeleeCombatAbilityDef*)buf;

    // tree header node at +0x68 (count +0x6C = 0), vector storage at +0x50 non-null: both freed, tree first
    void* marker = (void*)0x12345678;
    *(void**)(buf + 0x68) = header;
    *(void**)(buf + 0x50) = marker;
    obj->CMeleeCombatAbilityDef::~CMeleeCombatAbilityDef();
    int ok1 = (g_free == 2 && g_freed[0] == header && g_freed[1] == marker && g_base == 1);

    // no header node, no vector storage: nothing freed, the base destructor still runs
    g_free = 0; g_base = 0;
    *(void**)(buf + 0x68) = 0;
    *(void**)(buf + 0x50) = 0;
    obj->CMeleeCombatAbilityDef::~CMeleeCombatAbilityDef();
    int ok2 = (g_free == 0 && g_base == 1);

    if (ok1 && ok2)
        printf("PASS_00458c66\n");
    else
        printf("FAIL_00458c66 %d %d\n", ok1, ok2);
    return 0;
}
