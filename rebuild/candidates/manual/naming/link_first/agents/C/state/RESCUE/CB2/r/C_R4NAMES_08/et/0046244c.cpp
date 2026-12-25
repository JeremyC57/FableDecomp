// Behaviour test for 0x0046244C CMeleeCombatAbilityDef::Copy(const CDefClassBase*), linked with the row object: it assigns the other definition to this one. The
// row object brings the implicit operator=; the parts it calls out of line are stubs here that count and copy nothing.
#include <cstdio>
#include <cstring>

class CDefClassBase;
class CParentDefClassBase { public: CParentDefClassBase& operator=(const CParentDefClassBase& other); };
static const void* g_this = 0; static const void* g_other = 0; static int g_called = 0;
CParentDefClassBase& CParentDefClassBase::operator=(const CParentDefClassBase& other)
{
    g_this = this; g_other = &other; ++g_called;
    return *this;
}
enum EHeroTrainableStatType { };
static const void* g_map = 0; static int g_maps = 0;
namespace std {
template <class T> class allocator; template <class T> struct less; template <class T> struct _Select1st;
template <class T1, class T2> struct pair { T1 first; T2 second; };
template <class K, class V, class KoV, class C, class A> class _Rb_tree { public:
    _Rb_tree& operator=(const _Rb_tree&) { g_map = this; ++g_maps; return *this; }
};
typedef pair<const EHeroTrainableStatType, long> TStat;
template class _Rb_tree<EHeroTrainableStatType, TStat, _Select1st<TStat>, less<EHeroTrainableStatType>, allocator<TStat> >;
}
class CMeleeCombatAbilityDef { public: virtual void Copy(const CDefClassBase* other); };   // the row

int main()
{
    static unsigned char a[0x7c], b[0x7c], expected[0x7c];
    memset(a, 0x11, sizeof(a)); memset(b, 0x22, sizeof(b));
    memset(expected, 0x11, sizeof(expected)); memset(expected + 0x3c, 0x22, sizeof(expected) - 0x3c);   // the members after CParentDefClassBase
    memset(expected + 0x68, 0x11, 12);   // the map is assigned by _Rb_tree::operator=
    memset(expected + 0x4a, 0x11, 2); memset(expected + 0x5d, 0x11, 3); memset(expected + 0x66, 0x11, 2);   // padding
    ((CMeleeCombatAbilityDef*)a)->CMeleeCombatAbilityDef::Copy((const CDefClassBase*)b);
    if (g_called == 1 && g_this == a && g_other == b && memcmp(a, expected, sizeof(a)) == 0 && g_maps == 1 && g_map == a + 0x68)
        printf("PASS_0046244c\n");
    else
        printf("FAIL_0046244c\n");
    return 0;
}
