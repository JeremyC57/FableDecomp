// Behaviour test for 0x009C3A60 CFileInstaller::AllocateBuffer(bool), linked with the row's object (the test only declares the function): the first chunk that is
// not in use is taken (+4), its input flag (+5) set, the free chunks (+0x30) counted down and, for input, the input chunks (+0x34) counted up.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
class CFileInstaller { public:
    class CBufferChunk { public: unsigned char* Mem; bool Used, IsInput; unsigned char Pad[2]; };
    unsigned long Word[0x80 / 4];
    static CBufferChunk* Run(CFileInstaller& installer, bool input) { return installer.AllocateBuffer(input); }
protected:
    CBufferChunk* AllocateBuffer(bool input);
};
static CFileInstaller g_installer; static CFileInstaller::CBufferChunk g_chunk[5];
static bool Is(int chunks, unsigned long free, unsigned long input)                // the three words of the vector, the two counts and nothing else
{
    for (int i = 0; i < 0x80 / 4; ++i) {
        unsigned long want = i == 0x1c / 4 ? (unsigned long)g_chunk : i == 0x20 / 4 ? (unsigned long)(g_chunk + chunks) : i == 0x30 / 4 ? free : i == 0x34 / 4 ? input : 0x5A5A5A00 + i;
        if (g_installer.Word[i] != want) return false;
    }
    return true;
}
static void Prepare(int chunks, unsigned long free, unsigned long input)
{
    int i; for (i = 0; i < 0x80 / 4; ++i) g_installer.Word[i] = 0x5A5A5A00 + i; memset(g_chunk, 0, sizeof(g_chunk));
    g_installer.Word[0x1c / 4] = (unsigned long)g_chunk; g_installer.Word[0x20 / 4] = (unsigned long)(g_chunk + chunks); g_installer.Word[0x30 / 4] = free; g_installer.Word[0x34 / 4] = input;
}
int main()
{
    CHECK(sizeof(g_chunk[0]) == 8);
    Prepare(4, 0, 2); CHECK(CFileInstaller::Run(g_installer, true) == 0 && Is(4, 0, 2) && !g_chunk[0].Used);                                          // none free
    Prepare(4, 4, 0); CHECK(CFileInstaller::Run(g_installer, true) == &g_chunk[0] && Is(4, 3, 1) && g_chunk[0].Used && !g_chunk[1].Used);                   // the first one
    Prepare(4, 3, 0); g_chunk[0].Used = true; g_chunk[1].Mem = (unsigned char*)7;
    CHECK(CFileInstaller::Run(g_installer, true) == &g_chunk[1] && Is(4, 2, 1) && g_chunk[1].Used && g_chunk[1].IsInput && g_chunk[1].Mem == (unsigned char*)7);
    CHECK(!g_chunk[2].Used && !g_chunk[2].IsInput && !g_chunk[0].IsInput);
    g_chunk[2].IsInput = true; CHECK(CFileInstaller::Run(g_installer, false) == &g_chunk[2] && Is(4, 1, 1) && g_chunk[2].Used && !g_chunk[2].IsInput);
    CHECK(CFileInstaller::Run(g_installer, true) == &g_chunk[3] && Is(4, 0, 2) && !g_chunk[4].Used);
    g_installer.Word[0x30 / 4] = 1; CHECK(CFileInstaller::Run(g_installer, true) == 0 && Is(4, 1, 2) && !g_chunk[4].Used);                             // the count is wrong: nothing found
    Prepare(0, 1, 0); CHECK(CFileInstaller::Run(g_installer, false) == 0 && Is(0, 1, 0) && !g_chunk[0].Used);                                          // no chunks
    printf("009c3a60_TEST PASS\n");
    return 0;
}
