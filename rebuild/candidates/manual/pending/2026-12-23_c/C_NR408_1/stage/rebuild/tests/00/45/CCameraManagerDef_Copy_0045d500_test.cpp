// Behaviour test for 0x0045D500 CCameraManagerDef::Copy(const CDefClassBase*), linked with the row object: it assigns the other definition to this one,
// once, through CCameraManagerDef::operator= 0x0045D505 (a stub here that records both sides).
#include <cstdio>

class CDefClassBase;
class CCameraManagerDef {
public:
    virtual void Copy(const CDefClassBase* other);                  // the row
    CCameraManagerDef& operator=(const CCameraManagerDef& other);
};
static const void* g_this = 0; static const void* g_other = 0; static int g_called = 0;
CCameraManagerDef& CCameraManagerDef::operator=(const CCameraManagerDef& other)
{
    g_this = this; g_other = &other; ++g_called;
    return *this;
}

int main()
{
    static unsigned char a[0x74], b[0x74];
    ((CCameraManagerDef*)a)->CCameraManagerDef::Copy((const CDefClassBase*)b);
    if (g_called == 1 && g_this == a && g_other == b)
        printf("OK_0045d500\n");
    else
        printf("FAIL_0045d500\n");
    return g_called == 1 && g_this == a && g_other == b ? 0 : 1;
}
