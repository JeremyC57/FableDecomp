// Behaviour test for 0x005E0F40 std::_Construct of std::pair<const CCharString, CIVCountedPointer<CAnimComponentBase> >: links the row object. One element is copied
// (the string through its copy constructor, once), and a null place is left alone.
#include <stdio.h>
#include <string.h>
class CCharString { public: void* P; CCharString() : P(0) { } CCharString(const CCharString& other); ~CCharString() { } };
class CAnimComponentBase;
struct CPointee { void* Table; long IVRefCount; };                      // CIVCountedPointeeBase: the count at +4
template <class T> class CIVCountedPointer { public: CPointee* Object; };
static CPointee g_pointee = { 0, 3 };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class T, class U> void __fastcall _Construct(T* p, const U& value);   // defined by the row
}

static int g_copies = 0;
static const void* g_place = 0;
CCharString::CCharString(const CCharString& other) : P(other.P) { ++g_copies; g_place = this; }

typedef std::pair<const CCharString, CIVCountedPointer<CAnimComponentBase> > TElement;
static long g_from[32], g_to[32];
int main()
{
    TElement* e = reinterpret_cast<TElement*>(g_from);
    TElement* d = reinterpret_cast<TElement*>(g_to);
    g_from[0] = 0x1234;                                    // the string's one pointer
    e->second.Object = &g_pointee;
    std::_Construct(d, *e);
    bool ok = g_copies == 1 && g_place == d && g_to[0] == 0x1234 && d->second.Object == &g_pointee && g_pointee.IVRefCount == 4;
    std::_Construct((TElement*)0, *e);
    ok = ok && g_copies == 1 && g_pointee.IVRefCount == 4;
    printf(ok ? "CONS_VAL_OK\n" : "FAIL_005e0f40\n");
    return ok ? 0 : 1;
}
