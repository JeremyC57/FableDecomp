// Behaviour test for 0x004345A0 CConfigOptionsDefaultsDef::operator=(const CConfigOptionsDefaultsDef&), linked with the row object. Two images of the object are filled with different bytes and
// assigned: every byte of the target is compared, so a member that is left out, crossed or written too wide shows. The operator= of CResource 0x00431F60 and of
// the vector of SubDefInfoMap 0x00431F90 are stubs that record their two sides and copy nothing.
#include <stdio.h>
#include <string.h>

class CDefClassBase { public: class CSubDefInfo; };
class CCharString;
namespace std {
template <class A, class B> struct pair;
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public: vector& operator=(const vector& other); };
}
class CResource { public: CResource& operator=(const CResource& other); };
class CConfigOptionsDefaultsDef { public: CConfigOptionsDefaultsDef& operator=(const CConfigOptionsDefaultsDef& other); unsigned char Bytes[0x74]; };

enum { SIZE = 0x74 };
static unsigned char g_to[SIZE + 8], g_from[SIZE + 8], g_was[SIZE + 8];
static int g_order = 0, g_base = 0, g_map = 0, g_words = 0, g_wrong = 0;
CResource& CResource::operator=(const CResource& other)
{
    g_base = ++g_order; if ((void*)this != g_to || (const void*)&other != g_from) ++g_wrong;
    return *this;
}
namespace std {
template <class T, class A> vector<T, A>& vector<T, A>::operator=(const vector& other)
{
    int at = (unsigned char*)this - g_to;
    if ((const unsigned char*)&other - g_from != at) ++g_wrong;
    ++g_order; if (at == 0x29) g_map = g_order; else if (at == 0x3c) g_words = g_order; else ++g_wrong;
    return *this;
}
template class vector<pair<unsigned long, CDefClassBase::CSubDefInfo>, allocator<pair<unsigned long, CDefClassBase::CSubDefInfo> > >;
}

static bool Copied(int at)
{
    if (at >= 0x1c && at < 0x24) return true;                       // PDefManager, GlobalIndex
    if (at >= 0x25 && at < 0x29) return true;                       // InstantiationName
    if (at == 0x36) return true;                                    // the flag of SubDefInfoMap
    return at >= 0x3c;                                              // the defaults
}

static int Assign(unsigned int seed)
{
    int i, bad = 0;
    for (i = 0; i < SIZE + 8; ++i) { seed = seed * 1103515245u + 12345u; g_was[i] = g_to[i] = (unsigned char)(seed >> 16); g_from[i] = (unsigned char)((seed >> 16) ^ 0xFF ^ ((seed >> 24) & 0x5A)); }
    g_order = g_base = g_map = g_words = g_wrong = 0;
    CConfigOptionsDefaultsDef& back = (*(CConfigOptionsDefaultsDef*)g_to = *(const CConfigOptionsDefaultsDef*)g_from);
    if ((void*)&back != g_to) bad |= 1;
    if (g_wrong || g_order != 2 || g_base != 1 || g_map != 2 || g_words != 0) bad |= 2;
    for (i = 0; i < SIZE + 8; ++i) {
        unsigned char want = i < SIZE && Copied(i) ? g_from[i] : g_was[i];
        if (i == 0x24) want = (unsigned char)((g_was[i] & ~7) | (g_from[i] & 7));       // Setup, Template and DefaultValsApplied; the other five bits stay
        if (g_to[i] != want) { if (!bad) printf("byte +0x%x\n", i); bad |= 4; }
    }
    return bad;
}

int main()
{
    int bad = 0; unsigned int i;
    for (i = 1; i <= 40; ++i) bad |= Assign(i * 7919u);
    if (bad) { printf("004345a0_TEST FAIL %d\n", bad); return 1; }
    printf("004345a0_TEST PASS\n");
    return 0;
}
