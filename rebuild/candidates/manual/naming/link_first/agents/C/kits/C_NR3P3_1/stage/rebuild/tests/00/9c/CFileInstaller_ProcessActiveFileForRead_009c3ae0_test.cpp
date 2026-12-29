// Behaviour test for 0x009C3AE0 CFileInstaller::ProcessActiveFileForRead(CActiveFile&), linked with the row's object (the test only declares the function): the
// next block of the source is read with ReadFileEx into the read buffer. The block is what is left of the file, at most the chunk size in whole sectors, and the
// read asks for whole sectors. A read that cannot start gives the chunk back and reports the disc. Without a free chunk the installer goes over to writing.
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[32]; static void Log(char c) { int n = (int)strlen(g_log); if (n < 31) { g_log[n] = c; g_log[n + 1] = 0; } }
struct _OVERLAPPED { unsigned long Internal, InternalHigh, Offset, OffsetHigh; void* hEvent; };
typedef void (__stdcall* Routine)(unsigned long, unsigned long, _OVERLAPPED*);
class CFileInstaller { public:
    class CBufferChunk { public: unsigned char* Mem; bool Used, IsInput; };
    class CActiveFile { public: unsigned long Word[0xb0 / 4]; };                        // SrcFileHandle +0, CurrentSrcOffset +8, InputSize +0x14, MinReadSize +0x28
    unsigned long Word[0x80 / 4];
    static Routine Completion() { return OnFileReadCompletion; }
    static void Run(CFileInstaller& installer, CActiveFile& file) { installer.ProcessActiveFileForRead(file); }
protected:
    CBufferChunk* AllocateBuffer(bool input);
    void FreeBuffer(CBufferChunk* chunk);
    static void __fastcall SetDirtyDiscError(bool error);
    static void __stdcall OnFileReadCompletion(unsigned long error, unsigned long bytes, _OVERLAPPED* overlapped);
    void ProcessActiveFileForRead(CActiveFile& file);
};
struct Read { CFileInstaller::CActiveFile* File; long FilePos, TransferSize; CFileInstaller::CBufferChunk* Chunk; _OVERLAPPED Overlapped; CFileInstaller* Installer; };   // CActiveRead, 0x28 bytes
static CFileInstaller::CBufferChunk g_chunk; static CFileInstaller g_installer; static CFileInstaller::CActiveFile g_file; static bool g_haveChunk; static int g_readOk;
static unsigned char g_heap[0x40]; static void* g_handle; static void* g_buffer; static unsigned long g_bytes; static _OVERLAPPED* g_overlapped; static Routine g_routine;
void* __cdecl operator new(size_t n) { Log(n == 0x28 ? 'N' : '!'); memset(g_heap, 0xCD, sizeof(g_heap)); return g_heap; }
void __cdecl operator delete(void* p) { Log(p == g_heap ? 'D' : '!'); }
CFileInstaller::CBufferChunk* CFileInstaller::AllocateBuffer(bool input) { Log(this == &g_installer && input ? 'A' : '!'); return g_haveChunk ? &g_chunk : 0; }   // 0x009C3A60
void CFileInstaller::FreeBuffer(CBufferChunk* chunk) { Log(this == &g_installer && chunk == &g_chunk ? 'F' : '!'); }                                                // 0x009C3330
void __fastcall CFileInstaller::SetDirtyDiscError(bool error) { Log(error ? 'E' : '!'); }                                                                            // 0x009C3530
void __stdcall CFileInstaller::OnFileReadCompletion(unsigned long, unsigned long, _OVERLAPPED*) { Log('!'); }                                                        // 0x009C37A0
extern "C" int __stdcall fix_read(void* file, void* buffer, unsigned long bytes, _OVERLAPPED* overlapped, Routine routine)
{ Log('R'); g_handle = file; g_buffer = buffer; g_bytes = bytes; g_overlapped = overlapped; g_routine = routine; return g_readOk; }
extern "C" { __declspec(dllimport) void* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*);
__declspec(dllimport) int __stdcall ReadFileEx(void*, void*, unsigned long, _OVERLAPPED*, Routine); }
static int Redirect()                                      // the row calls the import of KERNEL32 ReadFileEx: put the stand-in into the program's import address table
{
    unsigned char* base = (unsigned char*)GetModuleHandleA(0); unsigned long* table = (unsigned long*)(base + *(long*)(base + 0x3c) + 0x18 + 0x60 + 12 * 8); int n = 0; unsigned long old;
    void** slot = (void**)(base + table[0]);
    for (unsigned long i = 0; i < table[1] / 4; ++i) if (slot[i] == (void*)&ReadFileEx) { VirtualProtect(&slot[i], 4, 0x40, &old); slot[i] = (void*)fix_read; ++n; }
    return n;
}
static CFileInstaller g_before;
static void Prepare(unsigned long offset, unsigned long size, unsigned long sector, unsigned long chunkSize)
{
    int i; for (i = 0; i < 0x80 / 4; ++i) g_installer.Word[i] = 0x5A5A5A00 + i; for (i = 0; i < 0xb0 / 4; ++i) g_file.Word[i] = 0xA5A5A500 + i;
    g_installer.Word[0x28 / 4] = 0x7000; g_installer.Word[0x30 / 4] = 1; g_installer.Word[0x34 / 4] = 0; g_installer.Word[0x58 / 4] = 5; g_installer.Word[0x60 / 4] = 0; g_installer.Word[0x64 / 4] = chunkSize; g_installer.Word[0x68 / 4] = 4;
    g_file.Word[0] = 0x1234; g_file.Word[2] = offset; g_file.Word[5] = size; g_file.Word[0x28 / 4] = sector; g_before = g_installer; g_haveChunk = true; g_readOk = 1; g_log[0] = 0; g_bytes = 0;
}
static bool Done(unsigned long reads, unsigned long offset, unsigned long write)          // the installer and the file afterwards: nothing else may change
{
    int i; CFileInstaller want = g_before; want.Word[0x58 / 4] = reads; ((unsigned char*)want.Word)[0x60] = (unsigned char)write;
    for (i = 0; i < 0xb0 / 4; ++i) if (i != 0 && i != 2 && i != 5 && i != 0x28 / 4 && g_file.Word[i] != 0xA5A5A500 + i) return false;
    return memcmp(&want, &g_installer, sizeof(want)) == 0 && g_file.Word[2] == offset;
}
static bool Asked(long position, long transfer, unsigned long bytes)
{
    Read* r = (Read*)g_heap; const _OVERLAPPED& o = r->Overlapped;
    return g_handle == (void*)0x1234 && g_buffer == (void*)0x7000 && g_bytes == bytes && g_overlapped == &o && g_routine == CFileInstaller::Completion() && r->File == &g_file && r->FilePos == position && r->TransferSize == transfer
        && r->Chunk == &g_chunk && r->Installer == &g_installer && o.Internal == 0 && o.InternalHigh == 0 && o.Offset == (unsigned long)position && o.OffsetHigh == 0 && o.hEvent == r && g_heap[0x28] == 0xCD;
}
int main()
{
    CHECK(sizeof(Read) == 0x28 && Redirect() == 1);
    Prepare(0, 2500, 64, 1000); CFileInstaller::Run(g_installer, g_file); CHECK(strcmp(g_log, "ANR") == 0 && Asked(0, 960, 960) && Done(6, 960, 0));       // a full chunk: 15 sectors
    Prepare(1920, 2500, 64, 1000); CFileInstaller::Run(g_installer, g_file); CHECK(strcmp(g_log, "ANR") == 0 && Asked(1920, 580, 640) && Done(6, 2560, 0)); // the rest, in whole sectors
    Prepare(0, 128, 64, 1000); CFileInstaller::Run(g_installer, g_file); CHECK(Asked(0, 128, 128) && Done(6, 128, 0));
    Prepare(100, 101, 1, 1000); g_installer.Word[0x34 / 4] = 2; g_before = g_installer; CFileInstaller::Run(g_installer, g_file); CHECK(Asked(100, 1, 1) && Done(6, 101, 0));   // the last chunk that may hold input
    Prepare(100, 2500, 64, 1000); g_readOk = 0; CFileInstaller::Run(g_installer, g_file); CHECK(strcmp(g_log, "ANREFD") == 0 && Done(5, 100, 0));         // the read does not start
    Prepare(100, 2500, 64, 1000); g_haveChunk = false; CFileInstaller::Run(g_installer, g_file); CHECK(strcmp(g_log, "A") == 0 && Done(5, 100, 0));
    Prepare(100, 2500, 64, 1000); g_installer.Word[0x30 / 4] = 0; g_before = g_installer; CFileInstaller::Run(g_installer, g_file); CHECK(g_log[0] == 0 && Done(5, 100, 1));    // no free buffer
    Prepare(100, 2500, 64, 1000); g_installer.Word[0x34 / 4] = 3; g_before = g_installer; CFileInstaller::Run(g_installer, g_file); CHECK(g_log[0] == 0 && Done(5, 100, 1));    // one chunk stays for output
    Prepare(2500, 2500, 64, 1000); CFileInstaller::Run(g_installer, g_file); CHECK(g_log[0] == 0 && Done(5, 2500, 0));                                     // all is read
    printf("009c3ae0_TEST PASS\n");
    return 0;
}
