// Behaviour test for 0x00AA7EA0: CChunkedFileSuperChunk::CountSubChunksOfType(const char*) const -- counts the known sub-chunks with the given code
// Each chunk is held while it is asked; the end of the list is read again after every chunk; the last holder deletes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" unsigned long __fastcall Function(const void* self, void*, const char* type);
#pragma comment(linker, "/alternatename:@Function@12=?CountSubChunksOfType@CChunkedFileSuperChunk@@QBEKPBD@Z")
struct Count { long References; void (__fastcall* Delete)(void*); void* Data; };
struct Chunk { void** Table; char Type[8]; long Unknown; Count* Held; } g_chunk[8];
struct Entry { Chunk* Data; Count* Info; } g_entry[9]; static long g_self[11], g_deleted; static int g_cut = -1; static void* g_table[5];
static void __fastcall Wrong() { CHECK(!"wrong slot"); }
static int __fastcall IsUnknown(Chunk* chunk) { if (chunk->Held) CHECK(chunk->Held->References == (chunk - g_chunk == 5 ? 1 : 2)); if (chunk - g_chunk == g_cut) g_self[5] = (long)(g_entry + g_cut + 1); return chunk->Unknown; }
static void __fastcall Delete(void* data) { CHECK(data == &g_chunk[5]); ++g_deleted; }
static void Fill(int n) { for (int i = 0; i < 8; ++i) { g_chunk[i].Table = g_table; strcpy(g_chunk[i].Type, i & 1 ? "VGRP" : "MTLE"); g_chunk[i].Unknown = i == 3; g_entry[i].Data = &g_chunk[i];
    if (i == 6) g_entry[i].Info = 0; else { g_entry[i].Info = new Count; g_entry[i].Info->References = i == 5 ? 0 : 1; g_entry[i].Info->Delete = Delete; g_entry[i].Info->Data = &g_chunk[i]; } g_chunk[i].Held = g_entry[i].Info; } g_self[4] = (long)g_entry; g_self[5] = (long)(g_entry + n); g_deleted = 0; }
int main()
{
    g_table[0] = g_table[1] = g_table[2] = g_table[3] = (void*)Wrong; g_table[4] = (void*)IsUnknown; memset(g_self, 0, sizeof g_self);
    for (int n = 0; n <= 8; ++n) for (int w = 0; w < 3; ++w) { Fill(n); int want = 0, i; for (i = 0; i < n; ++i) if (w < 2 && (i & 1) == w && i != 3) ++want;
        CHECK(Function(g_self, 0, w == 0 ? "MTLE" : w == 1 ? "VGRP" : "VGR") == (unsigned long)want); CHECK(g_deleted == (n > 5)); for (i = 0; i < 8; ++i) if (g_entry[i].Info && i != 5) CHECK(g_entry[i].Info->References == 1); }
    for (g_cut = 0; g_cut < 5; ++g_cut) { Fill(8); CHECK(Function(g_self, 0, "MTLE") == (unsigned long)(g_cut / 2 + 1)); CHECK(!g_deleted); }
    printf(g_fails ? "00aa7ea0_TEST FAIL\n" : "00aa7ea0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
