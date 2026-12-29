// Behaviour test for 0x0099B2C0, CWideString::ToCharString() const. It links the row's object.
// The CCharString is made from a buffer with the low byte of every letter and a zero, in one call with length -1; the buffer is one byte longer than the text and is given back once, after that call. Letters above 0xFF, a zero in the middle, an empty text and no block.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ToChar@12=?ToCharString@CWideString@@QBE?AVCCharString@@XZ")
#pragma comment(linker, "/alternatename:?reserve@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEXI@Z=@Reserve@12")
#pragma comment(linker, "/alternatename:?NoStrings@CWideString@@1JA=_g_strings")
#pragma comment(linker, "/alternatename:?NullChar@CWideString@@1GB=_g_nullChar")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")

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
#define CHECK(x) if (!(x)) { std::printf("0099b2c0_TEST FAIL line %d\n", __LINE__); return 1; }
// The buffer that the row asks for: every byte set, eight more behind it that must stay as they are.
static unsigned char g_room[65536]; static size_t g_used, g_size; static int g_mallocs; static unsigned char* g_buffer;
extern "C" void* __cdecl malloc(size_t n) { unsigned char* p = g_room + g_used; if (g_used + n + 24 > sizeof g_room) return 0; g_used += (n + 23) & ~15u; std::memset(p, 0xA5, n + 8); ++g_mallocs; g_size = n; g_buffer = p; if (g_bufferCount < 128) Buffer(p); return p; }
struct CharString { void* PStringData; };
static int g_made; static unsigned char g_text[64];
// stands for 0x0099EBF0, CCharString(const char*, long): the text is looked at while the buffer is still there
extern "C" CharString* __fastcall StringConstructor(CharString* self, int, const char* text, long length)
{
    ++g_made; g_bad |= length != -1 || reinterpret_cast<const unsigned char*>(text) != g_buffer || g_freed[Buffer(text)] || g_size > sizeof g_text; if (!g_bad) std::memcpy(g_text, text, g_size); self->PStringData = g_text; return self;
}
extern "C" CharString* __fastcall ToChar(const String* self, int, CharString* result);

int main()
{
    static const Text texts[8] = { { -1, 0 }, { 0, L"" }, { 1, L"x" }, { 3, L"Ab9" }, { 4, L"\x1234\x00FF\x20AC\xD852" }, { 5, L"ab\0cd" }, { 26, L"abcdefghijklmnopqrstuvwxyz" }, { 2, L"\x0100\x0101" } };
    for (int i = 0; i < 8; ++i) for (int shared = 0; shared < 2; ++shared) {
        String s, o; String* all[2] = { &s, &o }; Start(); Set(s, texts[i], 2); if (shared) Share(o, s); else o.PStringData = 0;
        CharString made = { 0 }; int length = texts[i].Length < 0 ? 0 : texts[i].Length, k; g_mallocs = g_made = 0;
        CHECK(ToChar(&s, 0, &made) == &made && made.PStringData == g_text && g_made == 1 && g_mallocs == 1 && g_size == (size_t)length + 1);
        for (k = 0; k < length; ++k) CHECK(g_text[k] == (unsigned char)texts[i].Letters[k]);
        CHECK(g_text[length] == 0); for (k = 0; k < 8; ++k) CHECK(g_buffer[g_size + k] == 0xA5);
        CHECK(Holds(s, texts[i]) && Sound(all, 2, 0));       // Sound: the buffer was given back exactly once
    }
    std::printf("0099b2c0_TEST PASS\n");
    return 0;
}
