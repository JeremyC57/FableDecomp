// Behaviour test for 0x00C36C70 CAmbientScene::Lookup(unsigned long): the cell offset of the grid object at +0x0C, linked with the row object.
#include <cstdio>
struct CSequenceItem; class C2DVector;
struct CAmbientScene { CSequenceItem* Lookup(unsigned long id); };            // the row
static void* g_this = 0; static unsigned long g_index = 0; static void* g_ret = 0;
class CRegionSnapshot { public: const C2DVector* GetCellOffset(unsigned long index) const; };
const C2DVector* CRegionSnapshot::GetCellOffset(unsigned long index) const { g_this = (void*)this; g_index = index; return (const C2DVector*)g_ret; }   // stub: 0x00C463C0

int main()
{
    int grid, item; void* scene[5] = { 0, 0, 0, &grid, 0 }; g_ret = &item;
    bool ok = (void*)((CAmbientScene*)scene)->Lookup(1234) == &item && g_this == &grid && g_index == 1234;
    std::printf(ok ? "PASS_00c36c70\n" : "00c36c70_TEST FAIL\n");
    return ok ? 0 : 1;
}
