#include <stdio.h>

class CTCInventoryExperience { public:
    struct ExperienceSpendInfo { long currentSpend, initialSpend, levelUpSpend; };
};
typedef CTCInventoryExperience::ExperienceSpendInfo ExperienceSpendInfo;
namespace std {
template <class _ForwardIter, class _Tp> void __fastcall fill(_ForwardIter __first, _ForwardIter __last, const _Tp& __value);   // the row
}

int main()
{
    ExperienceSpendInfo buf[5];
    for (int i = 0; i < 5; ++i) { buf[i].currentSpend = 0xDEAD; buf[i].initialSpend = 0; buf[i].levelUpSpend = 0; }

    ExperienceSpendInfo val;
    val.currentSpend = 0x11111111;
    val.initialSpend = 0x22222222;
    val.levelUpSpend = 0x33333333;

    // fill middle 3 [1,4)
    std::fill(&buf[1], &buf[4], val);

    int ok = 1;
    if (buf[0].currentSpend != 0xDEAD) ok = 0;
    if (buf[4].currentSpend != 0xDEAD) ok = 0;
    for (int i = 1; i <= 3; ++i) {
        if (buf[i].currentSpend != 0x11111111) ok = 0;
        if (buf[i].initialSpend != 0x22222222) ok = 0;
        if (buf[i].levelUpSpend != 0x33333333) ok = 0;
    }

    // empty range = no-op
    ExperienceSpendInfo one; one.currentSpend = 7; one.initialSpend = 7; one.levelUpSpend = 7;
    std::fill(&one, &one, val);
    if (one.currentSpend != 7) ok = 0;

    printf(ok ? "FILL_PASS_OK\n" : "FILL_FAIL\n");
    return ok ? 0 : 1;
}