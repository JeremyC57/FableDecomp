// Behaviour test for 0x00BED690 std::swap over pair<long, CCompositeSurfaceInfo>, linked with the row object.
#include <cstdio>
class CBaseClass { public: virtual ~CBaseClass(); };
static int g_base = 0; CBaseClass::~CBaseClass() { ++g_base; }                // stub: 0x0099A2E0
class CCPPointerInfo { public: unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
class CCompositeSurfaceInfo;
namespace std { template <class A, class B> struct pair; template <class T> void __fastcall swap(T& a, T& b); }   // the row
typedef std::pair<long, CCompositeSurfaceInfo> TPair;
struct SPair { long Key; void* Table; void* Data; CCPPointerInfo* Info; };    // its four words

int main()
{
    CCPPointerInfo info[2] = { { 3, 0, 0 }, { 5, 0, 0 } }; int x, y, table; SPair a = { 1, &table, &x, &info[0] }, b = { 2, &table, &y, &info[1] };
    std::swap((TPair&)a, (TPair&)b);
    bool ok = a.Key == 2 && a.Data == &y && a.Info == &info[1] && b.Key == 1 && b.Data == &x && b.Info == &info[0] && info[0].RefCount == 3 && info[1].RefCount == 5;
    ok &= a.Table == &table && b.Table == &table;                             // an assignment leaves the table alone
    std::printf(ok ? "00bed690_TEST PASS\n" : "00bed690_TEST FAIL\n");
    return ok ? 0 : 1;
}
