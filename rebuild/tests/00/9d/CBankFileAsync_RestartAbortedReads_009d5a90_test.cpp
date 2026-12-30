// Links the row's object: CBankFileAsync::RestartAbortedReads(). Expected for trees of 0 to 7 nodes in four forms: under the lock every aborted read is handed to the threaded file of its own bank, in the order of the set, and keeps the number it gets; then the set is empty.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?RestartAbortedReads@CBankFileAsync@@AAEXXZ")
struct Node { long Color; Node *Parent, *Left, *Right; char* Data; };
static char g_bank[0x200], g_other[0x200], g_files[2], g_data[7][0x60]; static Node g_nodes[7], g_header; static int g_added, g_erased, g_skew, g_count; static Node* g_root; static void* g_lock;
static int g_locks, g_held;
#pragma comment(linker, "/alternatename:??0CCriticalSectionLock@@QAE@AAU_RTL_CRITICAL_SECTION@@_N@Z=@Lock@16")
extern "C" void* __fastcall Lock(void* self, int, void* section, int wait) { CHECK((char)wait == 0); ++g_locks; ++g_held; CHECK(section == g_bank + 0x14C); At<void*>(self, 0) = section; At<int>(self, 4) = 1; g_lock = self; return self; }
#pragma comment(linker, "/alternatename:??1CCriticalSectionLock@@QAE@XZ=@Unlock@4")
extern "C" void __fastcall Unlock(void* self) { CHECK(self == g_lock); if (At<int>(self, 4)) --g_held; At<int>(self, 4) = 0; g_lock = 0; }
#pragma comment(linker, "/alternatename:?AddObject@CThreadedFile@@QAEKABVCThreadedFileObjectDesc@@@Z=@AddObject@12")
extern "C" unsigned long __fastcall AddObject(void* self, int, const void* desc) { CHECK(g_held == 1 && !g_erased); CHECK(g_added < g_count && desc == g_data[g_added] + 0x2C); CHECK(self == &g_files[g_added % 3 == 1]); return 0x80000000u + g_added++; }
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@PAVCBankFileAsyncData@@PAV1@U?$_Identity@PAVCBankFileAsyncData@@@std@@U?$less@PAVCBankFileAsyncData@@@3@V?$allocator@PAVCBankFileAsyncData@@@3@@std@@AAEXPAU?$_Rb_tree_node@PAVCBankFileAsyncData@@@2@@Z=@Erase@12")
extern "C" void __fastcall Erase(void* self, int, Node* node) { CHECK(g_held == 1); CHECK(self == g_bank + 0x134 && node == g_root); ++g_erased; }
static int Skew(int n) { return g_skew == 0 ? n / 2 : g_skew == 1 ? 0 : g_skew == 2 ? n - 1 : (n * 7 + 3) % n; }
static Node* Build(int first, int last, Node* up) { if (first >= last) return 0; int m = first + Skew(last - first); Node* n = &g_nodes[m]; n->Color = 1; n->Data = g_data[m]; n->Parent = up; n->Left = Build(first, m, n); n->Right = Build(m + 1, last, n); return n; }
int main()
{
    int n, i;
    for (g_skew = 0; g_skew < 4; ++g_skew) for (n = 0; n <= 7; ++n) {
        std::memset(g_bank, 0x22, sizeof g_bank); std::memset(g_data, 7, sizeof g_data); g_count = n; g_header.Color = 0; g_header.Data = (char*)5; g_root = g_header.Parent = Build(0, n, &g_header); g_header.Left = n ? g_nodes : &g_header; g_header.Right = n ? g_nodes + n - 1 : &g_header;
        At<void*>(g_bank, 0x134) = &g_header; At<long>(g_bank, 0x138) = n; At<void*>(g_bank, 0x110) = &g_files[0]; At<void*>(g_other, 0x110) = &g_files[1]; for (i = 0; i < 7; ++i) At<void*>(g_data[i], 0x28) = i % 3 == 1 ? g_other : g_bank;
        g_added = g_erased = g_locks = g_held = 0; Row(g_bank);
        CHECK(g_added == n && g_erased == (n != 0)); CHECK(g_locks == 1 && g_held == 0 && g_lock == 0); CHECK(At<void*>(g_bank, 0x134) == &g_header && At<long>(g_bank, 0x138) == 0); CHECK(At<long>(g_bank, 0x13C) == 0x22222222);
        CHECK(g_header.Parent == 0 && g_header.Left == &g_header && g_header.Right == &g_header && g_header.Color == 0 && g_header.Data == (char*)5);
        for (i = 0; i < 7; ++i) CHECK(At<unsigned long>(g_data[i], 0x18) == (i < n ? 0x80000000u + i : 0x07070707u));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009d5a90_TEST PASS\n");
    return 0;
}
