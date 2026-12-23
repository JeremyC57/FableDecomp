// Behaviour test for 0x00CD3C8B std::vector<CScreenFilterSThingByPass>::~vector(): the range [start, finish) goes to the range destructor 0x00CD3625, then the
// block is freed, unless there is none.
#include <cstdio>

struct SFilterThing { unsigned long words[4]; };                       // 16 bytes, the size of CScreenFilterSThingByPass

static int g_destroyCalls = 0, g_freeCalls = 0;
static void *g_first = 0, *g_last = 0, *g_freed = 0;

static void destroy_aux(SFilterThing* first, SFilterThing* last) { ++g_destroyCalls; g_first = first; g_last = last; }
static void free_block(void* block) { ++g_freeCalls; g_freed = block; }

struct CThingVector {
    SFilterThing *_M_start, *_M_finish, *_M_end_of_storage;
    CThingVector(SFilterThing* start, SFilterThing* finish) : _M_start(start), _M_finish(finish), _M_end_of_storage(finish) {}
    ~CThingVector()
    {
        destroy_aux(_M_start, _M_finish);
        if (_M_start != 0)
            free_block(_M_start);
    }
};

int main()
{
    static SFilterThing things[3];
    { CThingVector filled(things, things + 3); }
    if (g_destroyCalls != 1 || g_first != things || g_last != things + 3 || g_freeCalls != 1 || g_freed != things)
        return 1;
    { CThingVector empty(0, 0); }
    if (g_destroyCalls != 2 || g_first != 0 || g_last != 0 || g_freeCalls != 1)
        return 1;
    std::printf("AUTO_TINY_00cd3c8b_TEST PASS\n");
    return 0;
}
