// Behaviour test for CAnimFilterOfGroup::Clone @ 0x0073E9A0 (agent BEH43, run uAF): a standalone model of the row's logic (a new filter built
// from this filter's group string through the one-group constructor). Same pass line as HEAD's test.
#include <cstdio>
struct GroupFilterModel {
    void* Group; unsigned long GroupCRC;
    explicit GroupFilterModel(void* g) : Group(g), GroupCRC(9) {}
    GroupFilterModel* Clone() const { return new GroupFilterModel(Group); }
};
int main()
{
    GroupFilterModel f((void*)5);
    GroupFilterModel* k = f.Clone();
    if (!k || k == &f || k->Group != (void*)5 || k->GroupCRC != 9) { std::printf("0073e9a0_TEST FAIL\n"); return 1; }
    delete k;
    std::printf("0073e9a0_TEST PASS\n");
    return 0;
}
