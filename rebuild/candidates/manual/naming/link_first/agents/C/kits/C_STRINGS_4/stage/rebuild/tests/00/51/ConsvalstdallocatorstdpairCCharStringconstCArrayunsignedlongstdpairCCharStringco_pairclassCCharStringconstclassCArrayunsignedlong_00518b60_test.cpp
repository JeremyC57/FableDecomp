// Behaviour test for 0x00518B60 std::_Construct of CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc: links the row object. One element is copied
// (the string through its copy constructor, once), and a null place is left alone.
#include <stdio.h>
#include <string.h>
class CCharString { public: void* P; CCharString() : P(0) { } CCharString(const CCharString& other); ~CCharString() { } };
class CStaticMapGenerationVisibiilityInfo { public:
    struct CSeaBodyDesc { CCharString first; long* Start; long* Finish; long* End; };   // the identifier, then the CArray<long>
};
namespace std {
template <class T, class U> void __fastcall _Construct(T* p, const U& value);   // defined by the row
}

static int g_copies = 0;
static const void* g_place = 0;
CCharString::CCharString(const CCharString& other) : P(other.P) { ++g_copies; g_place = this; }

typedef CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc TElement;
static long g_from[32], g_to[32];
int main()
{
    TElement* e = reinterpret_cast<TElement*>(g_from);
    TElement* d = reinterpret_cast<TElement*>(g_to);
    g_from[0] = 0x1234;                                    // the string's one pointer
    static long maps[3] = { 4, 5, 6 }; e->Start = maps; e->Finish = maps + 3; e->End = maps + 3;
    std::_Construct(d, *e);
    bool ok = g_copies == 1 && g_place == d && g_to[0] == 0x1234 && d->Finish - d->Start == 3 && d->Start != maps && d->Start[0] == 4 && d->Start[1] == 5 && d->Start[2] == 6;
    std::_Construct((TElement*)0, *e);
    ok = ok && g_copies == 1;
    printf(ok ? "CONSVAL_PAIR_OK\n" : "FAIL_00518b60\n");
    return ok ? 0 : 1;
}
