// Behaviour test for 0x0047B630 (__uninitialized_fill_n of CHeroLogBook::CQuestObjectiveDesc); links the row object.
#include <stdio.h>

class CCharString { public:
    void* _p;
    CCharString() : _p(0) { }
    CCharString(const CCharString& _rhs);
};
class CHeroLogBook { public:
    class CQuestObjectiveDesc { public:
        unsigned long _a;
        CCharString   _b;
        bool          _c;
    };
};
typedef CHeroLogBook::CQuestObjectiveDesc Elem;
namespace std {
struct __false_type { __false_type() { } };
template <class I, class N, class T> I __fastcall __uninitialized_fill_n(I first, N n, const T& x, const __false_type& tag);   // defined by the row
}

// Stub definition of the string's copy constructor so the link resolves and the row's behaviour is exercised.
CCharString::CCharString(const CCharString& _rhs) : _p(_rhs._p) { }

int main()
{
    int mk = 0;
    void* mkp = &mk;

    Elem val;
    val._a = 0x11223344ul;
    val._b._p = mkp;
    val._c = true;

    Elem buf[5];
    int i;
    for (i = 0; i < 5; ++i) { buf[i]._a = 0; buf[i]._b._p = 0; buf[i]._c = false; }

    Elem* end = std::__uninitialized_fill_n(buf, 5u, val, std::__false_type());

    int ok = 1;
    if (end != buf + 5) ok = 0;
    for (i = 0; i < 5; ++i)
    {
        if (buf[i]._a != 0x11223344ul) ok = 0;
        if (buf[i]._b._p != mkp) ok = 0;
        if (buf[i]._c != true) ok = 0;
    }

    // count == 0 must be a no-op returning dest unchanged.
    Elem one; one._a = 7; one._b._p = 0; one._c = true;
    Elem* end0 = std::__uninitialized_fill_n(&one, 0u, val, std::__false_type());
    if (end0 != &one) ok = 0;
    if (one._a != 7ul) ok = 0;

    if (ok) printf("FILL_N_ELEM12_0047B630_TEST PASS\n");
    else    printf("FILL_N_ELEM12_0047B630_TEST FAIL\n");
    return ok ? 0 : 1;
}