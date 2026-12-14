// Behaviour test for 0x007F4B60 CTCHasName::GetNPCNameAndFullTitle: "<short name>" + L" - " (retail 0x0122E070) + the occupation's text
// when the bank has that entry, else the short name, else L"Missing text tag" (0x01271DA8).
// NF420 (2026-11-25): LINKED test -- it links the row object (the row function is declared here, not defined); the callees are defined
// under the row's own spellings over a small wide-string model (strings are never freed), so the test asserts the exact texts; a
// mutated literal fails.
//
// Test taken from the Codex pass 33 unit respell/007f4b60: the landed test does not link or pass against the respelt object. The comments above are the landed test's.
#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cwchar>
#include <cstddef>

static int strings;
class CWideString {
public:
    wchar_t* value;
    CWideString(const wchar_t* text) { init(text); }
    CWideString(const CWideString& other) { init(other.value); }
    CWideString() { init(L""); }
    ~CWideString() { delete[] value; --strings; }
    const CWideString& operator=(const CWideString& other) {
        if (this != &other) {
            delete[] value;
            --strings;
            init(other.value);
        }
        return *this;
    }
    long GetLength() const { return wcslen(value); }
private:
    void init(const wchar_t* text) {
        value = new wchar_t[wcslen(text)+1];
        wcscpy(value,text);
        ++strings;
    }
};
inline CWideString __fastcall operator+(const CWideString& left, const wchar_t* right) {
    wchar_t pair[100];
    assert(wcslen(left.value) + wcslen(right) < 100);
    return CWideString(wcscat(wcscpy(pair,left.value),right));
}
inline CWideString __fastcall operator+(const CWideString& left, const CWideString& right) {
    return left + right.value;
}

struct Record { unsigned offset, length; unsigned char type; bool valid; };
struct Packed { unsigned long* words; unsigned size; unsigned char bits; unsigned bias; };
class CBankFile {
public:
    unsigned header, size, tables[6];
    Record *records, *end, *capacity;
    unsigned other[11];
    Packed types, flags;
#ifdef FABLE_TEST_BANK_OWNERS
    bool EntryExists(unsigned long index) const;
    unsigned long GetEntryDataType(unsigned long index) const;
#else
    bool EntryExists(unsigned long index) const {
        if (!index || index >= size) return false;
        if (!flags.size) return records[index].valid;
        --index;
        return (flags.words[index/32] >> (index%32)) & 1;
    }
#endif
};
#ifdef FABLE_TEST_BANK_OWNERS
class CPackedUIntArray { static unsigned long BitMasks[]; };
unsigned long CPackedUIntArray::BitMasks[33] = {0,1};
#endif

static unsigned titleID, titleReads, nameReads, groupReads, deletes, shared;
static const wchar_t *shortName, *title;
struct Ref {
    virtual ~Ref() {}
    virtual void release() const { assert(count==0); ++deletes; }
    unsigned count;
};
template<class T> class CIVCountedPointer {
public:
    T* p;
    explicit CIVCountedPointer(T* value) : p(value) {}
};
namespace NGameText {
class CTextEntry : public Ref {
public:
    const wchar_t* text;
    CWideString GetText() const { assert(count); return CWideString(text); }
};
class CGroupEntry : public Ref {
public:
    unsigned data[5];
    long *first, *last, *capacity;
};
static CTextEntry role, name;
static CGroupEntry group;
static long onlyChoice = 68;
class CDataBank : public CBankFile {
public:
    CIVCountedPointer<const CTextEntry> GetPTextEntry(unsigned long index, bool load) const {
        assert(load && (index==titleID || index==67 || index==68));
        CTextEntry& entry = index==titleID ? role : name;
        if (index==titleID) ++titleReads;
        else ++nameReads;
        assert(entry.count==shared);
        ++entry.count;
        entry.text = index==titleID ? title : shortName;
        return CIVCountedPointer<const CTextEntry>(&entry);
    }
    CIVCountedPointer<const CGroupEntry> GetPGroupEntry(unsigned long index, bool load) const {
        assert(load && index==67 && group.count==shared);
        ++groupReads;
        ++group.count;
        group.first = &onlyChoice;
        group.last = group.capacity = group.first+1;
        return CIVCountedPointer<const CGroupEntry>(&group);
    }
};
}
class CMainGameComponent {
    unsigned prefix[5];
protected:
    static CMainGameComponent* PMainGameComponent;
public:
    NGameText::CDataBank* bank;
    void attach(NGameText::CDataBank& b) { bank=&b; PMainGameComponent=this; }
};
CMainGameComponent* CMainGameComponent::PMainGameComponent;

struct Definition { unsigned other[10]; unsigned defaultID, home, occupation; };
struct Thing { unsigned prefix[6]; unsigned __int64 id; };
static Thing thing;
static unsigned mode, writes;
class CThingManager {
public:
    bool DoesNPCNameEntryExistForThing(unsigned __int64 id) {
        assert(id==thing.id); return !mode;
    }
    CWideString GetNameForThing_OnlyCalledFromTCHasName(unsigned __int64 id) {
        assert(!mode && id==thing.id); return CWideString(shortName);
    }
    void SetNameForThing(unsigned __int64 id,const CWideString& value) {
        assert(mode && id==thing.id && wcscmp(value.value,shortName)==0); ++writes;
    }
};
class CTCBase {
public:
    unsigned header;
    Thing* parent;
    unsigned flags;
    CThingManager& manager() { return GetThingManager(); }
protected:
    CThingManager& GetThingManager() { static CThingManager m; return m; }
};
class CTCHasName : public CTCBase {
public:
    Definition* def;
#ifdef FABLE_TEST_BANK_OWNERS
    CWideString GetNPCShortName();
#else
    CWideString GetNPCShortName() { return CWideString(shortName); }
#endif
    CWideString GetNPCNameAndFullTitle();
};

int main() {
    static NGameText::CDataBank bank;
    CMainGameComponent mainGame;
    mainGame.attach(bank);
    CTCHasName npc;
    Definition def = {};
    npc.def=&def;
    npc.parent=&thing;
    thing.id = (static_cast<unsigned __int64>(57)<<32) + 37;
    Record records[69] = {};
    unsigned long valid[3], types[3];
    bank.size=69;
    bank.records=records;
    bank.end=bank.capacity=records+69;
    bank.flags.words=valid;
    bank.types.words=types;
    bank.types.bits=bank.flags.bits=1;
    assert(sizeof(Record)==12 && sizeof(Packed)==16 && sizeof(CTCHasName)==16);
    assert(offsetof(CBankFile,flags)==0x68 && offsetof(Definition,occupation)==0x30);

    // Exercise each fixture before crossing into the separately linked code.
    shortName=L"Test";
    title=L"Mill";
    titleID=11;
    {
        CWideString a, b(shortName), copy(b);
        a=copy;
        assert(a.GetLength()==4 && (a+L" "+b).GetLength()==9);
        assert(!bank.EntryExists(0));
        assert(bank.GetPTextEntry(titleID,true).p->GetText().GetLength()==4);
        NGameText::role.count=0;
#ifdef FABLE_TEST_BANK_OWNERS
        assert(bank.GetPGroupEntry(67,true).p->first[0]==68);
        NGameText::group.count=0;
        CThingManager& m=npc.manager();
        assert(m.DoesNPCNameEntryExistForThing(thing.id));
        assert(m.GetNameForThing_OnlyCalledFromTCHasName(thing.id).GetLength()==4);
        mode=1;
        m.SetNameForThing(thing.id,b);
        mode=0;
#endif
        assert(npc.GetNPCShortName().GetLength()==4);
    }
    unsigned count=0;
#ifdef FABLE_TEST_BANK_OWNERS
    const unsigned modes=4;
#else
    const unsigned modes=1;
#endif
    for (mode=0; mode<modes; ++mode)
    for (unsigned pattern=0; pattern<64; ++pattern)
    for (unsigned id=0; id<70; ++id) {
        titleID = id<67 ? id : id==67 ? 69 : id==68 ? 70 : ~0U;
        bool packed=!!(pattern & 1);
        bool validRole=!!(pattern & 2);
        bool found=titleID && titleID<bank.size && validRole;
        shortName=mode==3 || (pattern & 4) ? L"" : pattern & 8 ? L"Jo\x00EB" : L"Miller";
        title=pattern & 16 ? L"" : L"Smith";
        shared=(pattern & 32) ? 3 : 0;
        def.defaultID=mode==3 ? 0 : 67;
        def.occupation=titleID;
        bank.flags.size=bank.types.size=packed ? 68 : 0;
        for (unsigned i=0;i<3;++i) valid[i]=types[i]=0;
        for (unsigned j=1;j<=68;++j) {
            bool exists=j>=67 || (j==titleID && validRole);
            bool group=j==67 && mode==2;
            records[j].valid=packed ? !exists : exists;
            records[j].type=packed ? !group : group;
            if (exists) valid[(j-1)/32] |= 1UL<<((j-1)%32);
            if (group) types[(j-1)/32] |= 1UL<<((j-1)%32);
        }
        NGameText::group.count=NGameText::role.count=NGameText::name.count=shared;
        deletes=titleReads=groupReads=nameReads=writes=0;
        wchar_t expected[100];
        wcscpy(expected,shortName);
        if (found) { wcscat(expected,L" - "); wcscat(expected,title); }
        else if (!*shortName) wcscpy(expected,L"Missing text tag");
        {
            CWideString result=npc.GetNPCNameAndFullTitle();
            assert(!wcscmp(result.value,expected));
            assert(strings==1);
        }
        assert(!strings && titleReads==unsigned(found));
        assert(nameReads==unsigned(mode==1 || mode==2) && groupReads==unsigned(mode==2));
        assert(writes==nameReads && deletes==(shared ? 0 : nameReads+titleReads+groupReads));
        assert(NGameText::group.count==shared && NGameText::role.count==shared && NGameText::name.count==shared);
        ++count;
    }
    printf("007f4b60_TEST PASS %u name, occupation, bank and lifetime cases\n",count);
}
