// Behaviour test for 0x006C1BE0, linked with the row object: ~CTCBuyableHouse destroys WifeLivingHere +0x38, DressingSignPost +0x2C and MainSignPost +0x24,
// lets go of PDef +0x0C (slot 1 of the def when its count comes to 0), clears it, and runs ~CTCBase; it frees nothing.
#include <stdio.h>

class CThing;
class CTCBase { public: virtual ~CTCBase(); };
class CTCBuyableHouse : public CTCBase { public: virtual ~CTCBuyableHouse(); };   // only named here: the object below is plain memory
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); };

static unsigned char g_object[0x4C];
static int g_step[8], g_steps = 0;                              // what ran: offset of the member; 0x100 the def, 0x200 the base
static void Step(int what) { if (g_steps < 8) g_step[g_steps++] = what; }
static int At(const void* p) { return (int)((const unsigned char*)p - g_object); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Step(At(this)); }
CTCBase::~CTCBase() { Step(At(this) + 0x200); }

class CDef { public:                                            // the pointee: count at +4, slot 1 lets it go
    long Count;
    virtual void Slot0() { Step(-1); }
    virtual void Release() { Step(0x100); }
};

static bool Run(CDef* def, long count)
{
    static const int member[3] = { 0x38, 0x2C, 0x24 };
    if (def) def->Count = count;
    *(CDef**)(g_object + 0x0C) = def;
    g_steps = 0;
    ((CTCBuyableHouse*)g_object)->CTCBuyableHouse::~CTCBuyableHouse();
    int n = 0;
    for (int i = 0; i < 3; ++i) if (g_step[n++] != member[i]) return false;
    if (def && count == 1 && g_step[n++] != 0x100) return false;
    if (g_step[n++] != 0x200) return false;
    return g_steps == n && *(CDef**)(g_object + 0x0C) == 0 && (!def || def->Count == count - 1);
}

int main()
{
    static CDef def;
    int bad = 0;
    if (!Run(&def, 1)) bad |= 1;
    if (!Run(&def, 2)) bad |= 2;
    if (!Run(0, 0)) bad |= 4;
    if (bad) { printf("006c1be0_TEST FAIL %d\n", bad); return 1; }
    printf("006c1be0_TEST PASS\n");
    return 0;
}
