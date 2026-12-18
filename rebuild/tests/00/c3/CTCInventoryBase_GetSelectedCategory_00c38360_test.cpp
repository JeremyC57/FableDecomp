#include <cstdio>

class CEmitterKey {
public:
    unsigned long Low, High;
};

bool __fastcall operator==(const CEmitterKey& self, const CEmitterKey& other);

int main()
{
    unsigned long A = 0x1000;
    unsigned long B = 0x2000;

    CEmitterKey s0; s0.Low = A; s0.High = B;
    CEmitterKey o0; o0.Low = A; o0.High = B;   // both equal -> true
    CEmitterKey o1; o1.Low = A; o1.High = A;   // f4 differ -> false
    CEmitterKey o2; o2.Low = B; o2.High = B;   // f4 same, f0 differ -> false

    bool ok = true;
    ok = ok && ((s0 == o0) == true);
    ok = ok && ((s0 == o1) == false);
    ok = ok && ((s0 == o2) == false);

    if (ok) printf("GETSELCAT_OK\n");
    else    printf("GETSELCAT_FAIL\n");
    return ok ? 0 : 1;
}