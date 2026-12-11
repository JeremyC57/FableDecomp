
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
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#endif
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
const CCharString& CCharString::operator=(const CCharString& other) { PStringData=other.PStringData; return *this; }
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

BankRecord::CRegisteredBank(const BankRecord& b)
    : PSoundBank(b.PSoundBank),PLipSyncBank(b.PLipSyncBank),SymbolName(b.SymbolName),FileName(b.FileName),
      SymbolFileName(b.SymbolFileName),LipSyncFileName(b.LipSyncFileName) {}
#endif
BankRecord::~CRegisteredBank() {}

BankRecord& BankRecord::operator=(const BankRecord& b) {
    PSoundBank=b.PSoundBank; PLipSyncBank=b.PLipSyncBank;
    SymbolName=b.SymbolName; FileName=b.FileName; SymbolFileName=b.SymbolFileName; LipSyncFileName=b.LipSyncFileName;
    return *this;
}

int main() {

    Entry src[3];
    for(unsigned i=0;i<3;++i) { src[i].first=10+i; initialise(src[i].second,i); }
    for(unsigned n=0;n<=3;++n) {
        Entry* storage=static_cast<Entry*>(::operator new(3*sizeof(Entry)));
        Entry* end=std::__uninitialized_fill_n(storage,n,src[0],std::__false_type());
        assert(end==storage+n);
        for(unsigned j=0;j<n;++j) {
            unsigned index=0;
            assert(storage[j].first==10+static_cast<long>(index));
            checkData(storage[j].second,index);
            assert(storage[j].second.PSoundBank.Info==src[index].second.PSoundBank.Info);
        }
        for(unsigned k=0;k<n;++k) storage[k].~Entry();
        assert(src[0].second.PSoundBank.Info->RefCount==1 && !releases);
        ::operator delete(storage);
    }
    puts("009927f0_TEST PASS");
    return 0;
}
