// Pass: 009a73b0_TEST PASS
// Behaviour test for 0x009A73B0 CCountedPointer<CProfileManager>::DeleteData: a null pointer does nothing; otherwise ~T then operator delete on the same
// pointer.
#include <stdio.h>

static int g_dtor = 0;
static int g_free = 0;
static void* g_freed = 0;

class CProfileManager { public: ~CProfileManager(); };
CProfileManager::~CProfileManager() { g_dtor++; }   // 0x009F9020 (Ego_r.pdb ??1CProfileManager@@QAE@XZ)
void operator delete(void* p) { g_free++; g_freed = p; }

template <class T> class CCountedPointer {
public:
    static void __fastcall DeleteData(void* data);   // the row: ?DeleteData@?$CCountedPointer@VCProfileManager@@@@SIXPAX@Z
};

int main()
{
    int obj = 7;
    CCountedPointer<CProfileManager>::DeleteData(&obj);
    if (g_dtor != 1 || g_free != 1 || g_freed != &obj) { printf("FAIL a\n"); return 1; }
    g_dtor = g_free = 0; g_freed = 0;
    CCountedPointer<CProfileManager>::DeleteData(0);
    if (g_dtor != 0 || g_free != 0) { printf("FAIL b\n"); return 1; }
    printf("009a73b0_TEST PASS\n");
    return 0;
}
