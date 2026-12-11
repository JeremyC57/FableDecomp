#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#define FABLE_RETAIL_LIPSYNC_ENTRY_SIZEOF
#include "rebuild_abi.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "engine/CArray.h"


#include <stdio.h>
#include <string.h>

// The host fixtures present the retail ABI at the entry and the two external
// Sizeof calls. No fixture vtable or game allocator participates in this function.
#ifdef FABLE_TEST_LINK_SUBJECT
template<> unsigned long FABLE_FASTCALL GFContainerSizeof(CArray<CLipSyncDataBankEntry>&);
#endif

static int sampleCalls, fileCalls;
static int sampleTag, fileTag;
static bool wrongReceiver;
unsigned long CLipSyncSampleData::Sizeof() const
{
    ++sampleCalls;
    if (static_cast<const void*>(this) != &sampleTag) wrongReceiver = true;
    return 23;
}
unsigned long CBankFileAsyncData::Sizeof() const
{
    ++fileCalls;
    if (static_cast<const void*>(this) != &fileTag) wrongReceiver = true;
    return 41;
}

struct EntryImage { void* data; float duration; };
struct DataImage {
    unsigned long resource[7];
    void* sample;
    void* sampleInfo;
    void* file;
    void* fileInfo;
    void* owner;
    void* bank;
};
struct ArrayImage { EntryImage* first; EntryImage* last; EntryImage* end; };

static bool check(EntryImage* entries, unsigned int count,
                  unsigned long expected, int samples, int files)
{
    CArray<CLipSyncDataBankEntry> array;
    const ArrayImage image = {entries, entries+count, entries+count};
    ArrayImage saved;
    memcpy(&saved,&array,sizeof(saved));
    memcpy(&array,&image,sizeof(image));
    sampleCalls = fileCalls = 0;
    wrongReceiver = false;
    const unsigned long result = GFContainerSizeof(array);
    memcpy(&array,&saved,sizeof(saved));
    return result == expected && sampleCalls == samples && fileCalls == files && !wrongReceiver;
}
int main()
{
    if (sizeof(CArray<CLipSyncDataBankEntry>) != sizeof(ArrayImage) ||
        sizeof(CLipSyncDataBankEntry) != sizeof(EntryImage) || sizeof(DataImage) != 52) return 1;
    DataImage both = {0}, noChildren = {0}, sampleOnly = {0}, fileOnly = {0};
    both.sample = sampleOnly.sample = &sampleTag;
    both.file = fileOnly.file = &fileTag;
    EntryImage entries[5] = {{0,0}, {&noChildren,0}, {&sampleOnly,0}, {&fileOnly,0}, {&both,0}};
    // 12 for the vector, 4 per iterator, 8 per entry, 52 per owned CData
    // and 8 per counted pointer independent of its pointee.
    if (!check(entries,0,12,0,0) || !check(entries,1,24,0,0)) return 2;
    if (!check(entries+1,1,92,0,0) || !check(entries+2,1,115,1,0)) return 3;
    if (!check(entries+3,1,133,0,1) || !check(entries+4,1,156,1,1)) return 4;
    if (!check(entries,5,472,2,2)) return 5;
    puts("00a43df0_TEST PASS");
    return 0;
}
