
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
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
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
#ifdef FABLE_TEST_LINK_SUBJECT
namespace std { template<> void __fastcall __partial_sort(Entry*,Entry*,Entry*,Entry*,Compare); }
template void __fastcall std::__adjust_heap(Entry*,int,int,Entry,Compare);
template void __fastcall std::sort_heap(Entry*,Entry*,Compare);
#endif

// One counted handle shared by every entry: a copy that leaks or is destroyed twice shows in its count.
static CCPPointerInfo shared(1, drop, &tags[0]);
static void share(BankRecord& r) {
    if(r.PSoundBank.Info==&shared) return;
    r.PSoundBank.ReleaseData(); r.PSoundBank.Data=reinterpret_cast<CASoundBank*>(&tags[0]); r.PSoundBank.Info=&shared; ++shared.RefCount;
}
static void set(Entry& e,int key) {e.first=key;share(e.second); e.second.SymbolName=CCharString(reinterpret_cast<const char*>(&tags[key]));}
static void track(Entry* a,int n,int counts[9],int delta) {
    for(int i=0;i<n;++i) {
        assert(a[i].first>=0 && a[i].first<9 && value(a[i].second.SymbolName)==&tags[a[i].first]);
        counts[a[i].first]+=delta;
    }
}

int main() {

    for(int seed=0;seed<43;++seed) for(int n=1;n<=19;++n) {
        Entry a[19];
        int counts[9]={0};
        for(int i=0;i<n;++i) set(a[i],(i*(seed+1)+seed*3+i*i)%9);
        
        track(a,n,counts,1);
        int middle=(seed%n)+1;
        std::__partial_sort(a,a+middle,a+n,(Entry*)0,Compare());
        for(int j=1;j<middle;++j) assert(a[j-1].first<=a[j].first);
        for(int k=middle;k<n;++k) assert(a[middle-1].first<=a[k].first);
        track(a,n,counts,-1);
        for(int c=0;c<9;++c) assert(!counts[c]);
    }
    assert(shared.RefCount==1 && !releases);
    puts("009934c0_TEST PASS");
    return 0;
}
