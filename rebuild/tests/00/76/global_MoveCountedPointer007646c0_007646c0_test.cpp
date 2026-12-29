// Behaviour test for 0x007646C0 std::__copy over CCountedPointer<NShape::CShape>, linked with the row's object (the test only declares the function).
// Each assignment releases the old block (count down, at zero the block's delete function, then the block itself) and takes the source's object and
// block with one more reference; equal blocks are left alone, the object pointer too. The end of the destination comes back.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[256];
static void Log(char what, int index) { int n = (int)strlen(g_log); if (n < 250) { g_log[n] = what; g_log[n + 1] = (char)('0' + index); g_log[n + 2] = 0; } }
namespace NShape { class CShape; }
class CCPPointerInfo { public: unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; };
namespace std {
struct random_access_iterator_tag { };
template <class In, class Out, class Distance> Out __fastcall __copy(In first, In last, Out result, const random_access_iterator_tag&, Distance*);
}
typedef CCountedPointer<NShape::CShape> Pointer;
static CCPPointerInfo g_info[6]; static char g_shape[8];
static void __fastcall DeleteShape(void* data) { Log('D', (int)((char*)data - g_shape)); }
void __cdecl operator delete(void* p) { Log('F', (int)((CCPPointerInfo*)p - g_info)); }       // nothing is released, so nothing freed is ever read
static void Reset() { g_log[0] = 0; for (int i = 0; i < 6; ++i) { g_info[i].RefCount = 10; g_info[i].DeleteFunc = DeleteShape; g_info[i].Data = g_shape + i; } }
static NShape::CShape* Shape(int i) { return (NShape::CShape*)(g_shape + i); }
static Pointer* Copy(Pointer* first, Pointer* last, Pointer* dest)
{
    return std::__copy<Pointer*, Pointer*, int>(first, last, dest, std::random_access_iterator_tag(), (int*)0);
}
int main()
{
    Pointer from[6], to[6]; int i;
    Reset(); memset(to, 0, sizeof(to));
    from[0].Data = Shape(0); from[0].Info = &g_info[0];      // over a block with more users
    to[0].Data = Shape(1);   to[0].Info = &g_info[1];
    from[1].Data = Shape(2); from[1].Info = &g_info[2];      // over the last user of a block
    to[1].Data = Shape(3);   to[1].Info = &g_info[3]; g_info[3].RefCount = 1;
    from[2].Data = Shape(4); from[2].Info = &g_info[4];      // the same block: nothing happens, the object pointer stays
    to[2].Data = Shape(5);   to[2].Info = &g_info[4];
    from[3].Data = 0;        from[3].Info = 0;               // null over the last user
    to[3].Data = Shape(5);   to[3].Info = &g_info[5]; g_info[5].RefCount = 1;
    from[4].Data = Shape(0); from[4].Info = &g_info[0];      // over null
    from[5].Data = Shape(6); from[5].Info = 0;               // both blocks null: the object pointer stays
    to[5].Data = Shape(7);   to[5].Info = 0;
    CHECK(Copy(from, from + 6, to) == to + 6);
    CHECK(strcmp(g_log, "D3F3D5F5") == 0);
    CHECK(to[0].Data == Shape(0) && to[0].Info == &g_info[0] && g_info[0].RefCount == 12 && g_info[1].RefCount == 9);
    CHECK(to[1].Data == Shape(2) && to[1].Info == &g_info[2] && g_info[2].RefCount == 11);
    CHECK(to[2].Data == Shape(5) && to[2].Info == &g_info[4] && g_info[4].RefCount == 10);
    CHECK(to[3].Data == 0 && to[3].Info == 0);
    CHECK(to[4].Data == Shape(0) && to[4].Info == &g_info[0]);
    CHECK(to[5].Data == Shape(7) && to[5].Info == 0);
    CHECK(from[0].Data == Shape(0) && from[0].Info == &g_info[0] && from[2].Info == &g_info[4]);
    // the use in an erase: four pointers move down by one inside one array
    Reset();
    for (i = 0; i < 5; ++i) { from[i].Data = Shape(i); from[i].Info = &g_info[i]; g_info[i].RefCount = 1; }
    CHECK(Copy(from + 1, from + 5, from) == from + 4);
    CHECK(strcmp(g_log, "D0F0") == 0);
    for (i = 0; i < 4; ++i) CHECK(from[i].Data == Shape(i + 1) && from[i].Info == &g_info[i + 1]);
    CHECK(from[4].Info == &g_info[4] && g_info[1].RefCount == 1 && g_info[2].RefCount == 1 && g_info[3].RefCount == 1 && g_info[4].RefCount == 2);
    // empty and reversed ranges
    Reset();
    CHECK(Copy(from, from, to) == to && Copy(from + 2, from, to) == to);
    CHECK(g_log[0] == 0 && to[0].Info == &g_info[0] && g_info[1].RefCount == 10);
    printf("007646c0_TEST PASS\n");
    return 0;
}
