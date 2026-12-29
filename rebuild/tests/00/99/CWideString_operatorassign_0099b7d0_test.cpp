// Behaviour test for 0x0099B7D0, CWideString::operator=(const CWideString&). It links the row's object.
// Two strings, each with a third one that may share its block, and the string assigned to itself. After an assignment of a string with a block both have the same block; the old one is given up. A string without a block takes it away.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Assign@12=??4CWideString@@QAEABV0@ABV0@@Z")
#pragma comment(linker, "/alternatename:?reserve@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEXI@Z=@Reserve@12")
#pragma comment(linker, "/alternatename:?NoStrings@CWideString@@1JA=_g_strings")
#pragma comment(linker, "/alternatename:?NullChar@CWideString@@1GB=_g_nullChar")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
#include "stlport/fable_string.h"

struct Data { wchar_t* Start; wchar_t* Finish; wchar_t* End; long NoRefs; };      // the text block of a string: an STLport string and the number of its owners
struct String { Data* PStringData; };
struct Text { int Length; const wchar_t* Letters; };                               // what a string holds; Length -1: no block at all
extern "C" { long g_strings; }                                                     // CWideString::NoStrings
extern "C" const wchar_t g_nullChar = 0;                                               // CWideString::NullChar 0x0129A8E0, the text of a string without a block

// Every block and every letter buffer is noted. Nothing is given back, so a second free or a free of the wrong thing shows.
static Data* g_blocks[64]; static int g_blockCount, g_deleted[64], g_newFails, g_bad;
static const void* g_buffers[128]; static int g_bufferCount, g_freed[128];
static wchar_t g_pool[8192]; static int g_poolUsed;
static int Buffer(const void* p) { for (int i = 0; i < g_bufferCount; ++i) if (g_buffers[i] == p) return i; g_buffers[g_bufferCount] = p; g_freed[g_bufferCount] = 0; return g_bufferCount++; }
void* operator new(size_t size) { static Data blocks[64]; if (g_newFails) return 0; if (size != sizeof(Data) || g_blockCount == 64) { g_bad = 1; return 0; } g_deleted[g_blockCount] = 0; g_blocks[g_blockCount] = &blocks[g_blockCount]; std::memset(g_blocks[g_blockCount], 0xCD, size); return g_blocks[g_blockCount++]; }
void operator delete(void* p) { for (int i = 0; i < g_blockCount; ++i) if (g_blocks[i] == p) { ++g_deleted[i]; return; } g_bad = 1; }
extern "C" void __cdecl free(void* p) { if (p && g_bufferCount) ++g_freed[Buffer(p)]; }
static void SetText(Data* data, const wchar_t* first, int length, int room)
{
    wchar_t* start = g_pool + g_poolUsed; g_poolUsed += room + 1; Buffer(start);
    for (int i = 0; i < length; ++i) start[i] = first[i];
    start[length] = 0; data->Start = start; data->Finish = start + length; data->End = start + room + 1;
}
// stands for 0x0099C670: the letters from first to last become the text
template<> template<> void std::basic_string<wchar_t>::_M_range_initialize(const wchar_t* first, const wchar_t* last, const std::forward_iterator_tag&) { SetText(reinterpret_cast<Data*>(this), first, last - first, last - first); }
extern "C" void __fastcall Reserve(Data* data, int, unsigned int count) { wchar_t* old = data->Start; SetText(data, old, data->Finish - old, count); free(old); }             // stands for 0x0099C990

static void Start() { g_blockCount = g_bufferCount = g_poolUsed = g_newFails = g_bad = 0; g_strings = 100; }
static void Set(String& s, const Text& text, int room) { if (text.Length < 0) { s.PStringData = 0; return; } Data* data = static_cast<Data*>(operator new(sizeof(Data))); SetText(data, text.Letters, text.Length, text.Length + room); data->NoRefs = 1; s.PStringData = data; }
static void Share(String& s, const String& other) { s = other; if (s.PStringData) ++s.PStringData->NoRefs; }
static bool Holds(const String& s, const Text& text)
{
    const Data* data = s.PStringData; if (text.Length < 0 || !data) return text.Length < 0 && !data;
    if (data->Finish - data->Start != text.Length || data->End <= data->Finish || *data->Finish) return false;
    return std::memcmp(data->Start, text.Letters, text.Length * sizeof(wchar_t)) == 0;
}
// `strings` are all strings there are: the owners of every block are counted right, a block without an owner was deleted once with its letters, and nothing else was given back.
static bool Sound(String* const* strings, int count, int living)
{
    int i, j; for (i = 0; i < g_blockCount; ++i) Buffer(g_blocks[i]->Start);
    for (i = 0; i < count; ++i) { bool known = !strings[i]->PStringData; for (j = 0; j < g_blockCount; ++j) known |= g_blocks[j] == strings[i]->PStringData; if (!known) return false; }
    for (j = 0; j < g_bufferCount; ++j) { int used = 0; for (i = 0; i < g_blockCount; ++i) used += !g_deleted[i] && g_blocks[i]->Start == g_buffers[j]; if (used > 1 || g_freed[j] != 1 - used) return false; }
    for (i = 0; i < g_blockCount; ++i) {
        int owners = 0; for (j = 0; j < count; ++j) owners += strings[j]->PStringData == g_blocks[i];
        if (g_deleted[i] != (owners == 0) || (owners && g_blocks[i]->NoRefs != owners)) return false;
    }
    return !g_bad && g_strings == 100 + living;
}
static const Text g_texts[5] = { { -1, 0 }, { 0, L"" }, { 1, L"x" }, { 3, L"abc" }, { 9, L"\x263A longer1" } };
#define CHECK(x) if (!(x)) { std::printf("0099b7d0_TEST FAIL line %d\n", __LINE__); return 1; }
extern "C" const String* __fastcall Assign(String* self, int, const String* other);

int main()
{
    for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) for (int shared = 0; shared < 2; ++shared) for (int same = 0; same < 3; ++same) {     // same 1: they share a block already, 2: the string itself
        String s, o, third; String* all[3] = { &s, &o, &third }; Start();
        Set(s, g_texts[i], 0); if (same) Share(o, s); else Set(o, g_texts[j], 0); if (shared) Share(third, s); else third.PStringData = 0;
        const String* from = same == 2 ? &s : &o; Data* wanted = from->PStringData;
        CHECK(Assign(&s, 0, from) == &s && s.PStringData == wanted && o.PStringData == (same == 2 ? wanted : from->PStringData));
        CHECK(Holds(s, g_texts[same ? i : j]) && (!shared || Holds(third, g_texts[i])) && Sound(all, 3, 0));
    }
    std::printf("FABLETLC_CWIDESTRING_OPASSIGN_BEHAVIOR PASS\n");
    return 0;
}
