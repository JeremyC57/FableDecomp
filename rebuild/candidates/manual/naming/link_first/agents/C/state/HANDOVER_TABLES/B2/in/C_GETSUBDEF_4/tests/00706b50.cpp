// Behaviour test for 0x00706B50: CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierListWithCoversBodyAreaFlags -- the worn things of one kind that cover one of the given body areas
// Lists with nothing, one and seven things of the three kinds; things that are not defined, that are no clothing, that cover one area, several and none; definitions that others still hold and definitions that only the function holds.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// Memory of the function: every block once, with its size; the C library's own calls get other memory.
struct Block { char* At; unsigned Size; bool Live; }; static Block g_blocks[64]; static int g_block; static char g_room[4096], g_library[60000]; static bool g_inside;
extern "C" void* __cdecl malloc(size_t size) { static unsigned at; if (!g_inside) { void* p = g_library + at; at += (size + 15) & ~15u; return at < sizeof g_library ? p : 0; } Block& b = g_blocks[g_block]; b.At = g_room + 64 * g_block++; b.Size = size; b.Live = true; CHECK(size <= 64 && g_block < 64); memset(b.At, 0x5A, 64); return b.At; }
extern "C" void __cdecl free(void* p) { if (!g_inside || !p) return; int k = (int)((char*)p - g_room) / 64; CHECK(k >= 0 && k < g_block && g_blocks[k].At == p && g_blocks[k].Live); g_blocks[k].Live = false; }
static int Live() { int n = 0; for (int i = 0; i < g_block; ++i) n += g_blocks[i].Live; return n; }
static char FillStack() { char room[1024]; memset(room, 0x5A, sizeof room); return room[512]; }        // the function starts on a stack full of 0x5A: a start value that is lost shows
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }

struct Node { Node* Next; Node* Prev; long Value; }; struct Entry { long DefIndex; bool Rendered; char Rest[3]; }; struct Entries { Entry* First; Entry* Last; Entry* End; };
struct Def { void** Table; long References; char Rest[0x60]; };
extern "C" Node** __fastcall Function(void* self, void* edx, Node** result, long flags, long type);
#pragma comment(linker, "/alternatename:@Function@20=?GetAppearanceModifierListWithCoversBodyAreaFlags@CTCHeroAttachableAppearanceModifiers@@QBE?AV?$list@JV?$allocator@J@std@@@std@@JW4EHeroAttachableAppearanceModifierType@@@Z")
static Def g_thing[8], g_part[8]; static int g_ended[2][8], g_strings; static void* g_table[32]; static char g_hero[0x60]; static void* g_manager[2];
static const long g_flags[8] = { 0, 1, 2, 4, 0x41000006, 0, 0x7FFFFFFF, 0 };                             // what thing i covers; 5 has no part of that kind, 7 has no definition
extern "C" void* __fastcall Manager(void* self) { CHECK(self == g_hero); return g_manager; }
extern "C" Def** __fastcall GetThing(void* manager, void*, Def** result, long index) { CHECK(manager == g_manager && index > 0 && index < 8); *result = index == 7 ? 0 : &g_thing[index]; if (*result) ++(*result)->References; return result; }
extern "C" Def** __fastcall GetPart(void* manager, void*, Def** result, long index) { CHECK(manager == g_manager && index > 100 && index < 108); *result = &g_part[index - 100]; ++(*result)->References; return result; }
static void __fastcall End(Def* d) { CHECK(d->References == 0); int part = d >= g_part && d < g_part + 8; ++g_ended[part][part ? d - g_part : d - g_thing]; }
static long* __fastcall GetInfo(Def* d, void*, const char** name) { static long info[8]; int k = d - g_thing; CHECK(k > 0 && k < 7 && !strcmp(*name, "CAppearanceModifierDef")); info[k] = 100 + k; return k == 5 ? 0 : &info[k]; }
extern "C" void* __fastcall MakeText(const char** self, void*, const char* text, long length) { CHECK(length == -1); *self = text; ++g_strings; return self; }
extern "C" void __fastcall DropText(const char** self) { CHECK(!strcmp(*self, "CAppearanceModifierDef")); --g_strings; }
static void InsertRange(Node** self, Node* at, Node* first, Node* last)
{
    CHECK(at == *self && at->Next == at && at->Prev == at);                                                   // the new list has only its head
    for (; first != last; first = first->Next) { Node* n = (Node*)malloc(sizeof(Node)); n->Value = first->Value; n->Next = at; n->Prev = at->Prev; at->Prev->Next = n; at->Prev = n; }
}
// the linker's /alternatename does not take the name of this function: the test defines it, as the template of that name
namespace std {
struct __false_type {}; template<class T> struct _Nonconst_traits; template<class T> struct _Const_traits; template<class T, class Traits> struct _List_iterator { Node* At; }; template<class T> class allocator {};
template<class T, class A> class list { public: template<class I> void _M_insert_dispatch(_List_iterator<T, _Nonconst_traits<T> > at, I first, I last, const __false_type&) { InsertRange((Node**)this, at.At, first.At, last.At); } };
}
template void std::list<long, std::allocator<long> >::_M_insert_dispatch(std::_List_iterator<long, std::_Nonconst_traits<long> >, std::_List_iterator<long, std::_Const_traits<long> >, std::_List_iterator<long, std::_Const_traits<long> >, const std::__false_type&);
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Manager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetThing@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPart@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
static void One(int count, long flags, long type, long held)
{
    static Entry worn[3][8]; static Entries kinds[3]; static const long order[7] = { 3, 0, 4, 7, 1, 5, 4 }; int i;
    for (i = 0; i < 32; ++i) g_table[i] = (void*)Wrong; g_table[1] = (void*)End; g_table[14] = (void*)GetInfo; memset(g_ended, 0, sizeof g_ended); memset(g_hero, 0x5A, sizeof g_hero); g_block = 0;
    for (i = 0; i < 8; ++i) { g_thing[i].Table = g_part[i].Table = g_table; g_thing[i].References = g_part[i].References = held; At<void*>(&g_thing[i], 0x1C) = g_manager; At<long>(&g_part[i], 0x40) = g_flags[i]; At<long>(&g_part[i], 0x44) = ~g_flags[i]; }
    for (int k = 0; k < 3; ++k) { int n = k == type ? count : 2; for (i = 0; i < 8; ++i) { worn[k][i].DefIndex = k == type ? order[i % 7] : 6; worn[k][i].Rendered = i & 1; } kinds[k].First = worn[k]; kinds[k].Last = worn[k] + n; kinds[k].End = worn[k] + 8; }
    At<Entries*>(g_hero, 0x30) = kinds; At<Entries*>(g_hero, 0x34) = At<Entries*>(g_hero, 0x38) = kinds + 3; Node* result = (Node*)0x77;

    FillStack(); g_inside = true; Node** back = Function(g_hero, 0, &result, flags, type); g_inside = false;

    CHECK(back == &result && g_strings == 0); int left = 1, ends[2][8]; memset(ends, 0, sizeof ends); Node* n = result->Next; Node* before = result;                     // what must have happened
    for (i = 0; i < count; ++i) { long k = order[i]; if (k == 0 || k == 7) continue; ends[0][k] += !held; if (k == 5) continue; ends[1][k] += !held; if (!(g_flags[k] & flags)) continue; CHECK(n != result && n->Value == k && n->Prev == before); before = n; n = n->Next; ++left; }
    CHECK(n == result && result->Prev == before); CHECK(!memcmp(ends, g_ended, sizeof ends)); CHECK(Live() == left); for (i = 0; i < g_block; ++i) CHECK(g_blocks[i].Size == 12);
    for (i = 0; i < 8; ++i) CHECK(g_thing[i].References == held && g_part[i].References == held);
}
int main()
{
    static const long flags[] = { 0, 1, 2, 4, 6, 8, 0x40000000, 0x7FFFFFFF, 0x01000000 };
    for (int count = 0; count < 8; ++count) for (int f = 0; f < 9; ++f) for (int type = 0; type < 3; ++type) for (int held = 0; held < 7; held += 3) One(count, flags[f], type, held);
    printf(g_fails ? "00706b50_TEST FAIL\n" : "00706b50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
