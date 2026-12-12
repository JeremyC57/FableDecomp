// Test for 0x009919C0 CASoundManager::RegisterSoundBank (C32X port of the Codex test). FABLE_TEST_LINK_SUBJECT: RegisterSoundBank
// runs from the row object; its callees are fixtures under their names in the shared headers. 48 cases: symbols or none, no / empty /
// named lip-sync file, open success or failure, a vector with or without room, a lip bank retained by another owner or not. Each case
// checks the call trace, the stored record and how many lip banks are deleted.
#define FABLE_TEST_LINK_SUBJECT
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
#include "engine/CDateAndTime.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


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
// The bank the subject constructs with `new CLipSyncDataBank` becomes a TestLip in place: the constructor fixture builds a TestLip over
// the new object, so the two virtual slots the subject reaches (0 = destructor, 1 = OpenReadOnly) are TestLip's.
CLipSyncDataBank::CLipSyncDataBank() { new (static_cast<void*>(this)) TestLip; }
// Defining that constructor emits the CLipSyncDataBank / CBankFileAsync / CBankFile virtual tables in this test, so every virtual they
// name needs a body. The subject reaches none of them (the object is a TestLip): each stub fails the test if called.
static void unreached(const char* what) { printf("FAIL unreached fixture %s\n", what); exit(3); }
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBankFile::~CBankFile() { unreached("CBankFile::~CBankFile"); }
CBankFileAsync::~CBankFileAsync() { unreached("CBankFileAsync::~CBankFileAsync"); }
CLipSyncDataBank::~CLipSyncDataBank() { unreached("CLipSyncDataBank::~CLipSyncDataBank"); }
void CBankFile::AddEntryMultipleFiles(const CCharString&, unsigned long, const CArray<CCharString>&, CCountedPointer<CBankStateBlock>) { unreached("AddEntryMultipleFiles"); }
unsigned long CBankFile::AdjustUpdateEntries() { unreached("AdjustUpdateEntries"); return 0; }
void CBankFile::Close() { unreached("CBankFile::Close"); }
void CBankFileAsync::Close() { unreached("CBankFileAsync::Close"); }
void CLipSyncDataBank::Close() { unreached("CLipSyncDataBank::Close"); }
unsigned long CLipSyncDataBank::GetDataFormatVersion() { unreached("GetDataFormatVersion"); return 0; }
CCharString CBankFile::GetEnumerationType(unsigned long) const { unreached("GetEnumerationType"); return CCharString(); }
void CBankFile::NotifyBankOpened() { unreached("NotifyBankOpened"); }
void CBankFile::NotifyBankSize(unsigned long, const CArray<CBankFileDataTypeCount>&) { unreached("CBankFile::NotifyBankSize"); }
void CLipSyncDataBank::NotifyBankSize(unsigned long, const CArray<CBankFileDataTypeCount>&) { unreached("CLipSyncDataBank::NotifyBankSize"); }
void CBankFile::NotifyEntryAdded(unsigned long, unsigned long, const CArray<char>&) { unreached("NotifyEntryAdded"); }
bool CBankFile::OpenFileReadOnly(const CWideString&, unsigned long) { unreached("CBankFile::OpenFileReadOnly"); return false; }
bool CBankFileAsync::OpenFileReadOnly(const CWideString&, unsigned long) { unreached("CBankFileAsync::OpenFileReadOnly"); return false; }
void CBankFile::OpenFileReadWrite(const CWideString&, unsigned long, unsigned long) { unreached("CBankFile::OpenFileReadWrite"); }
void CBankFileAsync::OpenFileReadWrite(const CWideString&, unsigned long, unsigned long) { unreached("CBankFileAsync::OpenFileReadWrite"); }
bool CBankFile::OpenReadOnly(const CCharString&, unsigned long) { unreached("CBankFile::OpenReadOnly"); return false; }
bool CBankFileAsync::OpenReadOnly(const CCharString&, unsigned long) { unreached("CBankFileAsync::OpenReadOnly"); return false; }
void CBankFile::OpenReadWrite(const CCharString&, unsigned long, unsigned long) { unreached("CBankFile::OpenReadWrite"); }
void CBankFileAsync::OpenReadWrite(const CCharString&, unsigned long, unsigned long) { unreached("CBankFileAsync::OpenReadWrite"); }
void CBankFile::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream&, CDataOutputStream&) { unreached("PrepareDataForInclusion"); }
void CBankFile::Update() { unreached("CBankFile::Update"); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() { unreached("CBaseClass::~CBaseClass"); }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { unreached("CBaseClassNonCopyable::~CBaseClassNonCopyable"); }
CCharString CLipSyncDataBank::GetEnumerationType(unsigned long) const { unreached("CLipSyncDataBank::GetEnumerationType"); return CCharString(); }
CDateAndTime CBankFile::GetLastModifiedTime(const CCharString&) { unreached("GetLastModifiedTime"); return *static_cast<CDateAndTime*>(0); }
bool CBankFile::IsDiskFile(unsigned long, unsigned long) { unreached("IsDiskFile"); return false; }
void CLipSyncDataBank::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, CCountedPointer<CBankStateBlock>, CDataOutputStream&, CDataOutputStream&) { unreached("CLipSyncDataBank::PrepareDataForInclusion"); }
void CBankFile::NotifyPostEntriesLoaded() { unreached("NotifyPostEntriesLoaded"); }
void CBankFile::NotifyEntryRemoved(unsigned long) { unreached("NotifyEntryRemoved"); }
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, const CArray<char>&) { unreached("NotifyEntryUpdated"); }
void CLipSyncDataBank::NotifyEntryAdded(unsigned long, unsigned long, const CArray<char>&) { unreached("CLipSyncDataBank::NotifyEntryAdded"); }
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