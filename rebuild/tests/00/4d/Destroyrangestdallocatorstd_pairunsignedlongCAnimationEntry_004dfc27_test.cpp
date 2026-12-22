// Behaviour test for 0x004DFC27 std::__destroy_aux<CCountedPointer<CTCLightningNode::CLightningBranch>*>: every 8-byte counted pointer of [first, last) is destroyed once, in order.
// A model of the function: the element's destructor (retail calls ReleaseData 0x004D799A) is the counting stub below.
#include <cstdio>

static int g_destroyed = 0;
static void* g_order[8];

struct SBranchPointer {                                                // CCountedPointer: Data +0x00, Info +0x04
    void* Data;
    void* Info;
    ~SBranchPointer() { g_order[g_destroyed++ & 7] = this; }
};

static void DestroyRange(SBranchPointer* first, SBranchPointer* last)
{
    for (; first != last; ++first)
        first->~SBranchPointer();
}

int main()
{
    static unsigned long storage[5][2];                                // five 8-byte elements
    SBranchPointer* branches = (SBranchPointer*)storage;
    bool ok = sizeof(SBranchPointer) == 8;

    DestroyRange(branches, branches + 5);
    ok = ok && g_destroyed == 5;
    for (int i = 0; i < 5; ++i)
        ok = ok && g_order[i] == &branches[i];

    g_destroyed = 0;                                                   // an empty range destroys nothing
    DestroyRange(branches + 2, branches + 2);
    ok = ok && g_destroyed == 0;

    if (ok) std::printf("DESTROY_RANGE_OK destroyed=5 empty=0\n");
    else std::printf("FAIL d=%d\n", g_destroyed);
    return ok ? 0 : 1;
}
