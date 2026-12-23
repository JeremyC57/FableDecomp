#include <stdio.h>

enum EHeroAbility { EHA_TEST };
namespace std {
template <class _ForwardIter, class _Size, class _Tp>
_ForwardIter __fastcall uninitialized_fill_n(_ForwardIter first, _Size n, const _Tp& x);   // the row
}

int main()
{
    EHeroAbility buf[8];
    for (int i = 0; i < 8; ++i) buf[i] = (EHeroAbility)0;
    EHeroAbility v = (EHeroAbility)0x2BCD1234;

    EHeroAbility* end = std::uninitialized_fill_n(&buf[0], 5u, v);

    int ok = 1;
    if (end != buf + 5) ok = 0;
    for (int i = 0; i < 5; ++i) if (buf[i] != (EHeroAbility)0x2BCD1234) ok = 0;
    for (int i = 5; i < 8; ++i) if (buf[i] != (EHeroAbility)0) ok = 0;

    EHeroAbility v2 = (EHeroAbility)0x11111111;
    EHeroAbility* end0 = std::uninitialized_fill_n(&buf[0], 0u, v2);
    if (end0 != buf) ok = 0;
    if (buf[0] != (EHeroAbility)0x2BCD1234) ok = 0;

    if (ok) printf("FILLN_OK\n");
    else printf("FILLN_FAIL\n");
    return ok ? 0 : 1;
}
