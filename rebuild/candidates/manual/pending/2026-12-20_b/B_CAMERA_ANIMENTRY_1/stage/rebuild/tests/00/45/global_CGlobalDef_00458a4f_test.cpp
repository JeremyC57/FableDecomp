// Behaviour test of ~CGlobalDef (0x00458A4F): seven member destructors in the retail order and at the retail offsets, then the base destructor.
// Each callee is a recording stand-in under its retail name.
#include "rebuild_abi.h"
#include <cstdio>

static int g_calls = 0;
static int g_kind[16];
static void* g_at[16];
static void Record(int kind, void* at) { if (g_calls < 16) { g_kind[g_calls] = kind; g_at[g_calls] = at; } ++g_calls; }

class CGlobalDef;
class CCharString { public: ~CCharString(); void* PStringData; };
CCharString::~CCharString() { Record(4, this); }                                          // 0x0099EAE0
class CParentDefClassBase { public: virtual ~CParentDefClassBase(); };
CParentDefClassBase::~CParentDefClassBase() { Record(5, this); }                          // 0x00430300
namespace NSpeechGainManager { class CDialogueLayerDef; }
namespace std
{
    template <class T> class allocator;
    template <class T> struct less;
    template <class P> struct _Select1st;
    template <class A, class B> struct pair;
    template <class T, class A> class vector { public: ~vector(); };
    template <class K, class V, class S, class C, class A> class _Rb_tree { public: ~_Rb_tree(); };
}
typedef std::pair<const long, CCharString> CLongStringPair;
typedef std::vector<NSpeechGainManager::CDialogueLayerDef, std::allocator<NSpeechGainManager::CDialogueLayerDef> > CDialogueLayerVector;
typedef std::vector<CCharString, std::allocator<CCharString> > CStringVector;
typedef std::_Rb_tree<long, CLongStringPair, std::_Select1st<CLongStringPair>, std::less<long>, std::allocator<CLongStringPair> > CLongStringTree;
template <> CDialogueLayerVector::~vector() { Record(1, this); }                          // 0x0045322C
template <> CStringVector::~vector() { Record(2, this); }                                 // 0x00414EA0
template <> CLongStringTree::~_Rb_tree() { Record(3, this); }                             // 0x004543AF

extern "C" void __fastcall CGlobalDef_dtor(CGlobalDef* thisptr);

int main()
{
    static unsigned char blob[0x200];
    static const int kind[8] = { 1, 2, 3, 4, 4, 4, 4, 5 };
    static const unsigned long offset[8] = { 0x10c, 0x100, 0xf4, 0xac, 0x98, 0x94, 0x90, 0 };
    CGlobalDef_dtor(reinterpret_cast<CGlobalDef*>(blob));
    int bad = g_calls == 8 ? 0 : 1;
    for (int i = 0; i < 8 && !bad; ++i)
        if (g_kind[i] != kind[i] || g_at[i] != blob + offset[i]) bad = 2 + i;
    if (!bad) printf("OK_00458a4f\n");
    else printf("FAIL %d (%d calls)\n", bad, g_calls);
    return bad;
}
