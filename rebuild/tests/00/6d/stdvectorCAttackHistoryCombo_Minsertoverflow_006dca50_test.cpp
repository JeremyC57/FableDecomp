// Behaviour test for 0x006DCA50 std::vector<CAttackHistoryCombo>::_M_insert_overflow, linked with the row's object: a new block for size + max(size, n)
// elements with the part before the position, n copies of the value and, unless atEnd, the part behind it; then _M_clear and the three new pointers.
#include <cstdio>
#include <cstdlib>
#include <malloc.h>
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
protected:
    void _M_insert_overflow(T* position, const T& value, const __false_type& tag, unsigned int n, bool atEnd);
    void _M_clear();
};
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
typedef std::vector<CAttackHistoryCombo> TVector;
static int g_clears = 0, g_copiesAtClear = 0; static const void *g_cleared = 0, *g_clearedEnd = 0;
namespace std { template <> void TVector::_M_clear() { ++g_clears; g_cleared = _M_start; g_clearedEnd = _M_finish; g_copiesAtClear = g_copies; } }   // 0x004F963D
class CTest : public TVector {
public:
    void Run(CAttackHistoryCombo* position, const CAttackHistoryCombo& value, unsigned int n, bool atEnd) { std::__false_type tag; _M_insert_overflow(position, value, tag, n, atEnd); }
};
static bool Shape(const TVector& v, unsigned int size, unsigned int capacity)
{
    return v._M_finish == v._M_start + size && v._M_end_of_storage == v._M_start + capacity && (capacity == 0 || _msize(v._M_start) == capacity * sizeof(CAttackHistoryCombo));
}
int main()
{
    CAttackHistoryCombo old[4], value;
    int i;
    for (i = 0; i < 4; ++i) Set(old[i], i);
    Set(value, 20);
    CHECK(sizeof(value) == 16);
    CTest v;
    v._M_start = old; v._M_finish = v._M_end_of_storage = old + 3;
    v.Run(old + 1, value, 1, false);                                 // one element inside: 3 + 3
    CHECK(Shape(v, 4, 6)); CHECK(IsCopy(v._M_start[0], 0) && IsCopy(v._M_start[1], 20) && IsCopy(v._M_start[2], 1) && IsCopy(v._M_start[3], 2));
    CHECK(g_clears == 1 && g_cleared == old && g_clearedEnd == old + 3 && g_copiesAtClear == 4 && g_copies == 4);
    std::free(v._M_start);
    v._M_start = old; v._M_finish = old + 3; v._M_end_of_storage = old + 4; g_copies = 0;
    v.Run(old + 2, value, 5, false);                                 // five elements: 3 + 5, the free place does not count
    CHECK(Shape(v, 8, 8)); CHECK(IsCopy(v._M_start[0], 0) && IsCopy(v._M_start[1], 1) && IsCopy(v._M_start[7], 2));
    for (i = 2; i < 7; ++i) CHECK(IsCopy(v._M_start[i], 20));
    CHECK(g_clears == 2 && g_copies == 8);
    std::free(v._M_start);
    v._M_start = old; v._M_finish = v._M_end_of_storage = old + 3; g_copies = 0;
    v.Run(old + 3, value, 1, true);                                  // at the end
    CHECK(Shape(v, 4, 6)); CHECK(IsCopy(v._M_start[2], 2) && IsCopy(v._M_start[3], 20) && g_copies == 4);
    std::free(v._M_start);
    v._M_start = old; v._M_finish = old + 3; v._M_end_of_storage = old + 9; g_copies = 0;       // the capacity does not count, only the size
    v.Run(old + 1, value, 2, true);                                  // atEnd: the part behind the position is not copied
    CHECK(Shape(v, 3, 6)); CHECK(IsCopy(v._M_start[0], 0) && IsCopy(v._M_start[1], 20) && IsCopy(v._M_start[2], 20) && g_copies == 3);
    std::free(v._M_start);
    v._M_start = v._M_finish = v._M_end_of_storage = 0; g_copies = 0; g_clears = 0;
    v.Run(0, value, 0, true);                                        // nothing at all: no block
    CHECK(v._M_start == 0 && v._M_finish == 0 && v._M_end_of_storage == 0 && g_clears == 1 && g_copies == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006dca50_TEST PASS\n");
    return 0;
}
