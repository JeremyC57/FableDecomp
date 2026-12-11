
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ATMOS_FLAG_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_BANKREGISTRATION
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CASoundBank.h"
#include "engine/CASoundManager.h"
#include "engine/NProgressDisplay.h"

#ifndef FABLE_TEST_LINK_SUBJECT
void CASoundManager::RegisterAtmosSoundBank(unsigned long id, const CWideString& name, const CWideString& fileName)
{
    CASoundBank* bank = CreateSoundBank(fileName);
    bank->SetAtmos();
    NProgressDisplay::DisplayProgress("Register Atmos Sound Bank", -1.0f, false, false);
    CRegisteredBank record;
    record.SymbolName = name.ToCharString();
    record.FileName = fileName.ToCharString();
    record.PSoundBank.Reset(bank);
    RegisteredBanks.Insert(id, record);
    RegisteredBanks.Update();
}

#endif
typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> BankEntry;

static char trace[64];
static unsigned steps;
static unsigned copies,overflows;
static const CWideString* wantedFile;
static void event(char phase) { trace[steps++] = phase; trace[steps] = 0; }

// Fixed storage for fixture strings. The subject reads the pointer and length;
// the remaining string operations are observed through their original methods.
struct TextStorage { char* data; unsigned length; char buffer[64]; };
static TextStorage strings[32];
static unsigned stringCount;
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* s, long length) {
    assert(length == -1 && stringCount < 32 && strlen(s) < 64);
    TextStorage& slot = strings[stringCount++];
    strcpy(slot.buffer, s);
    slot.data = slot.buffer;
    slot.length = strlen(s);
    PStringData = reinterpret_cast<CCharStringData*>(&slot);
}
CCharString::CCharString(const CCharString& s) : PStringData(s.PStringData) {}
CCharString::~CCharString() {}
const char CCharString::NullChar = 0;
const CCharString& CCharString::operator=(const CCharString& s) {
    PStringData = s.PStringData;
    return *this;
}
CWideString::CWideString(const wchar_t* s) : PStringData(reinterpret_cast<CWideStringData*>(const_cast<wchar_t*>(s))) {}
CWideString::~CWideString() {}
bool CWideString::operator!=(const wchar_t* s) const {
    assert(*s == 0);
    return *reinterpret_cast<const wchar_t*>(PStringData) != 0;
}
CCharString CWideString::ToCharString() const {
    const wchar_t* s = reinterpret_cast<const wchar_t*>(PStringData);
    char text[64];
    unsigned i = 0;
    while (s[i]) { assert(i < 63); text[i] = static_cast<char>(s[i]); ++i; }
    text[i] = 0;
    return CCharString(text);
}

void __fastcall NProgressDisplay::DisplayProgress(const CCharString& text,float progress,bool a,bool b) {
    assert(!strcmp(text.GetAsCharArray(),"Register Atmos Sound Bank") && progress==-1.0f && !a && !b);
    event('P');
}
struct TestBank {
    virtual ~TestBank() {}
    virtual void slot1() {} virtual void slot2() {} virtual void slot3() {} virtual void slot4() {}
    virtual void slot5() {} virtual void slot6() {} virtual void slot7() {}
    virtual void SetAtmos() { event('A'); }
};
static TestBank bank;
static CASoundBank* sound() { return reinterpret_cast<CASoundBank*>(&bank); }
static void __fastcall releaseSound(void* p) { assert(p==sound()); }
template<> void CCountedPointer<CASoundBank>::Reset(CASoundBank* p) {
    assert(!Data && !Info && p == sound());
    Data = p;
    Info = new CCPPointerInfo(1, releaseSound, p);
    event('B');
}
BankRecord::CRegisteredBank(const BankRecord& b)
    : PSoundBank(b.PSoundBank), PLipSyncBank(b.PLipSyncBank), SymbolName(b.SymbolName),
      FileName(b.FileName), SymbolFileName(b.SymbolFileName), LipSyncFileName(b.LipSyncFileName) { ++copies; }
BankRecord::~CRegisteredBank() {}

template<> void std::vector<BankEntry>::_M_insert_overflow(iterator pos, const BankEntry& x, const std::__false_type&, size_type count, bool atEnd) {
    assert(pos == _M_finish && pos == _M_end_of_storage._M_data && count == 1 && atEnd);
    ++overflows;
    ++_M_end_of_storage._M_data; // the fixture always reserves one unused physical slot
    new (_M_finish++) BankEntry(x);
}
template<> void __fastcall std::sort(BankEntry* first, BankEntry* last, CKeyPairCompareLess<long, BankRecord> less) {
    assert(last == first + 1 && !less(*first,*first));
    event('S');
}
struct ManagerImage {
    virtual ~ManagerImage() {}
    virtual CASoundBank* CreateSoundBank(const CWideString& file) {
        assert(&file == wantedFile);
        event('F');
        return sound();
    }
    char unused[0x28-4];
    CCountedPointer<CResourceBank> resources;
    BankEntry* begin;
    BankEntry* end;
    BankEntry* limit;
    unsigned char compare;
    bool dirty;
};

int main() {

    for(unsigned room=0;room<=1;++room) for(unsigned id=0;id<2;++id) {
        ManagerImage m;
        steps=stringCount=overflows=copies=0;
        trace[0]=0;
        m.begin=m.end=static_cast<BankEntry*>(::operator new(sizeof(BankEntry)));
        m.limit=m.begin+room; m.compare=0; m.dirty=false;
        CWideString name(L"region"),file(L"atmos.bank");
        wantedFile=&file;
        const unsigned long key=id?0xffffffffUL:57;
        reinterpret_cast<CASoundManager*>(&m)->RegisterAtmosSoundBank(key,name,file);
        assert(!strcmp(trace,"FAPBS"));
        assert(!m.dirty && m.end==m.begin+1 && copies==2 && overflows==1-room);
        assert(m.begin->first==static_cast<long>(key));
        BankRecord& record=m.begin->second;
        assert(record.PSoundBank.Data==sound() && !record.PLipSyncBank.Data);
        assert(!strcmp(record.SymbolName.GetAsCharArray(),"region") && !strcmp(record.FileName.GetAsCharArray(),"atmos.bank"));
        assert(!record.SymbolFileName.GetAsCharArray()[0] && !record.LipSyncFileName.GetAsCharArray()[0]);
        m.begin->~BankEntry();
        ::operator delete(m.begin);
    }
    puts("00991c10_TEST PASS");
    return 0;
}
