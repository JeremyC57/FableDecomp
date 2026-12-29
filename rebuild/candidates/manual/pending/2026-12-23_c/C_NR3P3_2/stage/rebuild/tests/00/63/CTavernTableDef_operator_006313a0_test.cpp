// Behaviour test for 0x006313A0 CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, ..>::operator=, linked with the row object. The operator= of the
// pair vector 0x00431F90 is a stub that records its two sides; behind it only the flag byte +0x0d is copied.
#include <stdio.h>
#include <string.h>

class CDefClassBase { public: class CSubDefInfo; };
namespace std {
template <class A, class B> struct pair;
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public: vector& operator=(const vector& other); };
}
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap { public: CVectorMap& operator=(const CVectorMap& other); unsigned char Bytes[16]; };
typedef CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> > CMap;

static const void* g_to = 0; static const void* g_from = 0; static int g_calls = 0;
namespace std {
template <class T, class A> vector<T, A>& vector<T, A>::operator=(const vector& other) { g_to = this; g_from = &other; ++g_calls; return *this; }
template class vector<pair<unsigned long, CDefClassBase::CSubDefInfo>, allocator<pair<unsigned long, CDefClassBase::CSubDefInfo> > >;
}

int main()
{
    CMap to, from; int bad = 0, i, flag;
    for (flag = 0; flag < 2; ++flag) {
        memset(to.Bytes, 0x11, 16); memset(from.Bytes, 0x22, 16); from.Bytes[13] = (unsigned char)flag; to.Bytes[13] = (unsigned char)!flag;
        g_calls = 0;
        CMap& back = (to = from);
        if (&back != &to) bad |= 1;
        if (g_calls != 1 || g_to != &to || g_from != &from) bad |= 2;
        for (i = 0; i < 16; ++i) if (to.Bytes[i] != (i == 13 ? flag : 0x11)) bad |= 4;
    }
    if (bad) { printf("FAIL_006313a0 %d\n", bad); return 1; }
    printf("PASS_006313a0\n");
    return 0;
}
