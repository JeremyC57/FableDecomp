// Pass: OK_006baa70
// Behaviour test for 0x006BAA70 CCountedPointer<CFaction>::DeleteData: a null pointer does nothing; otherwise ~CFaction then operator delete.
#include <stdio.h>

static int g_dtor = 0;
static int g_free = 0;
static void* g_freed = 0;

class CFaction { public: ~CFaction(); };   // 0x006BA6D0 (Ego_r.pdb ??1CFaction@@QAE@XZ)
CFaction::~CFaction() { g_dtor++; }
void operator delete(void* p) { g_free++; g_freed = p; }

template <class T> class CCountedPointer {
public:
    static void __fastcall DeleteData(void* data);   // the row: ?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z
};

int main()
{
    int obj = 7;
    CCountedPointer<CFaction>::DeleteData(&obj);
    if (g_dtor != 1 || g_free != 1 || g_freed != &obj) { printf("FAIL a\n"); return 1; }
    g_dtor = g_free = 0; g_freed = 0;
    CCountedPointer<CFaction>::DeleteData(0);
    if (g_dtor != 0 || g_free != 0) { printf("FAIL b\n"); return 1; }
    printf("OK_006baa70\n");
    return 0;
}
