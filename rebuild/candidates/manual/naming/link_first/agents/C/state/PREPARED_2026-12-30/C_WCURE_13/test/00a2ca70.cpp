// Links the row's object: std::vector<CPhysicsMeshInfo>::erase(first, last). The elements behind the range move down (two words and the counted mesh data, every object keeps one user per element; the table stays with its place), the
// ones left over at the end are ended through table entry 0 without deleting, `first` comes back.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Item { void* const* Table; long Refs; };                                        // CIVCountedPointeeBase: table, users
struct Info { void* const* Table; unsigned long A, B; Item* Data; }; struct Vector { Info *first, *last, *end; };
static int g_deleted = 0, g_ended = 0; static Info* g_next = 0; static Item g_items[8];
static void __fastcall WrongItem(Item*, int) { CHECK(!"table entry"); } static void __fastcall DeleteItem(Item* self, int) { CHECK(self->Refs == 0); ++g_deleted; }
static void* const g_itemTable[2] = { (void*)WrongItem, (void*)DeleteItem };
static void* __fastcall EndInfo(Info* self, int, unsigned int flags) { CHECK(self == g_next && flags == 0); ++g_next; ++g_ended; if (self->Data) { CHECK(self->Data->Refs > 0); if (--self->Data->Refs == 0) DeleteItem(self->Data, 0); } self->Data = 0; return self; }
static void* const g_infoTables[8][1] = { { (void*)EndInfo }, { (void*)EndInfo }, { (void*)EndInfo }, { (void*)EndInfo }, { (void*)EndInfo }, { (void*)EndInfo }, { (void*)EndInfo }, { (void*)EndInfo } };
extern "C" Info* __fastcall Row(Vector* self, int, Info* first, Info* last);
#pragma comment(linker, "/alternatename:@Row@16=?erase@?$vector@VCPhysicsMeshInfo@@V?$allocator@VCPhysicsMeshInfo@@@std@@@std@@QAEPAVCPhysicsMeshInfo@@PAV3@0@Z")
int main()
{
    int n, a, b, i, same;
    for (n = 0; n <= 7; ++n) for (a = 0; a <= n; ++a) for (b = a; b <= n; ++b) for (same = 0; same < 2; ++same) {      // same: neighbours share one object
        static Info room[9]; Vector v = { room, room + n, room + 8 }; std::memset(room, 0x5A, sizeof(room)); g_deleted = g_ended = 0;
        for (i = 0; i < 8; ++i) { g_items[i].Table = g_itemTable; g_items[i].Refs = 0; }
        for (i = 0; i < n; ++i) { Item* d = i == 2 ? 0 : &g_items[same ? i / 2 : i]; room[i].Table = g_infoTables[i]; room[i].A = 100 + i; room[i].B = 0x80000000 + i; room[i].Data = d; if (d) ++d->Refs; }
        g_next = room + n - (b - a); CHECK(Row(&v, 0, room + a, room + b) == room + a); CHECK(v.first == room && v.last == room + n - (b - a) && v.end == room + 8 && g_ended == b - a);
        long refs[8] = { 0, 0, 0, 0, 0, 0, 0, 0 }; int gone = 0;
        for (i = 0; i < n - (b - a); ++i) { int s = i < a ? i : i + b - a; Item* d = s == 2 ? 0 : &g_items[same ? s / 2 : s]; CHECK(room[i].Table == g_infoTables[i] && room[i].A == 100u + s && room[i].B == 0x80000000u + s && room[i].Data == d); if (d) ++refs[d - g_items]; }
        for (i = 0; i < 8; ++i) CHECK(g_items[i].Refs == refs[i]); for (i = 0; i < 8; ++i) { bool had = false; int k; for (k = 0; k < n; ++k) if (k != 2 && (same ? k / 2 : k) == i) had = true; if (had && refs[i] == 0) ++gone; } CHECK(g_deleted == gone);
        for (i = 0; i < (int)sizeof(Info); ++i) CHECK(((unsigned char*)(room + 8))[i] == 0x5A);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a2ca70_TEST PASS\n");
    return 0;
}
