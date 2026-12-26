#include <cstdio>
#include <cstdlib>
#include <new>
#include "../src/compiled/00/c4/CLandscapeBackgroundPatch_vectordeletingdestructor_00c45080.cpp"   // the row's own code

static int g_visits = 0, g_freed = 0, g_destroyed = 0;
static float g_volume = 0.0f;
static void* g_block = 0;
void operator delete(void* p) { if (p == g_block) ++g_freed; }                             // counts only; main frees the memory
void CAmbientVolumeVisitor::Visit(CUnprovenListItem_012b4190*) { ++g_visits; g_volume = Volume; }
CAmbientVolumeVisitor::~CAmbientVolumeVisitor() { ++g_destroyed; }                          // stands for 0x00C45070, which is in another file
typedef void* (__fastcall* DeletingDestructor)(CAmbientVolumeVisitor* object, int unused, unsigned int flags);   // the thiscall slot, called by hand to see its result

int main()
{
    int failed = 0;
    void* block = std::malloc(sizeof(CAmbientVolumeVisitor)); g_block = block;
    for (unsigned int flags = 0; flags < 4; ++flags) {                                      // only bit 0 frees
        g_freed = 0; g_destroyed = 0;
        CAmbientVolumeVisitor* visitor = new (block) CAmbientVolumeVisitor(0.5f);
        void** own = *reinterpret_cast<void***>(visitor);
        void* result = reinterpret_cast<DeletingDestructor>(own[1])(visitor, 0, flags);    // slot 1 of the class table
        void** left = *reinterpret_cast<void***>(visitor);
        if (result != block || left == own || g_destroyed != 1 || g_freed != (int)(flags & 1)) { std::printf("00c45080 FAIL flags %u\n", flags); failed = 1; }
    }
    g_freed = 0; g_destroyed = 0;
    CVtable_012b4150* base = new (block) CAmbientVolumeVisitor(0.5f);
    delete base;                                                                             // through the base's table
    if (g_freed != 1 || g_destroyed != 1 || g_visits != 0) { std::printf("00c45080 FAIL delete\n"); failed = 1; }
    std::free(block);
    if (failed) return 1;
    std::printf("CLandscapeBackgroundPatch_00c45080_TEST PASS\n");
    return 0;
}
