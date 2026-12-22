
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CASoundManager.h"

typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> Entry;
typedef CKeyPairCompareLess<long, BankRecord> Compare;

static unsigned char tags[9];
static int releases, destroyed;
static void __fastcall drop(void*) { ++releases; }
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* text, long) : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(text))) {}
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) {}
CCharString::~CCharString() { ++destroyed; }
static const CCharString* assigned[8];
static unsigned assigns;
const CCharString& CCharString::operator=(const CCharString& other) { if(assigns<8) assigned[assigns]=this; ++assigns; PStringData=other.PStringData; return *this; }
static const void* value(const CCharString& text) {
    const void* stored = 0;
    memcpy(&stored, &text, sizeof stored);
    return stored;
}
static void initialise(BankRecord& r, unsigned offset) {
    r.PSoundBank.Data = reinterpret_cast<CASoundBank*>(&tags[offset]);
    r.PSoundBank.Info = new CCPPointerInfo(1, drop, r.PSoundBank.Data);
    r.PLipSyncBank.Data = reinterpret_cast<CLipSyncDataBank*>(&tags[offset+1]);
    r.PLipSyncBank.Info = new CCPPointerInfo(1, drop, r.PLipSyncBank.Data);
    r.SymbolName = CCharString(reinterpret_cast<const char*>(&tags[offset]));
    r.FileName = CCharString(reinterpret_cast<const char*>(&tags[offset+1]));
    r.SymbolFileName = CCharString(reinterpret_cast<const char*>(&tags[offset+2]));
    r.LipSyncFileName = CCharString(reinterpret_cast<const char*>(&tags[offset+3]));
}
static void checkData(const BankRecord& r, unsigned offset) {
    assert(r.PSoundBank.Data == reinterpret_cast<CASoundBank*>(&tags[offset]));
    assert(r.PLipSyncBank.Data == reinterpret_cast<CLipSyncDataBank*>(&tags[offset+1]));
    assert(value(r.SymbolName)==&tags[offset] && value(r.FileName)==&tags[offset+1]);
    assert(value(r.SymbolFileName)==&tags[offset+2] && value(r.LipSyncFileName)==&tags[offset+3]);
}

#ifndef FABLE_TEST_LINK_SUBJECT
CASoundManager::CRegisteredBank& CASoundManager::CRegisteredBank::operator=(const CRegisteredBank& other)
{
    PSoundBank = other.PSoundBank;
    PLipSyncBank = other.PLipSyncBank;
    SymbolName = other.SymbolName;
    FileName = other.FileName;
    SymbolFileName = other.SymbolFileName;
    LipSyncFileName = other.LipSyncFileName;
    return *this;
}
// Pick-any: VC7.1 emits template copies in the final optimization mode. ReleaseData<CASoundBank> has a 44-byte size-optimized owner at 0042F9A0.
#pragma optimize("s",on)
#endif

BankRecord::CRegisteredBank(const BankRecord& b)
    : PSoundBank(b.PSoundBank),PLipSyncBank(b.PLipSyncBank),SymbolName(b.SymbolName),FileName(b.FileName),
      SymbolFileName(b.SymbolFileName),LipSyncFileName(b.LipSyncFileName) {}
BankRecord::~CRegisteredBank() {}

int main() {

    for (unsigned absent=0; absent<4; ++absent) {
        BankRecord source;
        initialise(source,1);
        if (absent & 1) source.PSoundBank.ReleaseData();
        if (absent & 2) source.PLipSyncBank.ReleaseData();
        unsigned before = releases;
        {
            BankRecord copy(source);
            assert(copy.PSoundBank.Info==source.PSoundBank.Info && copy.PLipSyncBank.Info==source.PLipSyncBank.Info);
            if (!(absent & 1)) assert(copy.PSoundBank.Info->RefCount==2);
            if (!(absent & 2)) assert(copy.PLipSyncBank.Info->RefCount==2);
            assert(value(copy.SymbolName)==&tags[1] && value(copy.FileName)==&tags[2]);
            assert(value(copy.SymbolFileName)==&tags[3] && value(copy.LipSyncFileName)==&tags[4]);
        }
        assert(releases==before);
        if (!(absent & 1)) assert(source.PSoundBank.Info->RefCount==1);
        if (!(absent & 2)) assert(source.PLipSyncBank.Info->RefCount==1);
    }
    assert(releases==8);
    {
        BankRecord left,right;
        initialise(left,0); initialise(right,4);
        BankRecord old(left);
        BankRecord* result=&(left=right);
        assert(result==&left); checkData(left,4); checkData(old,0);
        assert(left.PSoundBank.Info->RefCount==2 && left.PLipSyncBank.Info->RefCount==2);
        left=left;
        assert(left.PSoundBank.Info->RefCount==2 && left.PLipSyncBank.Info->RefCount==2);
        old=right;
        checkData(old,4);
        assert(releases==10);
        right.PSoundBank.ReleaseData();
        old=right;
        assert(!old.PSoundBank.Info && !old.PSoundBank.Data);
    }
    assert(releases==12);
    {
        // The four strings are assigned in member order, also when the record is assigned to itself.
        BankRecord left,right;
        initialise(left,0); initialise(right,4);
        assigns=0; left=right; left=left;
        assert(assigns==8);
        for(unsigned k=0;k<2;++k)
            assert(assigned[4*k]==&left.SymbolName && assigned[4*k+1]==&left.FileName && assigned[4*k+2]==&left.SymbolFileName && assigned[4*k+3]==&left.LipSyncFileName);
    }
    puts("00992630_TEST PASS");
    return 0;
}
