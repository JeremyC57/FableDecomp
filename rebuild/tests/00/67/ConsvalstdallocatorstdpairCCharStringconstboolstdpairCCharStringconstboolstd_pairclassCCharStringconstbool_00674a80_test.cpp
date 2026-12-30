// Test for 0x00674A80 std::_Construct over the texture morph map: the copy is built in place (its vector through the vector's copy
// constructor, defined here; the comparator is empty, the Dirty byte is copied) and a null place is skipped. The row's object is linked.
#include <stdio.h>
#include <string.h>
class CRandomAppearanceMorph { public: class CTextureMorph { public: unsigned long NewTexture, GroupID; }; };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public: T* Start; T* Finish; T* End; vector() : Start(0), Finish(0), End(0) { } vector(const vector& other); };
template <class A, class B> void __fastcall _Construct(A* p, const B& value);                       // the row (linked)
}
template <class K, class V> class CKeyPairCompareLess { };
template <class T> class CArray;                                                                    // a base of the map: the test reads the words only
template <class K, class V, class C = CKeyPairCompareLess<K, V> > class CVectorMap { public: void* Words[3]; C Compare; bool Dirty; };
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> CEntry;
typedef CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> CMap;
static int g_copies; static const void* g_from;
template <> std::vector<CEntry>::vector(const std::vector<CEntry>& other)
{ ++g_copies; g_from = &other; Start = other.Start; Finish = other.Finish; End = other.End; }
int main()
{
    int a, b, c;
    CMap src; src.Words[0] = &a; src.Words[1] = &b; src.Words[2] = &c; src.Dirty = true;
    CMap dst; memset(&dst, 0, sizeof(dst));
    std::_Construct(&dst, src);
    bool ok = g_copies == 1 && g_from == &src && dst.Words[0] == &a && dst.Words[1] == &b && dst.Words[2] == &c && dst.Dirty;
    std::_Construct((CMap*)0, src);
    ok = ok && g_copies == 1;
    printf("CONSVAL_%s\n", ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}
