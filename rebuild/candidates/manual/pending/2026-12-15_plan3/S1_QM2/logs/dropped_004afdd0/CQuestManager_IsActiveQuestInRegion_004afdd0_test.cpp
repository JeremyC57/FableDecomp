// Behaviour model of CQuestManager::IsActiveQuestInRegion(const CRegion&) const (row 0x004AFDD0): true when any active quest's region list
// holds the region (the inline CActiveQuest::ContainsRegion: std::find over the quest's vector<const CRegion*>), false otherwise, including
// for an empty quest list. Self-contained model of the shape (the row object is graded against retail; S1_QM2 ported it onto the header).
#include <cstdio>
#include <algorithm>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)
struct RegionModel { int id; };
struct ActiveQuestModel {
    const RegionModel* const* first; const RegionModel* const* last;   // the quest's region list
    bool ContainsRegion(const RegionModel& region) const { return std::find(first, last, &region) != last; }
};
static bool IsActiveQuestInRegionModel(const ActiveQuestModel* quests, int count, const RegionModel& region)
{
    for (int i = 0; i < count; ++i)
        if (quests[i].ContainsRegion(region))
            return true;
    return false;
}
int main()
{
    RegionModel r1 = { 1 }, r2 = { 2 }, r3 = { 3 }, r9 = { 9 };
    const RegionModel* a[3] = { &r1, &r2, &r3 };
    const RegionModel* b[1] = { &r9 };
    ActiveQuestModel q[2] = { { a, a + 3 }, { b, b + 1 } };
    CHECK(IsActiveQuestInRegionModel(q, 2, r2));
    CHECK(IsActiveQuestInRegionModel(q, 2, r9));
    RegionModel other = { 2 };
    CHECK(!IsActiveQuestInRegionModel(q, 2, other));      // the same id at another address is another region (pointer compare)
    q[1].last = b; CHECK(!IsActiveQuestInRegionModel(q, 2, r9));
    CHECK(!IsActiveQuestInRegionModel(q, 0, r1));
    if (fails == 0) std::printf("004afdd0_TEST PASS\n"); else std::printf("004afdd0_TEST FAIL\n");
    return fails;
}
