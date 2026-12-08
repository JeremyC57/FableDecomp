// Pass: OK_00668ed0
// Behaviour test for 0x00668ED0 boost::checked_delete<CThingBodyReorienter>: a null pointer does nothing; otherwise ~CThingBodyReorienter
// then operator delete on the same pointer.
#include <stdio.h>

static int g_dtor = 0;
static int g_free = 0;
static void* g_freed = 0;

class CThingBodyReorienter { public: int pad[9]; ~CThingBodyReorienter(); };
CThingBodyReorienter::~CThingBodyReorienter() { g_dtor++; }   // 0x00863790 (Ego_r.pdb ??1CThingBodyReorienter@@QAE@XZ)
void operator delete(void* p) { if (g_dtor == 0) return; g_free++; g_freed = p; }

namespace boost { template <class T> void __fastcall checked_delete(T* x); }   // the row

int main()
{

    static int storage[16];
    CThingBodyReorienter* obj = (CThingBodyReorienter*)storage;
    boost::checked_delete(obj);
    if (g_dtor != 1 || g_free != 1 || g_freed != storage) { printf("FAIL a\n"); return 1; }
    g_dtor = g_free = 0; g_freed = 0;
    boost::checked_delete((CThingBodyReorienter*)0);
    if (g_dtor != 0 || g_free != 0) { printf("FAIL b\n"); return 1; }
    printf("OK_00668ed0\n");
    return 0;
}
