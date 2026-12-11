#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_BANKREGISTRATION
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_LIPSYNC_BANK_CLOSE
#define FABLE_RETAIL_LIPSYNC_BANK_DTOR
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CLipSyncDataBank.h"
#include "engine/CASoundBank.h"
#include "engine/CASoundManager.h"
#include "engine/NProgressDisplay.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifndef FABLE_TEST_LINK_SUBJECT
void CASoundManager::RegisterSoundBank(unsigned long id, const CWideString& symbolName,
                                       const CWideString& fileName, const CWideString& symbolFileName,
                                       const CCharString& lipSyncFileName)
{
    NProgressDisplay::DisplayProgress("Register Sound Bank 1", -1.0f, false, false);
    CASoundBank* bank = CreateSoundBank(fileName);
    NProgressDisplay::DisplayProgress("Register Sound Bank 2", -1.0f, false, false);
    if (symbolFileName != L"")
        bank->InitSymbols(symbolFileName);

    CRegisteredBank record;
    record.SymbolName = symbolName.ToCharString();
    record.FileName = fileName.ToCharString();
    record.SymbolFileName = symbolFileName.ToCharString();
    record.LipSyncFileName = lipSyncFileName;
    record.PSoundBank.Reset(bank);

    bool loaded = false;
    if (!lipSyncFileName.IsEmpty()) {
        record.PLipSyncBank.Reset(new CLipSyncDataBank);
        record.PLipSyncBank->SetResourceBank(ResourceBank);
        loaded = record.PLipSyncBank->OpenReadOnly(lipSyncFileName, 2);
    }
    if (!loaded)
        record.PLipSyncBank.ReleaseData();
    RegisteredBanks.Insert(id, record);
    RegisteredBanks.Update();
}

#endif

typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> BankEntry;

static char trace[64];
static unsigned steps;
static bool openResult, retainLip;
static unsigned deletedLips, copies, overflows;
static CLipSyncDataBank* extraLip;
static CCPPointerInfo* extraInfo;
static const CWideString* wantedFile;
static const CWideString* wantedSymbols;
static const CCharString* wantedLip;
static const CCountedPointer<CResourceBank>* wantedResource;
static unsigned soundToken;
static CASoundBank* sound() { return reinterpret_cast<CASoundBank*>(&soundToken); }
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
void __fastcall NProgressDisplay::DisplayProgress(const CCharString& text, float progress, bool a, bool b) {
    assert(progress == -1.0f && !a && !b);
    if (!steps) { assert(!strcmp(text.GetAsCharArray(), "Register Sound Bank 1")); event('1'); }
    else { assert(!strcmp(text.GetAsCharArray(), "Register Sound Bank 2")); event('2'); }
}
void CASoundBank::InitSymbols(const CWideString& name) {
    assert(this == sound() && &name == wantedSymbols);
    event('I');
}

// The two ABI adapters supply the only virtual slots reached by the subject.
class TestLip {
public:
    TestLip();
    virtual ~TestLip() {}
    virtual bool OpenReadOnly(const CCharString& file, unsigned long flags) {
        assert(&file == wantedLip && flags == 2);
        event('O');
        return openResult;
    }
};
TestLip::TestLip() { event('N'); }
#pragma comment(linker, "/alternatename:??0CLipSyncDataBank@@QAE@XZ=??0TestLip@@QAE@XZ")
void CLipSyncDataBank::SetResourceBank(const CCountedPointer<CResourceBank>& bank) {
    assert(&bank == wantedResource);
    event('R');
}
static void __fastcall releaseSound(void* p) { assert(p == sound()); }
static void __fastcall releaseLip(void* p) {
    ++deletedLips;
    static_cast<TestLip*>(p)->~TestLip();
    ::operator delete(p);
}
template<> void CCountedPointer<CASoundBank>::Reset(CASoundBank* p) {
    assert(!Data && !Info && p == sound());
    Data = p;
    Info = new CCPPointerInfo(1, releaseSound, p);
    event('B');
}
template<> void CCountedPointer<CLipSyncDataBank>::Reset(CLipSyncDataBank* p) {
    assert(!Data && !Info && p);
    Data = p;
    Info = new CCPPointerInfo(retainLip ? 2 : 1, releaseLip, p);
    if (retainLip) { extraLip = p; extraInfo = Info; }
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
static void check(bool symbols, unsigned lipKind, bool succeeds, bool room, bool retain) {
    ManagerImage m;
    assert(offsetof(ManagerImage, resources) == 0x28 && offsetof(ManagerImage, begin) == 0x30);
    m.begin = m.end = static_cast<BankEntry*>(::operator new(sizeof(BankEntry)));
    m.limit = m.begin + (room ? 1 : 0);
    m.compare = 0;
    m.dirty = false;
    stringCount = steps = deletedLips = copies = overflows = 0;
    trace[0] = 0;
    extraInfo = 0;
    openResult = succeeds;
    retainLip = retain;
    CWideString symbol(L"bank"), file(L"audio.bank"), symbolFile(symbols ? L"audio.sym" : L"");
    CCharString noStorage, lip(lipKind == 2 ? "speech.lip" : "");
    wantedFile = &file;
    wantedSymbols = &symbolFile;
    wantedLip = lipKind == 0 ? &noStorage : &lip;
    wantedResource = &m.resources;
    reinterpret_cast<CASoundManager*>(&m)->RegisterSoundBank(37, symbol, file, symbolFile, *wantedLip);
    const bool loads = lipKind == 2;
    char expected[32] = "1F2";
    if (symbols) strcat(expected, "I");
    strcat(expected, loads ? "BNROS" : "BS");
    assert(!strcmp(trace, expected));
    assert(!m.dirty && m.end == m.begin + 1 && copies == 2 && overflows == !room);
    BankRecord& b = m.begin->second;
    assert(m.begin->first == 37 && b.PSoundBank.Get() == sound());
    assert(!strcmp(b.SymbolName.GetAsCharArray(), "bank") && !strcmp(b.FileName.GetAsCharArray(), "audio.bank"));
    assert(!strcmp(b.SymbolFileName.GetAsCharArray(), symbols ? "audio.sym" : ""));
    assert(!strcmp(b.LipSyncFileName.GetAsCharArray(), loads ? "speech.lip" : ""));
    assert((b.PLipSyncBank.Get() != 0) == (loads && succeeds));
    assert(deletedLips == (loads && !succeeds && !retain));
    m.begin->~BankEntry();
    if (extraInfo) {
        assert(extraInfo->RefCount == 1 && extraInfo->Data == extraLip);
        releaseLip(extraLip);
        delete extraInfo;
    }
    assert(deletedLips == static_cast<unsigned>(loads));
    ::operator delete(m.begin);
}
int main() {
    for (unsigned mask = 0; mask < 16; ++mask)
        for (unsigned lipKind = 0; lipKind < 3; ++lipKind)
            check((mask & 1) != 0, lipKind, (mask & 2) != 0, (mask & 4) != 0, (mask & 8) != 0);
    puts("009919c0_TEST PASS");
    return 0;
}
