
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
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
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

BankRecord::CRegisteredBank(const BankRecord& b)
    : PSoundBank(b.PSoundBank),PLipSyncBank(b.PLipSyncBank),SymbolName(b.SymbolName),FileName(b.FileName),
      SymbolFileName(b.SymbolFileName),LipSyncFileName(b.LipSyncFileName) {}

BankRecord& BankRecord::operator=(const BankRecord& b) {
    PSoundBank=b.PSoundBank; PLipSyncBank=b.PLipSyncBank;
    SymbolName=b.SymbolName; FileName=b.FileName; SymbolFileName=b.SymbolFileName; LipSyncFileName=b.LipSyncFileName;
    return *this;
}
BankRecord::~CRegisteredBank() {}

#ifdef FABLE_TEST_LINK_SUBJECT
namespace std { template<> void __fastcall __push_heap(Entry*,int,int,Entry,Compare); }
#endif

// One counted handle shared by every entry: a copy that leaks or is destroyed twice shows in its count.
static CCPPointerInfo shared(1, drop, &tags[0]);
static void share(BankRecord& r) {
    if(r.PSoundBank.Info==&shared) return;
    r.PSoundBank.ReleaseData(); r.PSoundBank.Data=reinterpret_cast<CASoundBank*>(&tags[0]); r.PSoundBank.Info=&shared; ++shared.RefCount;
}
static void set(Entry& e, int key) { e.first=key; share(e.second); e.second.SymbolName=CCharString(reinterpret_cast<const char*>(&tags[key])); }
static void valid(const Entry& e) { assert(value(e.second.SymbolName)==&tags[e.first]); }

int main() {

    for(int key=0;key<9;++key) for(int top=0;top<=1;++top) {
        Entry a[6], pending;
        const int keys[]={8,5,6,2,3,1};
        for(int i=0;i<6;++i) set(a[i],keys[i]);
        set(pending,key);
        std::__push_heap(a,4,top,pending,Compare());
        int expected[6]={8,5,6,2,3,1};
        int hole=4;
        while(hole>top && expected[(hole-1)/2]<key) { expected[hole]=expected[(hole-1)/2]; hole=(hole-1)/2; }
        expected[hole]=key;
        for(int j=0;j<6;++j) { valid(a[j]); assert(a[j].first==expected[j]); }
    }
    assert(shared.RefCount==1 && !releases);
    puts("00992940_TEST PASS");
    return 0;
}
