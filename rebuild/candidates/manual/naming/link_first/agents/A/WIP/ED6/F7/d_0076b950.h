// ---- the row's own object: what it does with a pointer that is already the right one ---------------------------------------------------------
// _M_fill_insert assigns CDefPointer<const CThingBaseDef> in fill 0x007691A0 and __copy_backward 0x00769210. In Fable.exe an assignment of the same
// object does nothing. One that gives the old reference back first would delete an object whose only reference this is. The test calls both functions
// of the row's object, and then the row's own function with every length, place and number, and without room: then it must hand all on to _M_insert_overflow 0x005B3275.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
namespace row_object {
struct Def { void** VTable; long RefCount; int Deleted; };
static void __fastcall DefDelete(Def* self) { ++self->Deleted; }
static void* g_table[2] = { 0, (void*)&DefDelete };
static bool Wrong(const char* what, int number) { printf("row object: %s (case %d)\n", what, number); return false; }
}
extern "C" void __fastcall RowFill(row_object::Def** first, row_object::Def** last, row_object::Def* const* value);
extern "C" row_object::Def** __fastcall RowCopyBackward(row_object::Def** first, row_object::Def** last, row_object::Def** result, const void* tag, int* distance);
extern "C" void __fastcall RowFillInsert(row_object::Def*** self, int, row_object::Def** place, unsigned int number, row_object::Def* const* value);
namespace row_object { static int g_overflows, g_overflow_end; static unsigned int g_overflow_number; static const void* g_overflow[3]; }
extern "C" void __fastcall RowInsertOverflow(void* self, int, void* place, const void* value, const void*, unsigned int number, bool at_end)   // 0x005B3275
{
    using namespace row_object;
    ++g_overflows; g_overflow[0] = self; g_overflow[1] = place; g_overflow[2] = value; g_overflow_number = number; g_overflow_end = at_end;
}
#pragma comment(linker, "/alternatename:@RowFill@12=??$fill@PAV?$CDefPointer@$$CBVCThingBaseDef@@@@V1@@std@@YIXPAV?$CDefPointer@$$CBVCThingBaseDef@@@@0ABV1@@Z")
#pragma comment(linker, "/alternatename:@RowCopyBackward@20=??$__copy_backward@PAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV1@H@std@@YIPAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z")
#pragma comment(linker, "/alternatename:@RowFillInsert@20=?_M_fill_insert@?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@QAEXPAV?$CDefPointer@$$CBVCThingBaseDef@@@@IABV3@@Z")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@IAEXPAV?$CDefPointer@$$CBVCThingBaseDef@@@@ABV3@ABU__false_type@2@I_N@Z=@RowInsertOverflow@28")
namespace row_object {
static bool RowIsRight()
{
    int i, k;
    for (i = 0; i < 27; ++i) {                                       // old pointer, new pointer: none, a, b; i / 9: references that stay elsewhere
        Def d[3]; for (k = 0; k < 3; ++k) { d[k].VTable = g_table; d[k].RefCount = i / 9 + 1; d[k].Deleted = 0; }
        int from = i % 3, to = i / 3 % 3; Def* old = from ? &d[from] : 0; Def* value = to ? &d[to] : 0;
        bool same = old == value; long rest = i / 9;
        Def* place[3] = { &d[0], old, &d[0] };
        for (int way = 0; way < 2; ++way) {
            place[1] = old; for (k = 0; k < 3; ++k) { d[k].RefCount = rest + 1; d[k].Deleted = 0; }
            if (way == 0) RowFill(place + 1, place + 2, &value);
            else { Def* source[1] = { value }; if (RowCopyBackward(source, source + 1, place + 2, 0, 0) != place + 1) return Wrong("the copy returns another place", i); }
            if (place[0] != &d[0] || place[2] != &d[0] || place[1] != value || d[0].RefCount != rest + 1 || d[0].Deleted) return Wrong(way ? "the copy wrote the wrong places" : "the filling wrote the wrong places", i);
            if (old && (d[from].RefCount != rest + (same ? 1 : 0) || d[from].Deleted != (!same && rest == 0))) return Wrong(way ? "copy: the old object" : "filling: the old object", i);
            if (value && !same && (d[to].RefCount != rest + 2 || d[to].Deleted)) return Wrong(way ? "copy: the new object" : "filling: the new object", i);
        }
    }
    for (int length = 0; length <= 6; ++length) for (int at = 0; at <= length; ++at) for (int number = 0; number <= 5; ++number) for (int inside = 0; inside < 2; ++inside) for (int missing = 0; missing <= number && missing < 2; ++missing) {   // missing: one place too few
        enum { KINDS = 3, ROOM = 12 };
        Def d[KINDS]; Def* room[ROOM + 2]; Def* wanted[ROOM]; Def** list[4]; int wants[KINDS] = { 0, 0, 0 }, all = length + number, code = length * 1000 + at * 100 + number * 10 + inside;
        for (k = 0; k < KINDS; ++k) { d[k].VTable = g_table; d[k].RefCount = 1; d[k].Deleted = 0; }
        for (k = 0; k < ROOM + 2; ++k) room[k] = (Def*)0xCDCDCDCD;
        for (k = 0; k < length; ++k) { room[1 + k] = k % 4 == 3 ? 0 : &d[k % 4]; if (room[1 + k]) ++room[1 + k]->RefCount; }
        Def* outside = &d[1]; Def** value = inside && at < length ? &room[1 + at] : &outside; Def* v = *value;
        for (k = 0; k < all; ++k) { wanted[k] = k < at ? room[1 + k] : k < at + number ? v : room[1 + k - number]; if (wanted[k]) ++wants[wanted[k] - d]; }
        list[0] = room + 1; list[1] = room + 1 + length; list[2] = missing ? room + all : all % 2 ? room + 1 + all : room + 1 + ROOM; list[3] = 0; Def** end = list[2]; g_overflows = 0;
        RowFillInsert(list, 0, room + 1 + at, number, value);
        if (missing) {
            if (g_overflows != 1 || g_overflow[0] != list || g_overflow[1] != room + 1 + at || g_overflow[2] != value || g_overflow_number != (unsigned int)number || g_overflow_end) return Wrong("no room: the call of _M_insert_overflow", code);
            if (list[0] != room + 1 || list[1] != room + 1 + length || list[2] != end) return Wrong("no room: the list was changed", code);
            continue;
        }
        if (g_overflows) return Wrong("new memory although there was room", code);
        if (list[0] != room + 1 || list[1] != room + 1 + all || list[2] != end) return Wrong("the three pointers of the list", code);
        for (k = 0; k < all; ++k) if (room[1 + k] != wanted[k]) return Wrong("the wrong pointer in the list", code);
        for (k = all; k < ROOM + 1; ++k) if (room[1 + k] != (Def*)0xCDCDCDCD) return Wrong("written behind the list", code);
        if (room[0] != (Def*)0xCDCDCDCD) return Wrong("written before the list", code);
        for (k = 0; k < KINDS; ++k) if (d[k].RefCount != 1 + wants[k] || d[k].Deleted) return Wrong("the number of references", code);
    }
    return true;
}
}
