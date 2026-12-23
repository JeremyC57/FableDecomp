// Link test for 0x00A84FF0: the source object's CVectorMap_T_00a84ff0::Sort hands [First, Last) and the map's comparator
// to the sort (0x00A84CF0, supplied here) and clears Dirty.
#include <cstdio>
template <class> class CCountedPointer;
class CNavConnectorNode;
namespace std {
template <class, class> struct pair;
template <> struct pair<long, class CCountedPointer<class CNavConnectorNode> > { unsigned char _body[12]; };
}
typedef std::pair<long, class CCountedPointer<class CNavConnectorNode> > SElement12_00a84cf0;
template <class, class> class CKeyPairCompareLess;
template <> class CKeyPairCompareLess<long, class CCountedPointer<class CNavConnectorNode> > { public: };
typedef CKeyPairCompareLess<long, class CCountedPointer<class CNavConnectorNode> > CCompare_00a84ff0;
static int g_sorts = 0;
static const void* g_first = 0;
static const void* g_last = 0;
namespace std {
template <class _A0, class _A1> void __fastcall sort(_A0, _A0, _A1);
}
template <> void __fastcall std::sort<struct std::pair<long, class CCountedPointer<class CNavConnectorNode> > *, class CKeyPairCompareLess<long, class CCountedPointer<class CNavConnectorNode> > >(struct std::pair<long, class CCountedPointer<class CNavConnectorNode> > * first, struct std::pair<long, class CCountedPointer<class CNavConnectorNode> > * last, class CKeyPairCompareLess<long, class CCountedPointer<class CNavConnectorNode> > ) { ++g_sorts; g_first = first; g_last = last; }
struct CVectorMap_T_00a84ff0 {
    SElement12_00a84cf0* First;
    SElement12_00a84cf0* Last;
    SElement12_00a84cf0* EndOfStorage;
    CCompare_00a84ff0    Compare;
    bool                 Dirty;
    void Sort();                                   // from the source object
};
int main()
{
    SElement12_00a84cf0 e[3];
    CVectorMap_T_00a84ff0 m;
    m.First = e; m.Last = e + 3; m.EndOfStorage = e + 3; m.Dirty = true;
    m.Sort();
    int ok = sizeof(SElement12_00a84cf0) == 12 && g_sorts == 1 && g_first == e && g_last == e + 3 && !m.Dirty;
    if (!ok) { std::printf("00a84ff0_TEST FAIL\n"); return 1; }
    std::printf("00a84ff0_TEST PASS\n");
    return 0;
}
