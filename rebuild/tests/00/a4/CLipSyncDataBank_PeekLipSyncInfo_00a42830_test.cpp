#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_CLIPSYNCDATABANK_LIPSYNCDATA
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#include "fable_string.h"
#include "engine/CLipSyncDataBank.h"


#include "engine/CDateAndTime.h"
#include <stdio.h>
#include <stdlib.h>

CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() {}
CWideString::CWideString() : PStringData(0) {}
CWideString::~CWideString() {}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBankFile::~CBankFile() {}
CBankFileAsync::~CBankFileAsync() {}
bool CBankFile::OpenReadOnly(const CCharString&,unsigned long) { abort(); }
void CBankFile::OpenReadWrite(const CCharString&,unsigned long,unsigned long) { abort(); }
bool CBankFile::OpenFileReadOnly(const CWideString&,unsigned long) { abort(); }
void CBankFile::OpenFileReadWrite(const CWideString&,unsigned long,unsigned long) { abort(); }
void CBankFile::Close() { abort(); }
void CBankFile::AddEntryMultipleFiles(const CCharString&,unsigned long,const CArray<CCharString>&,const CCountedPointer<CBankStateBlock>) { abort(); }
void CBankFile::Update() { abort(); }
unsigned long CBankFile::AdjustUpdateEntries() { abort(); }
void CBankFile::NotifyBankSize(unsigned long,const CArray<CBankFileDataTypeCount>&) { abort(); }
void CBankFile::NotifyBankOpened() { abort(); }
void CBankFile::NotifyEntryAdded(unsigned long,unsigned long,const CArray<char>&) { abort(); }
void CBankFile::NotifyEntryUpdated(unsigned long,unsigned long,const CArray<char>&) { abort(); }
void CBankFile::NotifyEntryRemoved(unsigned long) { abort(); }
void CBankFile::NotifyPostEntriesLoaded() { abort(); }
void CBankFile::PrepareDataForInclusion(unsigned long,const CArray<CCharString>&,unsigned long,const CCountedPointer<CBankStateBlock>,CDataOutputStream&,CDataOutputStream&) { abort(); }
bool CBankFile::IsDiskFile(unsigned long,unsigned long) { abort(); }
CDateAndTime CBankFile::GetLastModifiedTime(const CCharString&) { abort(); }
CCharString CBankFile::GetEnumerationType(unsigned long) const { abort(); }
bool CBankFileAsync::OpenReadOnly(const CCharString&,unsigned long) { abort(); }
void CBankFileAsync::OpenReadWrite(const CCharString&,unsigned long,unsigned long) { abort(); }
bool CBankFileAsync::OpenFileReadOnly(const CWideString&,unsigned long) { abort(); }
void CBankFileAsync::OpenFileReadWrite(const CWideString&,unsigned long,unsigned long) { abort(); }
void CBankFileAsync::Close() { abort(); }

static const CBankFile* expected_bank;
static unsigned long expected_index, calls;
static bool exists;
bool CBankFile::EntryExists(unsigned long index) const
{
    if (this != expected_bank || index != expected_index) abort();
    ++calls;
    return exists;
}
class TestBank : public CLipSyncDataBank {
protected:
    unsigned long GetDataFormatVersion() { abort(); }
};
int main()
{
    TestBank bank;
    expected_bank = &bank;
    unsigned int cases = 0;
    CLipSyncDataBankEntry entry;
    for (unsigned int count = 0; count <= 24; ++count) {
        if (count) bank.Entries.push_back(entry);
        for (unsigned int index = 0; index <= count + 1; ++index) {
            for (unsigned int valid = 0; valid < 2; ++valid) {
                expected_index = index;
                exists = valid && index < count;
                const CLipSyncDataBankEntry* expected = exists ? &bank.Entries[index] : 0;
                if (bank.PeekLipSyncInfo(index) != expected || calls != ++cases) return 1;
            }
        }
        exists = false;
        expected_index = ~0ul;
        if (bank.PeekLipSyncInfo(expected_index) || calls != ++cases) return 1;
    }
    printf("00a42830_TEST PASS (%u cases)\n", cases);
    return 0;
}
