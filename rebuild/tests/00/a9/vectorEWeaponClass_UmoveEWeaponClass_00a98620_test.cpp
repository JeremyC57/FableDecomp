// Behaviour test for 0x00A98620 std::vector<CCountedPointer<C3DGroup2> >::resize(unsigned int), linked with the row object.
#include <cstdio>
class C3DGroup2 { public: int Value; };
class CCPPointerInfo { public: unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; };
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public:
    T* Start; T* Finish; T* EndOfStorage;
    void resize(unsigned int n);                                              // the row
};
}
typedef CCountedPointer<C3DGroup2> TPointer;

int main()
{
    std::vector<TPointer> v = { 0, 0, 0 }; C3DGroup2 g[2]; CCPPointerInfo info[2] = { { 2, 0, &g[0] }, { 2, 0, &g[1] } };
    v.resize(2);
    bool ok = v.Finish - v.Start == 2 && v.EndOfStorage - v.Start >= 2 && v.Start[0].Data == 0 && v.Start[0].Info == 0 && v.Start[1].Data == 0 && v.Start[1].Info == 0;
    v.Start[0].Data = &g[0]; v.Start[0].Info = &info[0]; v.Start[1].Data = &g[1]; v.Start[1].Info = &info[1];
    v.resize(40);                                                             // grows: the two are moved, their counts stay
    ok &= v.Finish - v.Start == 40 && v.Start[0].Data == &g[0] && v.Start[1].Info == &info[1] && info[0].RefCount == 2 && info[1].RefCount == 2;
    for (int i = 2; i < 40; ++i) ok &= v.Start[i].Data == 0 && v.Start[i].Info == 0;
    TPointer* start = v.Start;
    v.resize(1);                                                              // shrinks in place: the second is let go
    ok &= v.Start == start && v.Finish - v.Start == 1 && info[0].RefCount == 2 && info[1].RefCount == 1 && v.Start[0].Data == &g[0];
    std::printf(ok ? "UMOVE_OK\n" : "00a98620_TEST FAIL\n");
    return ok ? 0 : 1;
}
