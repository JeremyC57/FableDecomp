// behaviour test for 0x00462E28: CPlayerInventoryDef::Copy assigns the other definition to this one
// The row's object holds the assignment of the class too (the compiler writes it, home 0x00462E2D). The test supplies the assignments of the base class and of the two
// vector types and checks their order and their objects, and that the last member (+0x6C) is copied. No object of the class is made.
#include <stdio.h>

class CDefClassBase;
class CParentDefClassBase { public:
    CParentDefClassBase& operator=(const CParentDefClassBase& other);
};
namespace std {
template <class T> class allocator { };
template <class T, class A = allocator<T> > class vector { public:
    vector& operator=(const vector& other);
};
}
class CPlayerInventoryDef { public:
    virtual void Copy(const CDefClassBase* other);
};

static unsigned long g_dst[32];
static unsigned long g_src[32];
static int g_calls = 0;
static bool g_ok = true;
static void step(int number, int offset, const void* to, const void* from)
{
    g_ok = g_ok && g_calls == number && to == (const char*)g_dst + offset && from == (const char*)g_src + offset;
    ++g_calls;
}
CParentDefClassBase& CParentDefClassBase::operator=(const CParentDefClassBase& other) { step(0, 0, this, &other); return *this; }
template <> std::vector<long>& std::vector<long>::operator=(const std::vector<long>& other) { step(g_calls, 0x3c + 12 * (g_calls - 1), this, &other); return *this; }
template <> std::vector<bool>& std::vector<bool>::operator=(const std::vector<bool>& other) { step(4, 0x60, this, &other); return *this; }

int main()
{
    g_src[0x6c / 4] = 0x1234; g_dst[0x70 / 4] = 0x55;
    ((CPlayerInventoryDef*)(g_dst))->CPlayerInventoryDef::Copy((const CDefClassBase*)(g_src));
    if (g_ok && g_calls == 5 && g_dst[0x6c / 4] == 0x1234 && g_dst[0x70 / 4] == 0x55) {
        printf("OK_462e28\n");
        return 0;
    }
    printf("FAIL_00462e28 calls=%d\n", g_calls);
    return 1;
}
