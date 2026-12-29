// Behaviour test for 0x006962C0, std::__copy for CCountedPointer<NCreatureAction::CActionEventBase>. It links the row's object.
// Each element takes the object and the count block of its source and counts it; the old block of the destination is let go before that (its delete function gets the object, then the
//   block is deleted, when no user is left). Elements that share the block already are left alone. The end of the destination is returned; an empty or a backward range copies nothing.
#include <cstdio>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@20=??$__copy@PAV?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z")

struct Block { unsigned long Count; void (__fastcall* Delete)(void*); void* Data; };
struct Pointer { void* Data; Block* Info; };
extern "C" Pointer* __fastcall Run(Pointer* first, Pointer* last, Pointer* result, const void* tag, int* distance);

static char g_log[64]; static int g_length;
static void Note(char what, int which) { if (g_length < 60) { g_log[g_length++] = what; g_log[g_length++] = char('0' + which); g_log[g_length] = 0; } }
static int g_objects[8]; static Block g_blocks[8];
static void __fastcall DeleteObject(void* object) { Note('o', int((int*)object - g_objects)); }
void operator delete(void* block) { Note('b', int((Block*)block - g_blocks)); }
static void Reset() { g_length = 0; g_log[0] = 0; for (int i = 0; i < 8; ++i) { g_blocks[i].Count = 1; g_blocks[i].Delete = DeleteObject; g_blocks[i].Data = g_objects + i; } }
static Pointer Make(int i) { Pointer p; p.Data = g_objects + i; p.Info = g_blocks + i; return p; }
static const Pointer Null = { 0, 0 };
#define CHECK(x) if (!(x)) { std::printf("006962c0_TEST FAIL line %d, log %s\n", __LINE__, g_log); return 1; }

int main()
{
    // a destination with two last users, one that others use too, an empty one
    Reset();
    Pointer from[5] = { Make(0), Make(1), Make(2), Null, Make(3) }, to[5] = { Make(4), Make(5), Null, Make(6), Make(3) };
    g_blocks[5].Count = 3; to[4].Data = 0;                    // element 4: same block on both sides
    CHECK(Run(from, from + 5, to, 0, 0) == to + 5);
    CHECK(!std::strcmp(g_log, "o4b4o6b6"));
    CHECK(to[0].Data == g_objects && to[0].Info == g_blocks && g_blocks[0].Count == 2);
    CHECK(to[1].Data == g_objects + 1 && to[1].Info == g_blocks + 1 && g_blocks[1].Count == 2 && g_blocks[5].Count == 2);
    CHECK(to[2].Data == g_objects + 2 && to[2].Info == g_blocks + 2 && g_blocks[2].Count == 2);
    CHECK(to[3].Data == 0 && to[3].Info == 0);
    CHECK(to[4].Data == 0 && to[4].Info == g_blocks + 3 && g_blocks[3].Count == 1);
    CHECK(from[0].Info == g_blocks && from[4].Info == g_blocks + 3);

    // the use in a vector's erase: the elements move down by one
    Reset();
    Pointer row[4] = { Make(0), Make(1), Make(2), Make(3) };
    CHECK(Run(row + 1, row + 4, row, 0, 0) == row + 3);
    CHECK(!std::strcmp(g_log, "o0b0") && row[0].Info == g_blocks + 1 && row[1].Info == g_blocks + 2 && row[2].Info == g_blocks + 3 && row[3].Info == g_blocks + 3);
    CHECK(g_blocks[1].Count == 1 && g_blocks[2].Count == 1 && g_blocks[3].Count == 2);

    // nothing to copy
    Reset();
    Pointer one[2] = { Make(0), Make(1) }, other[2] = { Make(2), Make(3) };
    CHECK(Run(one, one, other, 0, 0) == other && Run(one + 1, one, other, 0, 0) == other);
    CHECK(!g_length && other[0].Info == g_blocks + 2 && g_blocks[0].Count == 1 && g_blocks[1].Count == 1);
    std::printf("006962c0_TEST PASS\n");
    return 0;
}
