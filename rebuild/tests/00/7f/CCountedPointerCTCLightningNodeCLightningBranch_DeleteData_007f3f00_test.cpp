// Pass: OK_007f3f00
// Behaviour test for 0x007F3F00 CCountedPointer<CTCLightningNode::CLightningBranch>::DeleteData: a null pointer does nothing; otherwise
// ~CLightningBranch then operator delete on the same pointer.
#include <stdio.h>

static int g_dtor = 0;
static int g_free = 0;
static void* g_freed = 0;

class CTCLightningNode { public: class CLightningBranch { public: ~CLightningBranch(); }; };
CTCLightningNode::CLightningBranch::~CLightningBranch() { g_dtor++; }   // 0x007F2360 (Ego_r.pdb ??1CLightningBranch@CTCLightningNode@@QAE@XZ)
void operator delete(void* p) { g_free++; g_freed = p; }

template <class T> class CCountedPointer {
public:
    static void __fastcall DeleteData(void* data);   // the row: ?DeleteData@?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@SIXPAX@Z
};

int main()
{
    int obj = 7;
    CCountedPointer<CTCLightningNode::CLightningBranch>::DeleteData(&obj);
    if (g_dtor != 1 || g_free != 1 || g_freed != &obj) { printf("FAIL a\n"); return 1; }
    g_dtor = g_free = 0; g_freed = 0;
    CCountedPointer<CTCLightningNode::CLightningBranch>::DeleteData(0);
    if (g_dtor != 0 || g_free != 0) { printf("FAIL b\n"); return 1; }
    printf("OK_007f3f00\n");
    return 0;
}
