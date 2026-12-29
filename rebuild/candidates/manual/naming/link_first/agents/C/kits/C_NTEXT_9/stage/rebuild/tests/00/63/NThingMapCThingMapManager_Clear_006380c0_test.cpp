// Links the row object: CThingMapManager::Clear deletes the maps through slot 0, empties the two lists and the set of longs, clears the counters.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
namespace NThingMap { class CThingMapManager { public: void Run() { Clear(); } protected: void Clear(); }; }
static int g_deleted, g_flags; static const void* g_last;
struct Map { virtual void* Destroy(unsigned int flags) { ++g_deleted; g_flags += flags; g_last = this; return this; } };
#define CHECK(x) if (!(x)) { printf("006380c0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Map maps[2];
    unsigned long infos[6] = { (unsigned long)&maps[0], 7, 0, 8, (unsigned long)&maps[1], 9 };
    unsigned long active[2] = { 1, 2 };
    unsigned long* header = (unsigned long*)malloc(24); unsigned long* node = (unsigned long*)malloc(24);
    memset(header, 0, 24); memset(node, 0, 24);
    header[1] = header[2] = header[3] = (unsigned long)node; node[1] = (unsigned long)header; node[4] = 5;
    unsigned long manager[15], before[15];
    for (int i = 0; i < 15; ++i) manager[i] = 0x100 + i;
    manager[2] = (unsigned long)infos; manager[3] = (unsigned long)(infos + 6);
    manager[5] = (unsigned long)active; manager[6] = (unsigned long)(active + 2);
    manager[8] = (unsigned long)header; manager[9] = 1;
    memcpy(before, manager, sizeof manager);
    ((NThingMap::CThingMapManager*)manager)->Run();
    CHECK(g_deleted == 2 && g_flags == 2 && g_last == &maps[1] && infos[0] == 0 && infos[4] == 0 && infos[1] == 7 && infos[3] == 8 && infos[5] == 9)
    CHECK(manager[3] == (unsigned long)infos && manager[6] == (unsigned long)active)
    CHECK(manager[9] == 0 && header[1] == 0 && header[2] == (unsigned long)header && header[3] == (unsigned long)header)
    CHECK(manager[11] == 0 && manager[12] == 0 && manager[13] == 0)
    before[3] = manager[3]; before[6] = manager[6]; before[9] = before[11] = before[12] = before[13] = 0;
    CHECK(memcmp(manager, before, sizeof manager) == 0)
    ((NThingMap::CThingMapManager*)manager)->Run();                           // everything is empty now
    CHECK(g_deleted == 2 && manager[3] == (unsigned long)infos && manager[9] == 0)
    header[2] = 0x222; header[3] = 0x333;                                     // a set with the count 0 is left alone
    ((NThingMap::CThingMapManager*)manager)->Run();
    CHECK(header[2] == 0x222 && header[3] == 0x333)
    printf("006380c0_TEST PASS\n");
    return 0;
}
