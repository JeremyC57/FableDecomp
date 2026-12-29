// Behaviour test for 0x009C7EB0 NGameText::CGroupEntry::UnloadResource(), linked with the row's object (the test only declares the function): unless the read of
// the group's data is still running, the owner lets go of the group; the last reference releases it by its virtual function. The answer is always true.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
static bool g_finished; static int g_asked, g_released; static void* g_self;
class CBankFileAsyncData { public: long Data[4]; bool IsFinished() const; };
bool CBankFileAsyncData::IsFinished() const { ++g_asked; g_self = (void*)this; return g_finished; }                  // 0x009D54E0
struct Group { void** Vtable; long RefCount; };
static void __fastcall Release(void* self) { ++g_released; g_self = self; }
static void* g_vtable[2] = { 0, (void*)Release };
struct Owner { Group* PGroup; long Next; };
namespace NGameText { class CGroupEntry { public: unsigned char Data[0x24]; CBankFileAsyncData* PFileData; long Count; Owner* POwner; virtual bool UnloadResource(); }; }
static union { double Align; unsigned char Raw[0x34]; } g_entry; static Group g_group; static Owner g_owner; static CBankFileAsyncData g_file;
static bool Run(CBankFileAsyncData* file, bool finished, long count, bool group)
{
    memset(g_entry.Raw, 0x5A, sizeof(g_entry.Raw)); *(CBankFileAsyncData**)(g_entry.Raw + 0x28) = file; *(Owner**)(g_entry.Raw + 0x30) = &g_owner;
    g_group.Vtable = g_vtable; g_group.RefCount = count; g_owner.PGroup = group ? &g_group : 0; g_owner.Next = 0x77; g_finished = finished; g_asked = g_released = 0; g_self = 0;
    unsigned char before[0x34]; memcpy(before, g_entry.Raw, 0x34);
    bool answer = ((NGameText::CGroupEntry*)g_entry.Raw)->NGameText::CGroupEntry::UnloadResource();
    return answer && memcmp(before, g_entry.Raw, 0x34) == 0 && g_owner.Next == 0x77;
}
int main()
{
    CHECK(sizeof(NGameText::CGroupEntry) == 0x34);
    CHECK(Run(&g_file, false, 1, true) && g_owner.PGroup == &g_group && g_group.RefCount == 1 && g_released == 0 && g_asked == 1 && g_self == &g_file);   // still reading
    CHECK(Run(&g_file, true, 1, true) && g_owner.PGroup == 0 && g_group.RefCount == 0 && g_released == 1 && g_asked == 1 && g_self == &g_group);
    CHECK(Run(&g_file, true, 3, true) && g_owner.PGroup == 0 && g_group.RefCount == 2 && g_released == 0);
    CHECK(Run(0, false, 2, true) && g_owner.PGroup == 0 && g_group.RefCount == 1 && g_released == 0 && g_asked == 0);                                    // no read at all
    CHECK(Run(&g_file, true, 1, false) && g_owner.PGroup == 0 && g_group.RefCount == 1 && g_released == 0);                                             // no group
    printf("009c7eb0_TEST PASS\n");
    return 0;
}
