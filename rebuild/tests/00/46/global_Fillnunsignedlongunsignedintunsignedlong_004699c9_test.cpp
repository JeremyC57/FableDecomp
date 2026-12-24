#include <stdio.h>

enum ECreatureGeneratorGenerateType { };
namespace std {
template <class I, class N, class T> I __fastcall uninitialized_fill_n(I first, N n, const T& x);   // the row, 0x004699C9
}

typedef ECreatureGeneratorGenerateType TElem;
static void Fill_n_unsigned_long(unsigned long* first, unsigned int count, unsigned long& value)
{
    TElem* last = std::uninitialized_fill_n(reinterpret_cast<TElem*>(first), count, reinterpret_cast<const TElem&>(value));
    if (last != reinterpret_cast<TElem*>(first) + count) printf("FILLN_FAIL return\n");
}

int main()
{
    unsigned long buf[5] = {0,0,0,0,0};
    unsigned long val = 0xABCD1234UL;
    Fill_n_unsigned_long(buf, 3, val);
    int ok = (buf[0]==0xABCD1234UL && buf[1]==0xABCD1234UL && buf[2]==0xABCD1234UL && buf[3]==0 && buf[4]==0);

    // zero count leaves buffer untouched
    unsigned long buf2[2] = {1,2};
    Fill_n_unsigned_long(buf2, 0, val);
    ok = ok && (buf2[0]==1 && buf2[1]==2);

    // full fill
    unsigned long buf3[4] = {9,9,9,9};
    unsigned long v2 = 7UL;
    Fill_n_unsigned_long(buf3, 4, v2);
    ok = ok && (buf3[0]==7 && buf3[1]==7 && buf3[2]==7 && buf3[3]==7);

    if (ok) printf("FILLN_OK\n");
    else printf("FILLN_FAIL\n");
    return ok ? 0 : 1;
}