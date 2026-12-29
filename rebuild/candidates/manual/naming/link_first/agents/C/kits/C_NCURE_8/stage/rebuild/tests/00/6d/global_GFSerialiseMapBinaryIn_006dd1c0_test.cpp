// Links the row's object: GFSerialiseMapBinaryIn<CHeroStatIncreaseData, EDamageAttribute>. The map is emptied (_M_erase, bound here), a count is read from the stream, then as
// many pairs of a key and a value; each goes to insert_unique (bound here) as a copy that is destroyed again. The value's TransferBinaryIn, the copy of the inner
// map and the read past the end of the chunk (CDataInputStream::ReadWithSrcChunkOverflow) are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
struct Tree;
struct Node { long Colour; Node *Up, *Left, *Right; long Key; };      // the value follows the key at +0x14
struct Tree { Node* Header; unsigned int Count; long Compare; };
static bool Empty(const Tree& t) { return t.Count == 0 && t.Header->Up == 0 && t.Header->Left == t.Header && t.Header->Right == t.Header; }
static Node* Header() { Node* h = (Node*)malloc(24); h->Colour = 0; h->Up = 0; h->Left = h->Right = h; return h; }
static void One(Tree& t)                                             // a tree <EHeroExperienceStatCategory, float> with a root and two leaves
{
    Node* n[3]; int i; for (i = 0; i < 3; ++i) { n[i] = (Node*)malloc(24); n[i]->Left = n[i]->Right = 0; n[i]->Key = i; }
    if (!t.Header) t.Header = Header(); t.Header->Up = n[1]; n[1]->Up = t.Header; n[1]->Left = n[0]; n[1]->Right = n[2]; n[0]->Up = n[2]->Up = n[1]; t.Header->Left = n[0]; t.Header->Right = n[2]; t.Count = 3;
}
extern "C" void __fastcall Row(void* stream, Tree* map);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=??$GFSerialiseMapBinaryIn@VCHeroStatIncreaseData@@W4EDamageAttribute@@U?$less@W4EDamageAttribute@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EDamageAttribute@@VCHeroStatIncreaseData@@U?$less@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@4@@std@@@Z")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@ReadPast@16")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@U?$less@W4EDamageAttribute@@@3@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@2@@Z=@Erase@12")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@?$CPersistTraits@VCHeroStatIncreaseData@@@@QAEXAAVCMemoryDataInputStream@@AAVCHeroStatIncreaseData@@@Z=@ValueIn@16")
#pragma comment(linker, "/alternatename:??0?$map@W4EHeroExperienceStatCategory@@MU?$less@W4EHeroExperienceStatCategory@@@std@@V?$allocator@U?$pair@$$CBW4EHeroExperienceStatCategory@@M@std@@@3@@std@@QAE@ABV01@@Z=@MapCopy@12")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@U?$less@W4EDamageAttribute@@@3@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@2@@Z=@InsertUnique@16")
static long g_stream[16];                                            // +4 position, +0xC source, +0x14 bytes left
static Tree* g_map; static Node* g_root; static int g_erased = 0, g_values = 0, g_inserts = 0, g_past = 0, g_copies = 0; static long g_keys[16], g_kept[16]; static const void* g_traits = 0; static const long* g_next;
static long g_value;
extern "C" void __fastcall ReadPast(void* self, int, void* to, long size) { CHECK(self == g_stream && size == 4); ++g_past; *(long*)to = *g_next++; }
extern "C" void __fastcall Erase(Tree* self, int, Node* root) { CHECK(self == g_map && root == g_root && self->Count == 2 && g_values == 0); ++g_erased; }
extern "C" void __fastcall ValueIn(Tree* self, int, void* stream, Tree* data)
{
    CHECK(stream == g_stream && IsBlock(data->Header, 24) && Empty(*data) && *(char*)&data->Header->Colour == 0); ++g_values;
    if (!g_traits) { g_traits = self; CHECK(IsBlock(self->Header, 24) && Empty(*self) && *(char*)&self->Header->Colour == 0); One(*self); }
    CHECK(self == g_traits); One(*data);
}
extern "C" Tree* __fastcall MapCopy(Tree* self, int, const Tree* other) { CHECK(other->Count == 3); ++g_copies; self->Header = 0; self->Count = 0; if (g_copies % 3) One(*self); else if (g_copies % 2) self->Header = Header(); return self; }
struct Result { Node* at; bool made; };
extern "C" Result* __fastcall InsertUnique(Tree* self, int, Result* result, const long* pair)
{ CHECK(self == g_map && ((const Tree*)(pair + 1))->Count == (g_copies % 3 ? 3 : 0)); g_keys[g_inserts++] = pair[0]; result->at = 0; result->made = true; return result; }
int main()
{
    static const long data[8] = { 5, 31, -4, 7, 7, 1000000 }; int c, i, before = Live(); Node header, root;
    for (c = 0; c < 9; ++c) {                                        // c < 7: c numbers lie in the chunk, the rest comes past its end; 7: no element; 8: the last position a read may reach
        long none[2] = { c == 7 ? 0 : -1, 0 }; const long* from = c < 7 ? data : none; int inside = c < 7 ? c : 1, n = c < 7 ? 5 : 0; long at = c == 8 ? 0x7FFFFFFB : 100; Tree t = { &header, 2, 9 };
        g_map = &t; g_root = &root; header.Up = &root; header.Left = header.Right = &root; if (c == 3) { t.Count = 0; header.Up = 0; header.Left = header.Right = &header; }
        for (i = 0; i < 16; ++i) g_stream[i] = 0x11110000 + i; g_stream[1] = at; g_stream[3] = (long)from; g_stream[5] = inside * 4 + (c & 1) * 2;
        g_next = from + inside; g_erased = g_values = g_inserts = g_past = g_copies = 0; g_traits = 0;
        Row(g_stream, &t);
        CHECK(g_erased == (c != 3) && Empty(t) && t.Header == &header && t.Compare == 9);
        if (inside > n + 1) inside = n + 1;
        CHECK(g_values == n && g_inserts == n && g_copies == n && g_past == n + 1 - inside); for (i = 0; i < n; ++i) CHECK(g_keys[i] == data[i + 1]);
        CHECK(g_stream[1] == at + inside * 4 && g_stream[3] == (long)(from + inside) && g_stream[5] == ((c < 7 ? c : 1) - inside) * 4 + (c & 1) * 2);
        CHECK(g_stream[0] == 0x11110000 && g_stream[2] == 0x11110002 && g_stream[4] == 0x11110004 && g_stream[6] == 0x11110006);
        CHECK(Live() == before && g_wrong == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006dd1c0_TEST PASS\n");
    return 0;
}
