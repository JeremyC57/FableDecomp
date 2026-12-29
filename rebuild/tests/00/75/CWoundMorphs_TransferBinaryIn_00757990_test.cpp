// Links the row object: CWoundMorphs::TransferBinaryIn: a count, that many entries of 44 bytes, a sort when needed, one more long.
#include <stdio.h>
#include <string.h>
class CDataInputStream { friend class CMemoryDataInputStream; void ReadWithSrcChunkOverflow(unsigned char* buffer, long size); };
class CMemoryDataInputStream { public: void* table; unsigned long pos; long size; const unsigned char* data; long start; long left; };
enum EBodyLocation { NONE };
namespace std { template<class A, class B> struct pair { A first; B second; }; template<class T> class allocator;
template<class T, class A = allocator<T> > class vector { public: void resize(unsigned int count, const T& value); T *first, *last, *end; };
template<class I, class C> void __fastcall sort(I first, I last, C comp); }
template<class K, class V> class CKeyPairCompareLess { };
class CWoundMorphs { public: class CEntry { public: long words[10]; }; void TransferBinaryIn(CMemoryDataInputStream& stream); };
typedef std::pair<EBodyLocation, CWoundMorphs::CEntry> TEntry; typedef CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> TLess;
static TEntry g_entries[4]; static int g_wrong, g_resizes, g_sorts, g_far; static long g_farSize[8]; static const void* g_list; static CMemoryDataInputStream* g_stream; static unsigned int g_count;
template<> void std::vector<TEntry>::resize(unsigned int count, const TEntry& value)
{
    ++g_resizes; g_count = count; if (this != g_list) ++g_wrong;
    for (int i = 0; i < 11; ++i) if (((const long*)&value)[i]) ++g_wrong;
    first = g_entries; last = g_entries + count; end = g_entries + 4;
}
namespace std { template<class I, class C> void __fastcall sort(I first, I last, C) { ++g_sorts; if (first != g_entries || last != g_entries + g_count) ++g_wrong; }
template void __fastcall sort<TEntry*, TLess>(TEntry*, TEntry*, TLess); }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size) { if (g_far < 8) g_farSize[g_far] = size; ++g_far; if (this != (void*)g_stream) ++g_wrong; memset(buffer, 0, size); if (size == 4) *(long*)buffer = 1; }
static long g_bytes[32];
static unsigned char* g_smear;
static void Smear() { unsigned char room[600]; g_smear = room; memset(room, 0xCC, sizeof room); if (g_smear[7] != 0xCC) ++g_wrong; }
static void Run(unsigned long* morphs, bool dirty, long left, unsigned long pos = 100)
{
    static CMemoryDataInputStream stream; g_stream = &stream; stream.pos = pos; stream.data = (const unsigned char*)g_bytes; stream.left = left; g_list = morphs; memset(g_entries, 0xEE, sizeof g_entries);
    g_resizes = g_sorts = g_far = 0; ((unsigned char*)morphs)[13] = dirty; Smear(); ((CWoundMorphs*)morphs)->TransferBinaryIn(stream);
}
#define CHECK(x) if (!(x)) { printf("00757990_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long morphs[4]; int i; for (i = 0; i < 32; ++i) g_bytes[i] = 50 + i; g_bytes[0] = 2; CHECK(sizeof(TEntry) == 44)
    if (g_bytes[1] == 0) { std::vector<TEntry> none; none.resize(0, g_entries[0]); }
    Run(morphs, true, 128);
    CHECK(g_resizes == 1 && g_count == 2 && g_sorts == 1 && g_far == 0 && ((unsigned char*)morphs)[13] == 0)
    CHECK(memcmp(g_entries, g_bytes + 1, 88) == 0 && *(long*)&g_entries[2] == (long)0xEEEEEEEE)
    CHECK(g_stream->pos == 196 && g_stream->left == 32 && g_stream->data == (const unsigned char*)(g_bytes + 24))
    Run(morphs, false, 96); CHECK(g_sorts == 0 && g_far == 0 && g_stream->left == 0)
    Run(morphs, false, 95); CHECK(g_far == 1 && g_farSize[0] == 4 && g_stream->left == 3)
    Run(morphs, false, 91); CHECK(g_far == 1 && g_farSize[0] == 88 && g_stream->left == 83)
    Run(morphs, false, 5); CHECK(g_far == 2 && g_farSize[0] == 88 && g_farSize[1] == 4 && g_stream->pos == 104)
    Run(morphs, false, 3); CHECK(g_far == 3 && g_count == 1 && g_farSize[0] == 4 && g_farSize[1] == 44 && g_farSize[2] == 4)
    g_bytes[0] = 0; Run(morphs, true, 8); CHECK(g_count == 0 && g_sorts == 1 && g_far == 0 && g_stream->pos == 108 && g_stream->left == 0)
    g_bytes[0] = 1; Run(morphs, false, 128, 0x7fffffd0UL); CHECK(g_far == 0 && g_stream->pos == 0x7fffffd8UL && *(long*)g_entries == (long)0xEEEEEEEE)    // the entries would end one past the range
    Run(morphs, false, 128, 0x7fffffccUL); CHECK(g_far == 0 && g_stream->pos == 0x7ffffffcUL && *(long*)g_entries == g_bytes[1])     // the last long would
    Run(morphs, false, 128, 0x7fffffffUL - 4); CHECK(g_count == 1 && g_far == 0 && g_stream->pos == 0x7fffffffUL && *(long*)g_entries == (long)0xEEEEEEEE)        // the position would leave the range: nothing is read
    CHECK(g_wrong == 0)
    printf("00757990_TEST PASS\n");
    return 0;
}
