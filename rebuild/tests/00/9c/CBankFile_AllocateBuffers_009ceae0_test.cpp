// Links the row's object: CBankFile::AllocateBuffers(size). The size is kept; every table gives up its block, then the records get size zero entries, and by the open flags 8, 16 and 32 the symbols, the check sums and the update pointers do too;
// both maps of names become empty. The other units' DeallocateMemory, resize and _M_erase are bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Array { char *first, *last, *end; }; struct Node { long Color; Node *Parent, *Left, *Right; }; struct Tree { Node* Header; unsigned long Count; };
static unsigned char g_mem[0xE0], g_want[0xE0]; static unsigned char* const g_self = g_mem + 8; static char g_log[16]; static int g_logs = 0; static unsigned long g_size = 0; static Node g_root[2];
static void Log(char c) { if (g_logs < 15) g_log[g_logs++] = c; g_log[g_logs] = 0; }
extern "C" void __fastcall RecordsGone(void* self, int) { CHECK(self == g_self + 0x20 && *(unsigned long*)(g_self + 4) == g_size); Log('R'); }
extern "C" void __fastcall RecordsSize(void* self, int, unsigned long n, const unsigned char* value) { int i; CHECK(self == g_self + 0x20 && n == g_size); for (i = 0; i < 10; ++i) CHECK(value[i] == 0); Log('r'); }
extern "C" void __fastcall SymbolsGone(void* self, int) { CHECK(self == g_self + 8); Log('S'); }
extern "C" void __fastcall SymbolsSize(void* self, int, unsigned long n) { CHECK(self == g_self + 8 && n == g_size); Log('s'); }
extern "C" void __fastcall LongsSize(Array* self, int, unsigned long n, const long* value) { CHECK((void*)self == g_self + 0x14 && n == g_size && *value == 0 && self->first == 0 && self->last == 0 && self->end == 0); Log('c'); }
extern "C" void __fastcall UpdatesSize(Array* self, int, unsigned long n, void* const* value) { CHECK((void*)self == g_self + 0x2C && n == g_size && *value == 0 && self->first == 0 && self->last == 0 && self->end == 0); Log('u'); }
extern "C" void __fastcall Erase(Tree* self, int, Node* root) { int k = (void*)self == g_self + 0xAC ? 0 : 1; CHECK((void*)self == g_self + (k ? 0xC4 : 0xAC) && root == &g_root[k]); Log(k ? 'F' : 'E'); }
extern "C" void __fastcall Row(void* self, int, unsigned long size);
#pragma comment(linker, "/alternatename:@Row@12=?AllocateBuffers@CBankFile@@AAEXK@Z")
#pragma comment(linker, "/alternatename:?DeallocateMemory@?$CArray@VCRuntimeData@CBankFile@@@@QAEXXZ=@RecordsGone@8")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCRuntimeData@CBankFile@@V?$allocator@VCRuntimeData@CBankFile@@@std@@@std@@QAEXIABVCRuntimeData@CBankFile@@@Z=@RecordsSize@16")
#pragma comment(linker, "/alternatename:?DeallocateMemory@?$CArray@VCCharString@@@@QAEXXZ=@SymbolsGone@8")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXI@Z=@SymbolsSize@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z=@LongsSize@16")
#pragma comment(linker, "/alternatename:?resize@?$vector@PAVCBankFileEntryUpdateData@@V?$allocator@PAVCBankFileEntryUpdateData@@@std@@@std@@QAEXIABQAVCBankFileEntryUpdateData@@@Z=@UpdatesSize@16")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@K@std@@@2@@Z=@Erase@12")
int main()
{
    int flags, blocks, maps, k; static Node head[2];
    for (flags = 0; flags < 256; ++flags) for (blocks = 0; blocks < 9; ++blocks) for (maps = 0; maps < 4; ++maps) {
        NewHeap(); std::memset(g_mem, 0x5A, sizeof(g_mem)); g_size = 5 + blocks * 1000; g_logs = 0; *(unsigned long*)(g_self + 0x78) = 0x5A5A5A00 | flags; char want[16]; int n = 0;
        for (k = 0; k < 2; ++k) { Array* a = (Array*)(g_self + (k ? 0x2C : 0x14)); int b = k ? blocks / 3 : blocks % 3; a->first = b ? (char*)malloc(12) : 0; a->last = a->first + (b == 2 ? 8 : 0); a->end = a->first + (b ? 12 : 0); }      // no block, an empty block, two entries
        for (k = 0; k < 2; ++k) { Tree* t = (Tree*)(g_self + (k ? 0xC4 : 0xAC)); t->Header = &head[k]; head[k].Color = 0; t->Count = (maps >> k & 1) ? 3 : 0; head[k].Parent = t->Count ? &g_root[k] : 0; head[k].Left = head[k].Right = t->Count ? &g_root[k] : &head[k]; }
        std::memcpy(g_want, g_mem, sizeof(g_mem)); *(unsigned long*)(g_want + 8 + 4) = g_size; std::memset(g_want + 8 + 0x14, 0, 12); std::memset(g_want + 8 + 0x2C, 0, 12); *(long*)(g_want + 8 + 0xB0) = 0; *(long*)(g_want + 8 + 0xC8) = 0;
        want[n++] = 'R'; want[n++] = 'r'; want[n++] = 'S'; if (flags & 8) want[n++] = 's'; if (flags & 16) want[n++] = 'c'; if (flags & 32) want[n++] = 'u'; if (maps & 1) want[n++] = 'E'; if (maps & 2) want[n++] = 'F'; want[n] = 0;
        Row(g_self, 0, g_size); g_log[g_logs] = 0; CHECK(std::strcmp(want, g_log) == 0); CHECK(std::memcmp(g_mem, g_want, sizeof(g_mem)) == 0); CHECK(g_wrong == 0 && Live() == 0); for (k = 0; k < 2; ++k) CHECK(head[k].Parent == 0 && head[k].Left == &head[k] && head[k].Right == &head[k] && head[k].Color == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009ceae0_TEST PASS\n");
    return 0;
}
