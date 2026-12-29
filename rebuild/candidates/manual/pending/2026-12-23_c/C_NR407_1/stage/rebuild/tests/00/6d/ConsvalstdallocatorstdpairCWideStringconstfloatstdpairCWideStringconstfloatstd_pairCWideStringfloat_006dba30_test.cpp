// Behaviour test for 0x006DBA30 std::_Construct<CAttackHistoryCombo, CAttackHistoryCombo>, linked with the row's object: the combination is copied into the
// storage (its vector through the vector's copy constructor), and a null storage is left alone.
#include <cstdio>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
namespace std {
template <class T> class allocator;
template <class A, class B> struct pair { A first; B second; };
struct __false_type { };
template <class T, class A = allocator<T> > class vector {
public:
    vector() { }
    vector(const vector& other);
    T* _M_start; T* _M_finish; T* _M_end_of_storage;
};
template <class T1, class T2> void __fastcall _Construct(T1* p, const T2& value);
}
enum EAttackHistoryType { ATTACK_TYPE };
enum EDamageAttribute { DAMAGE_ATTRIBUTE };
typedef std::pair<EAttackHistoryType, EDamageAttribute> TAttack;
class CAttackHistoryCombo { public: std::vector<TAttack> AttackCombo; float Multiplier; };
static int g_copies = 0;
namespace std {
template <> vector<TAttack>::vector(const vector<TAttack>& other)              // 0x004F9408; the end one further, to show that it ran
    : _M_start(other._M_start), _M_finish(other._M_finish + 1), _M_end_of_storage(other._M_end_of_storage) { ++g_copies; }
}
static TAttack g_attacks[64];
static void Set(CAttackHistoryCombo& c, int k)
{
    c.AttackCombo._M_start = g_attacks + k; c.AttackCombo._M_finish = g_attacks + k + 2; c.AttackCombo._M_end_of_storage = g_attacks + k + 8; c.Multiplier = 0.5f + k;
}
static bool IsCopy(const CAttackHistoryCombo& c, int k)
{
    return c.AttackCombo._M_start == g_attacks + k && c.AttackCombo._M_finish == g_attacks + k + 3 && c.AttackCombo._M_end_of_storage == g_attacks + k + 8 && c.Multiplier == 0.5f + k;
}
int main()
{
    CAttackHistoryCombo src; Set(src, 4);
    unsigned long storage[6];
    std::memset(storage, 0xAB, sizeof(storage));
    CAttackHistoryCombo* dest = (CAttackHistoryCombo*)(storage + 1);
    std::_Construct(dest, src);
    CHECK(g_copies == 1 && IsCopy(*dest, 4)); CHECK(storage[0] == 0xABABABAB && storage[5] == 0xABABABAB);
    std::_Construct((CAttackHistoryCombo*)0, src);                   // a null destination: nothing happens
    CHECK(g_copies == 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006dba30_TEST PASS\n");
    return 0;
}
