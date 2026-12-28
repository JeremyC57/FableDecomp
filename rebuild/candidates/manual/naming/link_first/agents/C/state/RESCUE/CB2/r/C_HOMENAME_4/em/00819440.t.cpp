// Behaviour test for 0x00819440, std::__copy of pairs of a number and a CSkeletalMorphs::CEntry (12 bytes). It links the row's object.
// Every range of six records is copied to every place outside of it, and down over itself as erase does it. The key, the name, the priority and the flag of each record
// arrive, no other record changes, and the end is returned.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Copy@20=??$__copy@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@PAU12@H@std@@YIPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z")

struct Record { unsigned long Key; long MorphName; short Priority; bool SupressesLowerMorphs; char Padding; };
extern "C" Record* __fastcall Copy(const Record* first, const Record* last, Record* result, const char* tag, int* distance);

static void Fill(Record* records, int count)
{
    std::memset(records, 0, count * sizeof(Record));
    for (int i = 0; i < count; ++i) { records[i].Key = 0x80000000ul + 7 * i; records[i].MorphName = -100 - i; records[i].Priority = (short)(1000 - 300 * i); records[i].SupressesLowerMorphs = i % 3 == 0; }
}
static bool Same(const Record& a, const Record& b) { return a.Key == b.Key && a.MorphName == b.MorphName && a.Priority == b.Priority && a.SupressesLowerMorphs == b.SupressesLowerMorphs; }
int main()
{
    if (sizeof(Record) != 12) return 3;
    for (int first = 0; first <= 6; ++first) for (int last = first; last <= 6; ++last) for (int to = 0; to <= 12; ++to) {
        int count = last - first; if ((to > first && to < last) || to + count > 12) continue;
        Record records[12], want[12], before[12]; char tag = 0;
        Fill(records, 12); Fill(want, 12); Fill(before, 12);
        for (int i = 0; i < count; ++i) want[to + i] = before[first + i];
        if (Copy(records + first, records + last, records + to, &tag, 0) != records + to + count) { std::printf("00819440_TEST FAIL line %d\n", __LINE__); return 1; }
        for (int i = 0; i < 12; ++i) if (!Same(records[i], want[i])) { std::printf("00819440_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00819440_TEST PASS\n");
    return 0;
}
