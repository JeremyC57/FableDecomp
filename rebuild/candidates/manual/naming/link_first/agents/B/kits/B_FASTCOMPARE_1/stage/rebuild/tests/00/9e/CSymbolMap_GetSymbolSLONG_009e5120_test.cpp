// Behaviour test for 0x009E5120 CSymbolMap::GetSymbolSLONG (links the source object): value of a mapped name, 0 for a name
// that falls between entries, before the first or past the end. The map is in FastCompare order (length first), not in text order.
#include <cstdio>
#include <cstring>
class CCharStringData { public: const char* m_pChars; unsigned long m_length; };
class CCharString {
public:
    CCharStringData* m_pStringData;
    bool FastCompare(const CCharString& other) const;
};
// The callee 0x009E6530 as retail orders: the same block is not less, an unassigned string first, then the shorter one, then 32-bit words.
bool CCharString::FastCompare(const CCharString& other) const
{
    const CCharStringData* a = m_pStringData; const CCharStringData* b = other.m_pStringData;
    if (a == b) return false;
    if (!a) return true;
    if (!b) return false;
    if (a->m_length != b->m_length) return a->m_length < b->m_length;
    for (unsigned long at = 0; at < a->m_length; at += 4) {
        unsigned long x, y; std::memcpy(&x, a->m_pChars + at, 4); std::memcpy(&y, b->m_pChars + at, 4);
        if (x != y) return x < y;
    }
    return false;
}
struct CSymbolInfo { CCharString GroupName; CCharString EntryName; long Val; };
struct SSymbolPair { CCharString first; CSymbolInfo second; };
struct CSymbolVectorMap { SSymbolPair* m_pFirst; SSymbolPair* m_pLast; SSymbolPair* m_pEnd; };
class CSymbolMap { public:
    void* _padding_; CSymbolVectorMap SLONGMap;
    long GetSymbolSLONG(const CCharString& name) const;
};
static char s_text[9][12] = { "kiwi", "pear", "apple", "kiwi", "apple", "pear", "lime", "olive", "banana" };
int main()
{
    CCharStringData d[9]; CCharString k[9]; SSymbolPair e[3]; int i;
    std::memset(e, 0, sizeof(e));
    for (i = 0; i < 9; ++i) { d[i].m_pChars = s_text[i]; d[i].m_length = (unsigned long)std::strlen(s_text[i]); k[i].m_pStringData = &d[i]; }
    // FastCompare order: kiwi < pear (words), both before the longer apple; text order would put apple first.
    for (i = 0; i < 3; ++i) { e[i].first = k[i]; e[i].second.Val = 10 * (i + 1); }
    bool ok = e[0].first.FastCompare(e[1].first) && e[1].first.FastCompare(e[2].first);
    CSymbolMap m; m._padding_ = 0; m.SLONGMap.m_pFirst = e; m.SLONGMap.m_pLast = e + 3; m.SLONGMap.m_pEnd = e + 3;
    ok = ok && m.GetSymbolSLONG(k[3]) == 10 && m.GetSymbolSLONG(k[4]) == 30 && m.GetSymbolSLONG(k[5]) == 20;   // mapped
    ok = ok && m.GetSymbolSLONG(k[6]) == 0 && m.GetSymbolSLONG(k[7]) == 0 && m.GetSymbolSLONG(k[8]) == 0;      // lime, olive, banana: not mapped
    m.SLONGMap.m_pLast = e;
    ok = ok && m.GetSymbolSLONG(k[3]) == 0;                                                                     // empty map
    std::printf(ok ? "009e5120_TEST PASS\n" : "009e5120_TEST FAIL\n");
    return ok ? 0 : 1;
}
