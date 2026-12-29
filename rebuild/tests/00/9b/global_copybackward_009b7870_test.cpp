// Behaviour test for 0x009B7870 std::__copy_backward over pair<unsigned long, CDefinitionManager::CDefClassInfo> (24 bytes), linked with the row object.
#include <cstdio>
#include <cstring>
// The two assignments that the row calls are stubs: they copy the words of their member and count.
class CCharString { public: void* P; const CCharString& operator=(const CCharString& other); };
static int g_names = 0, g_arrays = 0;
const CCharString& CCharString::operator=(const CCharString& other) { ++g_names; P = other.P; return *this; }
class CDefinitionManager { public: class CDefClassInfo; };
namespace std {
struct random_access_iterator_tag { };
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public: T* Start; T* Finish; T* EndOfStorage; vector& operator=(const vector& other); };
template <class T, class A> vector<T, A>& vector<T, A>::operator=(const vector& other) { ++g_arrays; Start = other.Start; Finish = other.Finish; EndOfStorage = other.EndOfStorage; return *this; }
template class vector<unsigned long>;
template <class A, class B> struct pair;
template <class I, class O, class D> O __fastcall __copy_backward(I first, I last, O result, const random_access_iterator_tag&, D*);   // the row
}
typedef std::pair<unsigned long, CDefinitionManager::CDefClassInfo> TPair;

int main()
{
    unsigned long e[7][6]; int i, k; bool ok = true;
    for (i = 0; i < 7; ++i) for (k = 0; k < 6; ++k) e[i][k] = 100 * i + k;
    TPair* end = std::__copy_backward((TPair*)e[1], (TPair*)e[5], (TPair*)e[7], std::random_access_iterator_tag(), (int*)0);   // overlaps, moves up by two
    ok &= (void*)end == e[3] && g_names == 4 && g_arrays == 4;
    for (i = 3; i < 7; ++i) for (k = 0; k < 6; ++k) ok &= e[i][k] == (unsigned long)(100 * (i - 2) + k);
    for (i = 0; i < 3; ++i) for (k = 0; k < 6; ++k) ok &= e[i][k] == (unsigned long)(100 * i + k);
    end = std::__copy_backward((TPair*)e[1], (TPair*)e[1], (TPair*)e[2], std::random_access_iterator_tag(), (int*)0);
    ok &= (void*)end == e[2] && g_names == 4;
    std::printf(ok ? "009b7870_TEST PASS\n" : "009b7870_TEST FAIL\n");
    return ok ? 0 : 1;
}
