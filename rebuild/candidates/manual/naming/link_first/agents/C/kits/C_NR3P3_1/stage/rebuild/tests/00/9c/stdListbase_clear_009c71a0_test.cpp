// Behaviour test for 0x009C71A0 std::_List_base<CFileInstaller::CActiveFile>::clear(), linked with the row's object (the test only declares the function): for each
// file its two lists with their sentinels, the compressor and the counted file information go, then the node; the sentinel of the list then points to itself.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[2048]; static void Log(const char* f, long a, long b) { char t[64]; sprintf(t, f, a, b); if (strlen(g_log) + strlen(t) < sizeof(g_log)) strcat(g_log, t); }
struct Link { Link* Next; Link* Prev; };
struct Info { unsigned long RefCount; void (__fastcall* Delete)(void*); void* Data; };                       // CCPPointerInfo
struct Node { Link L; unsigned long File[0xb0 / 4]; };                                                       // list node with a CFileInstaller::CActiveFile
static Node g_node[4]; static Link g_head, g_sentinel[8], g_small[8]; static Info g_info[4];
static void Empty(Link* h) { h->Next = h->Prev = h; }
static void Append(Link* h, Link* n) { n->Next = h; n->Prev = h->Prev; h->Prev->Next = n; h->Prev = n; }
extern "C" void __cdecl free(void* p)                      // names the freed block; nothing of the test is released
{
    int i; for (i = 0; i < 4; ++i) if (p == &g_node[i]) Log("n%ld ", i, 0);
    for (i = 0; i < 8; ++i) { if (p == &g_sentinel[i]) Log("s%ld ", i, 0); if (p == &g_small[i]) Log("m%ld ", i, 0); }
}
void __cdecl operator delete(void* p) { for (int i = 0; i < 4; ++i) if (p == &g_info[i]) Log("i%ld ", i, 0); }
static void __fastcall DeleteInfo(void* data) { Log("d%lx ", (long)data, 0); }
class CCompressorZlib { public: virtual ~CCompressorZlib(); };
CCompressorZlib::~CCompressorZlib() { for (int i = 0; i < 4; ++i) if ((void*)this == &g_node[i].File[0x38 / 4]) Log("z%ld ", i, 0); }     // 0x00A3ACC0
static void File(int i, int info)                          // an active file: PFileInfo +0x1c, the compressor +0x38, PendingWrites +0x90 and PendingDecompression +0x94
{
    memset(&g_node[i], 0x5A, sizeof(Node)); Append(&g_head, &g_node[i].L); unsigned long* f = g_node[i].File;
    f[0x1c / 4] = 0x9000 + i; f[0x20 / 4] = info < 0 ? 0 : (unsigned long)&g_info[info]; if (info >= 0) ++g_info[info].RefCount;
    f[0x90 / 4] = (unsigned long)&g_sentinel[2 * i]; f[0x94 / 4] = (unsigned long)&g_sentinel[2 * i + 1]; Empty(&g_sentinel[2 * i]); Empty(&g_sentinel[2 * i + 1]);
}
static void Start() { g_log[0] = 0; Empty(&g_head); for (int i = 0; i < 4; ++i) { g_info[i].RefCount = 0; g_info[i].Delete = DeleteInfo; g_info[i].Data = (void*)(0xd0 + i); } }
class CFileInstaller { public: class CActiveFile; };
namespace std { template <class T> class allocator; template <class T, class A> class _List_base { public: Link* Head; void clear(); }; }
typedef std::_List_base<CFileInstaller::CActiveFile, std::allocator<CFileInstaller::CActiveFile> > Files;
int main()
{
    Files files; files.Head = &g_head;
    Start(); files.clear(); CHECK(g_log[0] == 0 && g_head.Next == &g_head && g_head.Prev == &g_head && files.Head == &g_head);
    // file 0 shares its information with file 2; file 1 has none and holds nodes in both lists
    Start(); File(0, 1); File(1, -1); File(2, 1); File(3, 2); g_info[2].RefCount = 5;
    Append(&g_sentinel[2], &g_small[0]); Append(&g_sentinel[2], &g_small[1]); Append(&g_sentinel[3], &g_small[2]); Append(&g_sentinel[3], &g_small[3]); Append(&g_sentinel[6], &g_small[4]);
    files.clear();
    CHECK(strcmp(g_log, "s1 s0 z0 n0 m2 m3 s3 m0 m1 s2 z1 n1 s5 s4 z2 dd1 i1 n2 s7 m4 s6 z3 n3 ") == 0);
    CHECK(g_head.Next == &g_head && g_head.Prev == &g_head && files.Head == &g_head && g_info[1].RefCount == 0 && g_info[2].RefCount == 4);
    for (int i = 0; i < 4; ++i) CHECK(g_node[i].File[0x1c / 4] == 0 && g_node[i].File[0x20 / 4] == 0 && g_node[i].File[0x24 / 4] == 0x5A5A5A5A);
    printf("009c71a0_TEST PASS\n");
    return 0;
}
