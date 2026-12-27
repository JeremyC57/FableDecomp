// behaviour test for 0x004625F8: CMeleeCombatKnockdownEffects::Copy assigns the other definition to this one
// The row's object holds the assignment of the class too (the compiler writes it, home 0x004625FD). The test supplies the assignment of the base class and checks
// that it is called once with both objects and that every member behind it, +0x3C to +0x5A, is copied. No object of the class is made.
#include <cstdio>
#include <cstring>

class CDefClassBase;
class CParentDefClassBase { public:
    CParentDefClassBase& operator=(const CParentDefClassBase& other);
};
class CMeleeCombatKnockdownEffects { public:
    virtual void Copy(const CDefClassBase* other);
};

static int g_calls = 0;
static const void* g_this = 0;
static const void* g_other = 0;
CParentDefClassBase& CParentDefClassBase::operator=(const CParentDefClassBase& other)
{
    ++g_calls; g_this = this; g_other = &other;
    return *this;
}

static unsigned long g_dst[24];
static unsigned long g_src[24];

int main()
{
    unsigned char* d = (unsigned char*)g_dst; unsigned char* s = (unsigned char*)g_src;
    for (int i = 0; i < 0x60; ++i) { d[i] = 0xee; s[i] = (unsigned char)(i + 1); }
    s[0x50] = s[0x51] = s[0x58] = s[0x59] = s[0x5a] = 1;                              // the bool members
    ((CMeleeCombatKnockdownEffects*)(g_dst))->CMeleeCombatKnockdownEffects::Copy((const CDefClassBase*)(g_src));
    bool ok = g_calls == 1 && g_this == (const void*)g_dst && g_other == (const void*)g_src;
    ok = ok && std::memcmp(d + 0x3c, s + 0x3c, 0x52 - 0x3c) == 0 && std::memcmp(d + 0x54, s + 0x54, 0x5b - 0x54) == 0;
    ok = ok && d[0x3b] == 0xee && d[0x5c] == 0xee && s[0x3c] == 0x3d;                 // the base part is left to the base class, nothing behind the object is written
    std::printf(ok ? "PASS_004625f8\n" : "FAIL_004625f8 calls=%d\n", g_calls);
    return ok ? 0 : 1;
}
