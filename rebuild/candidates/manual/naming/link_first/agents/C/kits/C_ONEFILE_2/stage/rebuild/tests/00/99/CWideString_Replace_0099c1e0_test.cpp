// Behaviour test for 0x0099C1E0, CWideString::Replace(const CWideString&, const CWideString&). It links the row's object.
// Every place with the text of What gets the text of With, from left to right, without looking at what was put in. What and With stay as they are, another owner keeps the old text, every temporary string is gone. After a replacement the string has a block even when no letter is left.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Replace@16=?Replace@CWideString@@QAEXABV1@0@Z")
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
#define CHECK(x) if (!(x)) { std::printf("0099c1e0_TEST FAIL line %d\n", __LINE__); return 1; }
extern "C" void __fastcall Replace(String* self, int, const String* what, const String* with);

int main()
{
#define T(x) { sizeof(L##x) / 2 - 1, L##x }
    static const struct { Text Before, What, With, After; } cases[13] = {
        { T("abcabc"), T("b"), T("XY"), T("aXYcaXYc") }, { T("abcabc"), T("abc"), T("d"), T("dd") }, { T("aaaaa"), T("aa"), T("a"), T("aaa") }, { T("abab"), T("ab"), T("abab"), T("abababab") },
        { T("one two"), T("three"), T("4"), T("one two") }, { T("one two"), T(" two"), T(""), T("one") }, { T("one two"), T("one "), { -1, 0 }, T("two") }, { T("same"), T("same"), T(""), T("") },
        { T("same"), T("same"), { -1, 0 }, T("") }, { { -1, 0 }, T("a"), T("b"), { -1, 0 } }, { T(""), T("a"), T("b"), { -1, 0 } }, { T("short"), T("shorter"), T("b"), T("short") },
        { T("x.wmv"), T(".wmv"), T(".xmv"), T("x.xmv") } };
    for (int i = 0; i < 13; ++i) for (int shared = 0; shared < 2; ++shared) {
        String s, what, with, other; String* all[4] = { &s, &what, &with, &other }; Start();
        Set(s, cases[i].Before, 0); Set(what, cases[i].What, 0); Set(with, cases[i].With, 0); if (shared) Share(other, s); else other.PStringData = 0;
        Replace(&s, 0, &what, &with);
        CHECK(Holds(s, cases[i].After) && Holds(what, cases[i].What) && Holds(with, cases[i].With) && (!shared || Holds(other, cases[i].Before)) && Sound(all, 4, 0));
    }
    // Texts of four letters, drawn; What and With may be the string itself, With may be What or a string that shares the block.
    unsigned long seed = 41;
    #define DRAW(n) (seed = seed * 1664525 + 1013904223, (seed >> 8) % (n))
    for (int round = 0; round < 4096; ++round) {
        wchar_t letters[3][25], after[601]; Text texts[3]; int j, k, sizes[3]; sizes[0] = DRAW(25); sizes[1] = 1 + DRAW(5); sizes[2] = DRAW(7);
        for (j = 0; j < 3; ++j) { for (k = 0; k < sizes[j]; ++k) letters[j][k] = (wchar_t)(0x410 + DRAW(4)); letters[j][sizes[j]] = 0; texts[j].Letters = letters[j]; texts[j].Length = sizes[j] ? sizes[j] : -1; }
        String s, what, with, other; String* all[4] = { &s, &what, &with, &other }; Start(); Set(s, texts[0], 0); Set(what, texts[1], 0); Set(with, texts[2], 0); Share(other, s);
        int form = round % 6; bool self = sizes[0] && (form == 2 || form == 3); const String* search = self ? &s : &what; const String* put = form == 1 || (self && form == 3) ? &s : form == 4 ? &other : form == 5 ? &what : &with;
        const Text& find = texts[self ? 0 : 1]; const Text& in = texts[form == 1 || form == 4 || (self && form == 3) ? 0 : form == 5 ? 1 : 2];
        int length = 0, hits = 0; for (j = 0; j < sizes[0];) if (j + find.Length <= sizes[0] && !std::memcmp(letters[0] + j, find.Letters, find.Length * 2)) { for (k = 0; k < in.Length; ++k) after[length++] = in.Letters[k]; j += find.Length; ++hits; } else after[length++] = letters[0][j++];
        Text want = { hits || length ? length : -1, after };
        Replace(&s, 0, search, put);
        CHECK(Holds(s, want) && Holds(what, texts[1]) && Holds(with, texts[2]) && Holds(other, texts[0]) && Sound(all, 4, 0));
    }
    std::printf("0099c1e0_TEST PASS\n");
    return 0;
}
