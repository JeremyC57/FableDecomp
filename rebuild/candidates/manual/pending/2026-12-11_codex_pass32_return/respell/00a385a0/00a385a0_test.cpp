#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "fixture-options.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00a385a0.cpp"
#else
#include "fable_string.h"
#include "engine/CCRCSymbolMap.h"
#endif

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
const char CCharString::NullChar = 0;
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() {}

static unsigned long entry(unsigned long n)
{
    for (unsigned i = 0; i < 8; ++i) n = (n >> 1) ^ (n & 1 ? 0xedb88320UL : 0);
    return n;
}
#define CRC4(n) entry(n),entry(n+1),entry(n+2),entry(n+3)
#define CRC16(n) CRC4(n),CRC4(n+4),CRC4(n+8),CRC4(n+12)
#define CRC64(n) CRC16(n),CRC16(n+16),CRC16(n+32),CRC16(n+48)
extern const unsigned long CRC32TAB[256] = {CRC64(0),CRC64(64),CRC64(128),CRC64(192)};
class NameView : public CCharString {
    CCharStringData block;
    struct DataAccess : public CBasicString<char> {
        static void bind(CBasicString<char>& target, char* bytes, unsigned long n)
        {
            char* CBasicString<char>::*data = &DataAccess::PData;
            unsigned long CBasicString<char>::*size = &DataAccess::StringLength;
            target.*data = bytes;
            target.*size = n;
        }
    };
public:
    void bind(char* bytes, unsigned long n)
    {
        DataAccess::bind(block.Data,bytes,n);
        PStringData = bytes ? &block : 0;
    }
};
class SymbolMapFixture : public CCRCSymbolMap {
public:
    void run(unsigned trial)
    {
        unsigned long seen[32], crcs[32], distinct=0;
        long values[32];
        NameView name;
        for (unsigned i = 0; i < 32; ++i) {
            char bytes[16];
            unsigned length = (i + trial) % 13;
            for (unsigned j = 0; j < length; ++j) bytes[j] = char((17 * j + (trial & 3)) & 255);
            bool null = (i % 9 == 0);
            if (null) length = 0;
            name.bind(null ? 0 : bytes, length);
            unsigned long key = 0;
            for (unsigned j = 0; j < length; ++j) key = entry(key ^ (unsigned char)bytes[j]);
            crcs[i] = key;
            values[i] = (i & 1 ? -1L : 1L)*(long)(trial * 32 + i);
            CheckForDuplicateSymbols = ((trial >> (i % 7)) & 1) != 0;
            AddSymbolDirty(name, values[i]);
            if (CheckForDuplicateSymbols) {
                unsigned k=0;
                while (k < distinct && seen[k] != key) ++k;
                if (k == distinct) seen[distinct++] = key;
            }
            assert(SLONGMap.size() == i + 1 && NamesUsed.size() == distinct);
            for (unsigned j=0; j<=i; ++j)
                assert(SLONGMap[j].first == crcs[j] && SLONGMap[j].second == values[j]);
            for (unsigned k=0; k<distinct; ++k) assert(NamesUsed.find(seen[k]) != NamesUsed.end());
        }
    }
};
int main()
{
    for (unsigned i=0; i<256; ++i) {
        SymbolMapFixture index;
        index.run(i);
    }
    puts("8192 symbol insertions\n00a385a0_TEST PASS");
    return 0;
}
