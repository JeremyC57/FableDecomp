#include <cstdio>
#include <cstdlib>
#include <new>
#include "../src/compiled/00/c4/CBase_CBase_00c45070.cpp"   // the row's own code

static int g_visits = 0, g_freed = 0;
static float g_volume = 0.0f;
static void* g_block = 0;
void operator delete(void* p) { if (p == g_block) ++g_freed; }                             // counts only; main frees the memory
void CAmbientVolumeVisitor::Visit(CUnprovenListItem_012b4190*) { ++g_visits; g_volume = Volume; }
// The file also holds CAmbientEmitter::UpdateVolume 0x00C44DC0. What that calls is defined here only for the link; main never runs it.
CAmbientVolumeVisitor::CAmbientVolumeVisitor(float volume) : Volume(volume) { }
float CAmbientCube::GetLevel() const { std::abort(); return 0.0f; }
float CAmbientEmitter::GetAdjustedVolume() { std::abort(); return 0.0f; }

int main()
{
    void* block = std::malloc(sizeof(CAmbientVolumeVisitor)); g_block = block;
    CAmbientVolumeVisitor* visitor = new (block) CAmbientVolumeVisitor(0.75f);
    void** own = *reinterpret_cast<void***>(visitor);
    CVtable_012b4150* base = visitor;
    base->Visit(0);
    bool ok = g_visits == 1 && g_volume == 0.75f;
    visitor->CAmbientVolumeVisitor::~CAmbientVolumeVisitor();
    void** left = *reinterpret_cast<void***>(visitor);                                      // the table that the destructor leaves behind is the base's
    ok = ok && left != own && left[0] != own[0] && left[1] != own[1];
    ok = ok && visitor->Volume == 0.75f && g_visits == 1 && g_freed == 0;                  // nothing else is touched, nothing is freed
    std::free(block);
    if (!ok) { std::printf("00c45070_TEST FAIL\n"); return 1; }
    std::printf("PASS_00c45070\n");
    return 0;
}
