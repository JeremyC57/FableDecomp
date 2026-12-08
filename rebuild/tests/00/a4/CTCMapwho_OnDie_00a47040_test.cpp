// Pass: 00a47040_TEST PASS
// Behaviour test for 0x00A47040 CCountedPointer<C3DSkeletalMorphParameter::CShared>::DeleteData: a null pointer does nothing; otherwise ~CShared then
// operator delete on the same pointer.
#include <stdio.h>

static int g_dtor = 0;
static int g_free = 0;
static void* g_freed = 0;

class C3DSkeletalMorphParameter { public: class CShared { public: ~CShared(); }; };
C3DSkeletalMorphParameter::CShared::~CShared() { g_dtor++; }   // 0x00A46D90 (FableWin.pdb ??1CShared@C3DSkeletalMorphParameter@@QAE@XZ)
void operator delete(void* p) { g_free++; g_freed = p; }

template <class T> class CCountedPointer {
public:
    static void __fastcall DeleteData(void* data);   // the row: ?DeleteData@?$CCountedPointer@VCShared@C3DSkeletalMorphParameter@@@@SIXPAX@Z
};

int main()
{
    int obj = 7;
    CCountedPointer<C3DSkeletalMorphParameter::CShared>::DeleteData(&obj);
    if (g_dtor != 1 || g_free != 1 || g_freed != &obj) { printf("FAIL a\n"); return 1; }
    g_dtor = g_free = 0; g_freed = 0;
    CCountedPointer<C3DSkeletalMorphParameter::CShared>::DeleteData(0);
    if (g_dtor != 0 || g_free != 0) { printf("FAIL b\n"); return 1; }
    printf("00a47040_TEST PASS\n");
    return 0;
}
