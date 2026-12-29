// Behaviour test for 0x009C4F20 CFileInstaller::ProcessAlways(), linked with the row's object (the test only declares the function): a finished read is handed on
// under the lock; a finished write is counted; every file at the head of the active list that is written goes out of the lists and into the set of finished
// ones; then the next active file is written, or waits for its unpacking.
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
struct FileInfo { unsigned long SrcPath, DstPath, InputSize; bool Started, Decompress, CreateMarkerFile; };
static FileInfo g_fileInfo[4]; static Link g_finish, g_copy, g_finishNode; static unsigned char g_installer[0x90]; static int g_finishLeft;
static long File(const void* p) { for (int i = 0; i < 4; ++i) if (p == g_node[i].File) return i; return 9; }
extern "C" {
void* __fastcall fix_lock(void** self, int, void* section, long wait) { *self = section; Log("L%lx,%ld ", (long)((unsigned char*)section - g_installer), wait & 0xff); return self; }
void __fastcall fix_unlock(void** self) { Log("U%lx ", (long)((unsigned char*)*self - g_installer), 0); }
void __fastcall fix_post(void* self, int, void* read) { Log("P%lx,%ld ", (long)read, self == g_installer); }
void __fastcall fix_remove(void* self, int, void** info) { Log("R%ld,%ld ", self == g_installer + 0x3c, (long)*info == (long)&g_fileInfo[0] ? 0 : (long)*info == (long)&g_fileInfo[1] ? 1 : 2); if (g_finishLeft && --g_finishLeft == 0) Empty(&g_finish); }
void __fastcall fix_written(void* self) { Log("W%ld ", File(self), 0); }
void* __fastcall fix_string(void* self, int, long* result) { *result = 0x700 + *(long*)self; Log("S%lx ", *(long*)self, 0); return result; }
void* __fastcall fix_insert(void* self, int, void* result, long* name) { Log("I%ld,%lx ", self == g_installer + 0x44, *name); return result; }
void __fastcall fix_strdtor(long* self) { Log("~%lx ", *self, 0); }
void __fastcall fix_start(void* self, int, void* file, unsigned long size) { Log("G%ld,%ld ", File(file), size); if (self != g_installer) Log("!", 0, 0); }
}
#pragma comment(linker, "/alternatename:??0CCriticalSectionLock@@QAE@AAU_RTL_CRITICAL_SECTION@@_N@Z=@fix_lock@16")
#pragma comment(linker, "/alternatename:??1CCriticalSectionLock@@QAE@XZ=@fix_unlock@4")
#pragma comment(linker, "/alternatename:?PostFileReadCompletion@CFileInstaller@@IAEXPAVCActiveRead@1@@Z=@fix_post@12")
#pragma comment(linker, "/alternatename:?remove@?$list@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@V?$allocator@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@@std@@@std@@QAEXABV?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@@Z=@fix_remove@12")
#pragma comment(linker, "/alternatename:?OnWriteFinished@CActiveFile@CFileInstaller@@QAEXXZ=@fix_written@4")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=@fix_string@12")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@std@@_N@2@ABVCCharString@@@Z=@fix_insert@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@fix_strdtor@4")
#pragma comment(linker, "/alternatename:?StartWritingFile@CFileInstaller@@IAEXAAVCActiveFile@1@K@Z=@fix_start@16")
class CFileInstaller { public: static void Run(void* installer) { ((CFileInstaller*)installer)->ProcessAlways(); } protected: void ProcessAlways(); };
static unsigned long& At(int offset) { return *(unsigned long*)(g_installer + offset); }
static void Prepare(int files)                             // FilesToCopy +0x38, FilesToFinish +0x3c, ActiveFiles +0x40, the file being written +0x54, bytes written +0x6c, the finished read +0x74, Completed +0x80
{
    Start(); memset(g_installer, 0x5A, sizeof(g_installer)); Empty(&g_copy); Empty(&g_finish); Append(&g_finish, &g_finishNode); g_finishLeft = 0;
    At(0x38) = (unsigned long)&g_copy; At(0x3c) = (unsigned long)&g_finish; At(0x40) = (unsigned long)&g_head; At(0x54) = 0; At(0x6c) = 1000; At(0x74) = 0; g_installer[0x80] = 0;
    for (int i = 0; i < files; ++i) {
        File(i, i); g_fileInfo[i].SrcPath = i + 1; g_fileInfo[i].Decompress = false; g_node[i].File[0x1c / 4] = (unsigned long)&g_fileInfo[i];
        g_node[i].File[0x10 / 4] = 0; g_node[i].File[0x14 / 4] = 70 + i; g_node[i].File[0x18 / 4] = 100 + i;          // written, input size, output size
    }
}
int main()
{
    Prepare(0); At(0x74) = 0x4321; CFileInstaller::Run(g_installer); CHECK(strcmp(g_log, "L4,0 P4321,1 U4 ") == 0 && At(0x74) == 0 && At(0x54) == 0 && At(0x6c) == 1000 && g_installer[0x80] == 0);
    // nothing is written yet: the first file is started with its input size; the second time it goes on
    Prepare(2); CFileInstaller::Run(g_installer); CHECK(strcmp(g_log, "L4,0 U4 G0,70 ") == 0 && At(0x54) == (unsigned long)g_node[0].File);
    g_log[0] = 0; CFileInstaller::Run(g_installer); CHECK(strcmp(g_log, "L4,0 U4 ") == 0 && At(0x54) == (unsigned long)g_node[0].File && At(0x6c) == 1000);
    // the written file is counted, goes out of the lists and into the set; the next is packed and only waits
    g_log[0] = 0; g_node[0].File[0x10 / 4] = 100; g_fileInfo[1].Decompress = true; CFileInstaller::Run(g_installer);
    CHECK(strcmp(g_log, "L4,0 U4 R1,0 W0 S1 I1,701 ~701 s1 s0 z0 dd0 i0 n0 ") == 0 && At(0x6c) == 1100 && At(0x54) == (unsigned long)g_node[1].File && g_installer[0x80] == 0 && g_head.Next == &g_node[1].L && g_node[1].L.Prev == &g_head);
    // the last file: all is done when no file is left to finish and none to copy
    g_log[0] = 0; g_node[1].File[0x10 / 4] = 200; g_finishLeft = 1; CFileInstaller::Run(g_installer);
    CHECK(strcmp(g_log, "L4,0 U4 R1,1 W1 S2 I1,702 ~702 s3 s2 z1 dd1 i1 n1 ") == 0 && At(0x6c) == 1201 && At(0x54) == 0 && g_installer[0x80] == 1 && g_head.Next == &g_head && g_head.Prev == &g_head);
    // two at once, while a file is still to be copied; an output size of 0 is not known yet and never counts as written
    Prepare(3); g_node[0].File[0x10 / 4] = g_node[1].File[0x10 / 4] = 500; g_node[2].File[0x18 / 4] = 0; g_finishLeft = 2; Append(&g_copy, &g_small[7]); At(0x54) = (unsigned long)g_node[2].File; CFileInstaller::Run(g_installer);
    CHECK(strcmp(g_log, "L4,0 U4 R1,0 W0 S1 I1,701 ~701 s1 s0 z0 dd0 i0 n0 R1,1 W1 S2 I1,702 ~702 s3 s2 z1 dd1 i1 n1 ") == 0 && g_installer[0x80] == 0 && At(0x6c) == 1000 && At(0x54) == (unsigned long)g_node[2].File);
    for (int i = 0; i < 0x90; ++i) if (!(i >= 0x38 && i < 0x44) && !(i >= 0x54 && i < 0x58) && !(i >= 0x6c && i < 0x70) && !(i >= 0x74 && i < 0x78) && i != 0x80) CHECK(g_installer[i] == 0x5A);
    printf("009c4f20_TEST PASS\n");
    return 0;
}
