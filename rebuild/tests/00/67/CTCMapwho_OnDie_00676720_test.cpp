// Pass: OK_00676720
// Behaviour test for 0x00676720 CCountedPointer<CRandomAppearanceMorph>::DeleteData: a null pointer does nothing; otherwise
// ~CRandomAppearanceMorph then operator delete on the same pointer.
#include <stdio.h>

static int g_dtor = 0;
static int g_free = 0;
static void* g_freed = 0;

class CRandomAppearanceMorph { public: ~CRandomAppearanceMorph(); };
CRandomAppearanceMorph::~CRandomAppearanceMorph() { g_dtor++; }   // 0x00675B10 (Ego_r.pdb ??1CRandomAppearanceMorph@@QAE@XZ)
void operator delete(void* p) { if (g_dtor == 0) return; g_free++; g_freed = p; }

template <class T> class CCountedPointer {
public:
    static void __fastcall DeleteData(void* data);   // the row: ?DeleteData@?$CCountedPointer@VCRandomAppearanceMorph@@@@SIXPAX@Z
};

int main()
{
    int obj = 7;
    CCountedPointer<CRandomAppearanceMorph>::DeleteData(&obj);
    if (g_dtor != 1 || g_free != 1 || g_freed != &obj) { printf("FAIL a\n"); return 1; }
    g_dtor = g_free = 0; g_freed = 0;
    CCountedPointer<CRandomAppearanceMorph>::DeleteData(0);
    if (g_dtor != 0 || g_free != 0) { printf("FAIL b\n"); return 1; }
    printf("OK_00676720\n");
    return 0;
}
