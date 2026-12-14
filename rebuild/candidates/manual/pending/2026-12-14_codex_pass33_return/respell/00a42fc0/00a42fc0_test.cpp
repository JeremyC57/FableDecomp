#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include "engine/CCountedPointer.h"

// Fixture storage for the relevant bank, resource and sample fields only.
class CLipSyncSampleData { public: unsigned marker; };
struct Record { unsigned offset, length; unsigned char type; bool valid; };
class CBankFile {
public:
    unsigned header, size, tables[6];
    Record *records, *last, *limit;
    unsigned other[78];
#ifdef FABLE_TEST_BANK_OWNERS
    bool EntryExists(unsigned long index) const;
#else
    bool EntryExists(unsigned long index) const {
        return index && index < size && records[index].valid;
    }
#endif
};
class CResourceList;
class CResource {
public:
    unsigned base[2];
    CResourceList* list;
    CResource *prev, *next;
    unsigned flags, frame;
    static void exercise(CResource& root, CResource& node) {
        node.ListInsert(&root, &root);
        node.ListRemove();
        assert(root.next == &root && root.prev == &root);
    }
private:
#ifdef FABLE_TEST_BANK_OWNERS
    void ListRemove();
    void ListInsert(CResource* before, CResource* after);
#else
    void ListRemove() {
        prev->next = next;
        next->prev = prev;
        prev = next = 0;
    }
    void ListInsert(CResource* before, CResource* after) {
        prev = before;
        next = after;
        before->next = after->prev = this;
    }
#endif
};
class CResourceList {
public:
    unsigned prefix;
    CResource head;
    unsigned stats[3], frame, tail[3];
};

class CLipSyncDataBank;
static unsigned loads, builds, expectedIndex;
static CLipSyncDataBank* expectedBank;
static CLipSyncSampleData sample;
static CCPPointerInfo count(4, 0, &sample);
class CLipSyncDataBankEntry {
public:
    class CData : public CResource {
    public:
        CLipSyncSampleData* sampleData;
        CCPPointerInfo* info;
        unsigned other[4];
        void BuildLipSync() {
            assert(!sampleData && !info);
            ++builds;
            sampleData = &sample;
            info = &count;
        }
    };
    CData* data;
    float duration;
    static CData* pending;
    static void exercise(CLipSyncDataBankEntry& entry, CLipSyncDataBank& bank) {
        entry.BeginLoading(expectedIndex, bank);
        entry.data->BuildLipSync();
    }
private:
    void BeginLoading(unsigned long index, CLipSyncDataBank& bank) {
        assert(!data && index == expectedIndex && &bank == expectedBank);
        ++loads;
        data = pending;
    }
};
CLipSyncDataBankEntry::CData* CLipSyncDataBankEntry::pending;
class CLipSyncDataBank : public CBankFile {
public:
    CLipSyncDataBankEntry *first, *end, *capacity;
    unsigned tail[4];
    CCountedPointer<CLipSyncSampleData> GetLipSyncData(unsigned long index) const;
};
#ifdef FABLE_TEST_BANK_OWNERS
class CPackedUIntArray { static unsigned long BitMasks[]; };
unsigned long CPackedUIntArray::BitMasks[33] = {0, 1};
#endif

int main()
{
    static CLipSyncDataBank bank;
    Record records[37] = {};
    CLipSyncDataBankEntry entries[37] = {};
    static CLipSyncDataBankEntry::CData data;
    CResourceList list = {};
    CResource sibling = {};
    assert(sizeof(CBankFile) == 0x164 && sizeof(data) == 0x34);
    assert(sizeof(entries[0]) == 8 && sizeof(list) == 0x3c);
    expectedBank = &bank;
    bank.records = records;
    bank.last = bank.limit = records + 37;
    bank.first = entries;
    bank.end = bank.capacity = entries + 37;
    CLipSyncDataBankEntry::pending = &data;
    CLipSyncDataBankEntry::exercise(entries[0], bank);
    CResource::exercise(list.head, sibling);
    for (unsigned n = 0; n < 8192; ++n) {
        loads = builds = 0;
        expectedIndex = (n / 32) % 37;
        bank.size = (n & 1) ? 37 : 19;
        records[expectedIndex].valid = (n & 2) != 0;
        bool present = expectedIndex && expectedIndex < bank.size && (n & 2);
        assert(bank.EntryExists(expectedIndex) == present);
        // A miss can reuse a cached entry. An empty slot requires a valid record.
        bool needLoad = present && (n & 4);
        bool needBuild = needLoad || (n & 8);
        CLipSyncDataBankEntry& slot = entries[expectedIndex];
        slot.data = needLoad ? 0 : &data;
        slot.duration = 12.5f;
        data.sampleData = needBuild ? 0 : &sample;
        data.info = needBuild ? 0 : &count;
        unsigned frame = n % 3 ? n * 7 : ~0U;
        list.frame = frame;
        data.frame = (n & 16) ? frame : frame + 1;
        data.list = (n % 5) ? &list : 0;
        unsigned original = data.frame;
        bool move = data.list && data.frame != frame;
        CResource& root = list.head;
        root.next = sibling.prev = &data;
        root.prev = data.next = &sibling;
        sibling.next = data.prev = &root;
        {
            CCountedPointer<CLipSyncSampleData> result = bank.GetLipSyncData(expectedIndex);
            assert(result.Get() == &sample && count.RefCount == 5);
        }
        assert(count.RefCount == 4 && slot.duration == 12.5f && slot.data == &data);
        assert(loads == unsigned(needLoad) && builds == unsigned(needBuild));
        assert(data.frame == (move ? frame : original));
        assert(root.next == (move ? &sibling : &data) && root.prev == (move ? &data : &sibling));
        assert(root.next->next == root.prev && root.prev->prev == root.next);
        assert(root.next->prev == &root && root.prev->next == &root);
    }
    puts("00a42fc0_TEST PASS 8192 index, load, build, touch, reference cases");
}
