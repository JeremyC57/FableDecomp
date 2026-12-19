// Behaviour test for 00aac6c0 CCountedPointer<CSoundEmitterLH::CActiveSound>::DeleteData (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int deleted = 0; struct B { virtual ~B() { ++deleted; } };
static void __fastcall DeleteData(void* p) { delete static_cast<B*>(p); }
int main(void)
{
    DeleteData(0); OK(deleted == 0); DeleteData(new B); OK(deleted == 1);
    if (bad) { printf("00aac6c0_TEST FAIL\n"); return 1; }
    printf("00aac6c0_TEST PASS\n");
    return 0;
}
