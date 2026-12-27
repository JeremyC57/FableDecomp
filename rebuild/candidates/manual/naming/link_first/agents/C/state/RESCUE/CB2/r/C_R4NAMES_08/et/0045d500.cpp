// Behaviour test for 0x0045D500 CCameraManagerDef::Copy(const CDefClassBase*), linked with the row object: it assigns the other definition to this one. The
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
class CCameraManagerDef { public: virtual void Copy(const CDefClassBase* other); };   // the row

int main()
{
    static unsigned char a[0x74], b[0x74], expected[0x74];
    memset(a, 0x11, sizeof(a)); memset(b, 0x22, sizeof(b));
    memset(expected, 0x11, sizeof(expected)); memset(expected + 0x3c, 0x22, sizeof(expected) - 0x3c);   // the members after CParentDefClassBase
    ((CCameraManagerDef*)a)->CCameraManagerDef::Copy((const CDefClassBase*)b);
    if (g_called == 1 && g_this == a && g_other == b && memcmp(a, expected, sizeof(a)) == 0)
        printf("OK_0045d500\n");
    else
        printf("FAIL_0045d500\n");
    return 0;
}
