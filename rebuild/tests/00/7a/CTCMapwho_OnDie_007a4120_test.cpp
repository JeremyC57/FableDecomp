// Pass: OK_007a4120
// Behaviour test for 0x007A4120 CCountedPointer<CTCWillLightning::CLightningBeam>::DeleteData: a null pointer does nothing; otherwise ~T then operator delete on the same
// pointer.
#include <stdio.h>

static int g_dtor = 0;
static int g_free = 0;
static void* g_freed = 0;

class CTCWillLightning { public: class CLightningBeam { public: ~CLightningBeam(); }; };
CTCWillLightning::CLightningBeam::~CLightningBeam() { g_dtor++; }   // 0x007A0770 (Ego_r.pdb ??1CLightningBeam@CTCWillLightning@@QAE@XZ)
void operator delete(void* p) { g_free++; g_freed = p; }

template <class T> class CCountedPointer {
public:
    static void __fastcall DeleteData(void* data);   // the row: ?DeleteData@?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@SIXPAX@Z
};

int main()
{
    int obj = 7;
    CCountedPointer<CTCWillLightning::CLightningBeam>::DeleteData(&obj);
    if (g_dtor != 1 || g_free != 1 || g_freed != &obj) { printf("FAIL a\n"); return 1; }
    g_dtor = g_free = 0; g_freed = 0;
    CCountedPointer<CTCWillLightning::CLightningBeam>::DeleteData(0);
    if (g_dtor != 0 || g_free != 0) { printf("FAIL b\n"); return 1; }
    printf("OK_007a4120\n");
    return 0;
}
