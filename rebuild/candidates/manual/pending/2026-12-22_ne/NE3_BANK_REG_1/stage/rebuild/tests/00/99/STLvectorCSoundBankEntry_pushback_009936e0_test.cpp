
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
template<> void std::vector<Entry>::push_back(const Entry&);
#endif

struct Entries : std::vector<Entry> {
    unsigned room() const { return static_cast<unsigned>(_M_end_of_storage._M_data-_M_start); }
    void reserveEmpty(unsigned count) {
        assert(begin()==end() && !begin());
        _M_start=_M_finish=_M_end_of_storage.allocate(count);
        _M_end_of_storage._M_data=_M_start+count;
    }
    void grow(unsigned pos,const Entry& value,unsigned count,bool atEnd) {
        _M_insert_overflow(begin()+pos,value,std::__false_type(),count,atEnd);
    }
};

int main() {

    BankRecord value;
    initialise(value,1);
    Entry one(11,value), two(22,value), add(33,value);
    for(unsigned state=0;state<4;++state) {
        Entries items;
        if(state & 1) items.reserveEmpty(8);
        Entry* room=items.begin(); items.push_back(one);
        items.push_back(two);
        items.push_back(items[0]);
        assert(items.size()==3 && items[0].first==11 && items[1].first==22 && items[2].first==11);
        assert(value.PSoundBank.Info->RefCount==7);
        if(state & 1) assert(items.begin()==room && items.room()==8); // room left: no new block
        else assert(items.room()==4); // full: grown one entry at a time, 1, 2, 4
        const bool atEnd=(state & 2)!=0;
        unsigned pos=atEnd?3:1;
        unsigned count=(state&1)?3:1;
        items.grow(pos,add,count,atEnd);
        assert(items.size()==3+count);
        assert(value.PSoundBank.Info->RefCount==7+count);
        for(unsigned i=0;i<items.size();++i) {
            unsigned expected = i<pos ? (i==1?22:11) : i<pos+count ? 33 : i-count==1 ? 22 : 11;
            assert(items[i].first==static_cast<long>(expected));
            checkData(items[i].second,1);
        }
    }
    assert(value.PSoundBank.Info->RefCount==4 && !releases);
    puts("009936e0_TEST PASS");
    return 0;
}
