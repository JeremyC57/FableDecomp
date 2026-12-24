#include <cstdio>
#include "engine/EOpinionAttitudeType.h"

namespace std {
template <class _ForwardIter, class _Size, class _Tp> _ForwardIter __fastcall uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x);   // the row
}
static EOpinionAttitudeType* FillN(unsigned long* first, unsigned int count, const unsigned long& value)
{
    return std::uninitialized_fill_n((EOpinionAttitudeType*)first, count, (const EOpinionAttitudeType&)value);
}

int main()
{
    unsigned long buf[8];
    for (int i = 0; i < 8; ++i) buf[i] = 0xDEADBEEFul;

    unsigned long val = 0x11223344ul;
    bool ok = (unsigned long*)FillN(buf, 5u, val) == buf + 5;   // returns the end of the filled range
    for (int i = 0; i < 5; ++i) if (buf[i] != 0x11223344ul) ok = false;
    for (int i = 5; i < 8; ++i) if (buf[i] != 0xDEADBEEFul) ok = false;

    // count == 0 : no writes
    unsigned long buf2[3] = { 1ul, 2ul, 3ul };
    unsigned long v2 = 9ul;
    FillN(buf2, 0u, v2);
    if (buf2[0] != 1ul || buf2[1] != 2ul || buf2[2] != 3ul) ok = false;

    // single element
    unsigned long one = 7ul;
    unsigned long vv = 0x55u;
    FillN(&one, 1u, vv);
    if (one != 0x55u) ok = false;

    if (ok) printf("FILLN_OK_47232b\n");
    else    printf("FILLN_FAIL\n");
    return ok ? 0 : 1;
}