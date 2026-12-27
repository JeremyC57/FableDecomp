// Behaviour test for 0x006DBA30 std::_Construct on pair<vector<pair<EAttackHistoryType, EDamageAttribute> >, float>, linked with the row
// object: it copies the pair into the storage (the vector through its copy constructor), and a null storage is left alone.
#include <cstdio>

enum EAttackHistoryType { };
enum EDamageAttribute { };
namespace std {
template <class T> class allocator;
template <class T1, class T2> struct pair { T1 first; T2 second; };
template <class T, class A = allocator<T> > class vector { public:
    vector() { }
    vector(const vector& other);                            // 0x004F9408
    T* _M_start; T* _M_finish; T* _M_end_of_storage;
};
template <class T1, class T2> void __fastcall _Construct(T1* p, const T2& value);   // the row
}
typedef std::pair<EAttackHistoryType, EDamageAttribute> TAttack;
typedef std::pair<std::vector<TAttack>, float> TElement;

static int g_copies = 0;
namespace std {
template <> vector<TAttack>::vector(const vector<TAttack>& other)
    : _M_start(other._M_start), _M_finish(other._M_finish + 1), _M_end_of_storage(other._M_end_of_storage)   // one more: shows that the constructor ran
{
    ++g_copies;
}
}

int main()
{
    TAttack attacks[8];
    TElement src;
    src.first._M_start = attacks; src.first._M_finish = attacks + 2; src.first._M_end_of_storage = attacks + 8;
    src.second = 3.5f;

    char storage[64];
    TElement* dest = (TElement*)storage;
    std::_Construct(dest, src);
    bool ok = g_copies == 1 && dest->first._M_start == attacks && dest->first._M_finish == attacks + 3
              && dest->first._M_end_of_storage == attacks + 8 && dest->second == 3.5f;

    std::_Construct((TElement*)0, src);                     // a null destination: nothing happens
    ok = ok && g_copies == 1;

    if (ok) printf("CONSVAL_OK a=%d b=%d f=%.1f\n", (int)(dest->first._M_finish - dest->first._M_start), g_copies, dest->second);
    else    printf("CONSVAL_FAIL\n");
    return ok ? 0 : 1;
}
