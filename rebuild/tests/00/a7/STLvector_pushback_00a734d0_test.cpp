// Behaviour test for 0x00A734D0 std::vector<std::pair<long, C3DMeshVolume> >::push_back(x): a copy at the end, inside the spare room and through growth; the string and
// the counted pointer are copied, and growth releases the old ones.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The string of the element: declared as retail has it, defined here with a count of the live ones.
static int g_live = 0;
class CCharString { public: void* PStringData; CCharString() : PStringData(0) { ++g_live; } CCharString(const CCharString& other); ~CCharString(); };
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) { ++g_live; }
CCharString::~CCharString() { --g_live; }
struct CCPPointerInfo { long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; };
class CContainmentVolume;
class C3DMeshVolume { public: CCharString Name; CCountedPointer<CContainmentVolume> ConvexVolume; };
namespace std {
struct __false_type { };
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    void push_back(const _Tp& x);
};
}
typedef std::pair<long, C3DMeshVolume> Element;
static CCPPointerInfo g_info = { 1, 0, 0 };
static void Fill(Element* p, unsigned int v) { p->first = v; p->second.Name.PStringData = (void*)(v * 8); p->second.ConvexVolume.Data = (CContainmentVolume*)(v * 16); p->second.ConvexVolume.Info = &g_info; }
static bool Is(const Element* p, unsigned int v) { return p->first == (long)v && p->second.Name.PStringData == (void*)(v * 8) && p->second.ConvexVolume.Data == (CContainmentVolume*)(v * 16) && p->second.ConvexVolume.Info == &g_info; }

int main()
{
    Element* block = (Element*)calloc(2, sizeof(Element));
    std::vector<Element> v;
    Element* one = (Element*)calloc(1, sizeof(Element));
    v._M_start = v._M_finish = block;
    v._M_end_of_storage = block + 2;
    Fill(one, 5);
    v.push_back(*one);
    Fill(one, 6);
    v.push_back(*one);
    if (v._M_start != block || v._M_finish != block + 2 || !Is(block, 5) || !Is(block + 1, 6) || g_live != 2 || g_info.RefCount != 3) { printf("FAIL spare room\n"); return 1; }
    Fill(one, 7);
    v.push_back(*one);
    if (v._M_finish - v._M_start != 3 || v._M_end_of_storage - v._M_start != 4 || g_live != 3 || g_info.RefCount != 4) { printf("FAIL growth\n"); return 1; }
    for (int i = 0; i < 3; ++i) if (!Is(v._M_start + i, i + 5)) { printf("FAIL element %d\n", i); return 1; }
    printf("00a734d0_TEST PASS\n");
    return 0;
}
