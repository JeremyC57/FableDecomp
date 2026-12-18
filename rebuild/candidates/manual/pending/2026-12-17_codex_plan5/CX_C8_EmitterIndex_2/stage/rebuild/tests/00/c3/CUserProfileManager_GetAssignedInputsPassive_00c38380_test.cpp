#include <cstdio>

class CEmitterKey {
public:
    unsigned long Low, High;
};

bool __fastcall operator<(const CEmitterKey& self, const CEmitterKey& other)
{
    if (self.High == other.High)
        return self.Low < other.Low;
    return self.High < other.High;
}

int main()
{
    CEmitterKey p1 = {5, 10};
    CEmitterKey p2 = {7, 10};
    CEmitterKey p3 = {5, 11};
    CEmitterKey p4 = {5, 10};

    bool ok = true;
    // equal high, lower low -> true
    if ((p1 < p2) != true) ok = false;
    // equal high, higher low -> false
    if ((p2 < p1) != false) ok = false;
    // lower high -> true regardless of low
    if ((p1 < p3) != true) ok = false;
    // higher high -> false
    if ((p3 < p1) != false) ok = false;
    // fully equal -> false (not less)
    if ((p1 < p4) != false) ok = false;

    if (ok) printf("OK_00c38380\n");
    else    printf("FAIL_00c38380\n");
    return ok ? 0 : 1;
}