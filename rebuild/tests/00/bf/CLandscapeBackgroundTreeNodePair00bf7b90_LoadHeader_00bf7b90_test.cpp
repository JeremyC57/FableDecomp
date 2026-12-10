// Behaviour test for CLandscapeBackgroundSubNodeSplitBranch::Load (0x00BF7B90), compiled from the row itself over the shared headers:
// LoadHeader runs on LeftBranch (+0x04) and then RightBranch (+0xEC), both times on the stream passed in (as its CDataInputStream base);
// GetBranch(0) / GetBranch(1) are those two nodes.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bf/CLandscapeBackgroundTreeNodePair00bf7b90_LoadHeader_00bf7b90.cpp"
#undef private
#undef protected

static CLandscapeBackgroundTreeNode* g_order[4];
static CDataInputStream* g_streams[4];
static int g_n;
void CLandscapeBackgroundTreeNode::LoadHeader(CDataInputStream& stream) { g_order[g_n] = this; g_streams[g_n] = &stream; ++g_n; }

static double g_branchStore[0x1D8 / 8], g_streamStore[64];
static int Fail(int k) { printf("00bf7b90_TEST FAIL %d\n", k); return 1; }

int main()
{
    CLandscapeBackgroundSubNodeSplitBranch* b = (CLandscapeBackgroundSubNodeSplitBranch*)g_branchStore;
    CMemoryDataInputStream* s = (CMemoryDataInputStream*)g_streamStore;
    if ((char*)&b->GetBranch(0) != (char*)b + 4 || (char*)&b->GetBranch(1) != (char*)b + 0xEC || &b->GetBranch(2) != &b->RightBranch) return Fail(1);
    b->Load(*s);
    if (g_n != 2 || g_order[0] != &b->LeftBranch || g_order[1] != &b->RightBranch) return Fail(2);
    if (g_streams[0] != static_cast<CDataInputStream*>(s) || g_streams[1] != static_cast<CDataInputStream*>(s)) return Fail(3);
    printf("00bf7b90_TEST PASS\n");
    return 0;
}
