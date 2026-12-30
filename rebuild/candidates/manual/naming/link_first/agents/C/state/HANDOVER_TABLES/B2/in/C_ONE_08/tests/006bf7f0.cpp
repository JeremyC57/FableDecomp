#include <cstdio>

class CDefPointeeBase { public:
    char pad0[0x28];
    int* first;
    int* last;
};


class CTCBuyableHouse { public:
    char pad00[0x0c];
    CDefPointeeBase* PDef_Object;          // the offset of engine/CTCBuyableHouse.h
    char pad01[0x100];
    bool HasMultipleDressLevels() const;   // the row (linked)
};

int main()
{
    int arr[4] = {0,1,2,3};

    CTCBuyableHouse h;
    CDefPointeeBase d;

    // null dress -> false
    h.PDef_Object = 0;
    bool r0 = h.HasMultipleDressLevels();

    // 0 elements -> false
    d.first = arr; d.last = arr;
    h.PDef_Object = &d;
    bool r1 = h.HasMultipleDressLevels();

    // 1 element -> false
    d.first = arr; d.last = arr + 1;
    bool r2 = h.HasMultipleDressLevels();

    // 2 elements -> true
    d.first = arr; d.last = arr + 2;
    bool r3 = h.HasMultipleDressLevels();

    // 4 elements -> true
    d.first = arr; d.last = arr + 4;
    bool r4 = h.HasMultipleDressLevels();

    if (!r0 && !r1 && !r2 && r3 && r4) {
        printf("PASS_HASMULTIPLEDRESSLEVELS\n");
        return 0;
    }
    printf("FAIL %d %d %d %d %d\n", r0, r1, r2, r3, r4);
    return 1;
}