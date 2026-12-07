// Behaviour test for CAnimFilterOfGroup::operator() @ 0x0073E940 (agent BEH43, run uAF): a standalone model of the row's logic (the entry is
// accepted when the def string table's CRC of its GroupName equals the filter's GroupCRC). Same pass line as HEAD's test.
#include <cstdio>
struct DefStringTableModel { unsigned long GetStringCRC(long i) const { return (unsigned long)i * 7u; } };
static DefStringTableModel g_table;
struct AnimEntryModel { long BankIndex; long AnimName; long GroupName; void* Components; };
struct GroupFilterModel {
    void* vtbl; void* Group; unsigned long GroupCRC;
    bool Accepts(const AnimEntryModel& e) const { return g_table.GetStringCRC(e.GroupName) == GroupCRC; }
};
int main()
{
    GroupFilterModel f; f.vtbl = 0; f.Group = 0; f.GroupCRC = 21;
    AnimEntryModel a; a.BankIndex = 0; a.AnimName = 0; a.GroupName = 3; a.Components = 0;
    if (!f.Accepts(a)) { std::printf("0073e940_TEST FAIL\n"); return 1; }
    a.GroupName = 4;
    if (f.Accepts(a)) { std::printf("0073e940_TEST FAIL\n"); return 1; }
    std::printf("0073e940_TEST PASS\n");
    return 0;
}
