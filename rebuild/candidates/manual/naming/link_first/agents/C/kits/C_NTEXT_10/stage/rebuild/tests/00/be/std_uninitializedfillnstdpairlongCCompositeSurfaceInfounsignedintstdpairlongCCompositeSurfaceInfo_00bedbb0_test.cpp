// Behaviour test for 0x00BEDBB0 std::__uninitialized_fill_n over pair<long, CCompositeSurfaceInfo>, linked with the row object.
#include <cstdio>
#include <cstring>
class CBaseClass { public: virtual ~CBaseClass(); };
CBaseClass::~CBaseClass() { }                                                 // stub
class CCPPointerInfo { public: unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
class CCompositeSurfaceInfo;
namespace std {
struct __false_type { };
template <class A, class B> struct pair;
template <class I, class N, class T> I __fastcall __uninitialized_fill_n(I first, N n, const T& value, const __false_type&);   // the row
}
typedef std::pair<long, CCompositeSurfaceInfo> TPair;
struct SPair { long Key; void* Table; void* Data; CCPPointerInfo* Info; };    // its four words

int main()
{
    CCPPointerInfo info = { 1, 0, 0 }; int payload; SPair value = { 5, 0, &payload, &info }, to[6]; int i;
    memset(to, 0x55, sizeof(to));
    SPair* end = (SPair*)std::__uninitialized_fill_n((TPair*)to, 3u, *(const TPair*)&value, std::__false_type());
    bool ok = end == to + 3 && info.RefCount == 4 && to[0].Table != 0 && to[0].Table != to[3].Table;
    for (i = 0; i < 3; ++i) ok &= to[i].Key == 5 && to[i].Table == to[0].Table && to[i].Data == &payload && to[i].Info == &info;
    ok &= to[3].Key == 0x55555555 && value.Key == 5 && value.Table == 0;
    ok &= (SPair*)std::__uninitialized_fill_n((TPair*)(to + 3), 0u, *(const TPair*)&value, std::__false_type()) == to + 3 && info.RefCount == 4 && to[3].Key == 0x55555555;
    value.Info = 0; value.Key = 6;
    ok &= (SPair*)std::__uninitialized_fill_n((TPair*)(to + 3), 2u, *(const TPair*)&value, std::__false_type()) == to + 5 && info.RefCount == 4;
    ok &= to[4].Key == 6 && to[4].Data == &payload && to[4].Info == 0 && to[5].Key == 0x55555555;
    std::printf(ok ? "00bedbb0_TEST PASS\n" : "00bedbb0_TEST FAIL\n");
    return ok ? 0 : 1;
}
