// Behaviour test for CCountedPointer<T>::DeleteData (0x0042F887): `delete (T*)data`, null-guarded, through T's destructor.
#include <cstdio>
static int g_dtor = 0;
struct T { virtual ~T() { ++g_dtor; } };
static void __fastcall DeleteData(void* data) { delete static_cast<T*>(data); }
int main()
{
    DeleteData(0);
    DeleteData(new T);
    bool ok = g_dtor == 1;
    std::printf(ok ? "0042f887_TEST PASS\n" : "0042f887_TEST FAIL\n");
    return ok ? 0 : 1;
}