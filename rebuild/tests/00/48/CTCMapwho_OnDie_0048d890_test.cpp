// Pass: OK_0048d890
// Behaviour test for 0x0048D890 CCountedPointer<CHeroLogBook>::DeleteData: a null pointer does nothing; otherwise ~CHeroLogBook then operator delete on the
// same pointer.
#include <stdio.h>

static int g_dtor = 0;
static int g_free = 0;
static void* g_freed = 0;

class CHeroLogBook { public: ~CHeroLogBook(); };
CHeroLogBook::~CHeroLogBook() { g_dtor++; }   // 0x0048D7C0 (Ego_r.pdb / FableWin.pdb ??1CHeroLogBook@@QAE@XZ)
void operator delete(void* p) { g_free++; g_freed = p; }

template <class T> class CCountedPointer {
public:
    static void __fastcall DeleteData(void* data);   // the row: ?DeleteData@?$CCountedPointer@VCHeroLogBook@@@@SIXPAX@Z
};

int main()
{
    int obj = 7;
    CCountedPointer<CHeroLogBook>::DeleteData(&obj);
    if (g_dtor != 1 || g_free != 1 || g_freed != &obj) { printf("FAIL a\n"); return 1; }
    g_dtor = g_free = 0; g_freed = 0;
    CCountedPointer<CHeroLogBook>::DeleteData(0);
    if (g_dtor != 0 || g_free != 0) { printf("FAIL b\n"); return 1; }
    printf("OK_0048d890\n");
    return 0;
}
