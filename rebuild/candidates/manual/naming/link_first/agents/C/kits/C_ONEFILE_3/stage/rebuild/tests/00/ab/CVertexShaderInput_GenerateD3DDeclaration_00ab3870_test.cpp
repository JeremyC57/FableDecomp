// Behaviour test for 0x00AB3870, CVertexShaderInput::GenerateD3DDeclaration(). It links the row's object.
// One 8-byte entry per element of every stream {stream number, running byte offset, type from D3DTypes, 0, TEXCOORD, register}, then the end entry
// { 0xFF, 0, UNUSED, 0, 0, 0 }; the list has one entry per stream more than elements, and those behind the end entry are zero or as they were.
// The offset runs on from stream to stream. A type without a D3D type empties the list.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=?GenerateD3DDeclaration@CVertexShaderInput@@AAEXXZ")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@U_D3DVERTEXELEMENT9@@V?$allocator@U_D3DVERTEXELEMENT9@@@std@@@std@@QAEXPAU_D3DVERTEXELEMENT9@@IABU3@@Z=@Fill@20")
#pragma comment(linker, "/alternatename:?D3DTypes@CVertexShaderInput@@0QBJB=_g_types")

static const unsigned long g_sizes[16] = { 4, 8, 12, 16, 4, 4, 8, 4, 2, 4, 6, 8, 4, 4, 0, 0 };      // jump table of 0x00AB3740: types 0 to 13, everything above counts 0
struct Element { unsigned long Register; unsigned long DataType; };
struct Stream { unsigned long StreamIndex; void* VTable; Element* Start; Element* Finish; Element* End; };
struct Entry { unsigned short Stream, Offset; unsigned char Type, Method, Usage, UsageIndex; };
struct Input { void* VTable; Stream* Start; Stream* Finish; Stream* End; Entry* First; Entry* Last; Entry* Limit; };
extern "C" { extern const long g_types[14]; const long g_types[14] = { 0, 1, 2, 3, 4, 6, 7, 6, -1, -1, -1, -1, -1, -1 }; }      // .rdata 0x0129E9CC
static Entry g_entries[64]; static int g_fills;
extern "C" void __fastcall Fill(Entry** list, int, Entry* at, unsigned int n, const Entry* value)      // the new entries behind the old ones
{
    ++g_fills; if (at != list[1]) { std::printf("FAIL place\n"); std::exit(2); }
    if (!n) return;      // as the routine itself, STLport's _M_fill_insert
    int old = static_cast<int>(list[1] - list[0]); for (int i = 0; i < old; ++i) g_entries[i] = list[0][i];
    Entry v = *value; for (unsigned int k = 0; k < n; ++k) g_entries[old + k] = v;
    list[0] = g_entries; list[1] = list[2] = g_entries + old + n;
}
extern "C" void __fastcall Run(Input* input);
#define CHECK(x) if (!(x)) { std::printf("00ab3870_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const int count[3] = { 3, 0, 2 }; static const unsigned char end[8] = { 0xff, 0, 0, 0, 17, 0, 0, 0 }, zero[8] = { 0 };      // nine streams, 15 elements, so 24 entries; two more streams stand behind the end of the list
    for (int before = 0; before <= 30; before += before ? 25 : 5) for (int seed = 0; seed < 8; ++seed) {      // none, 5 and 30 entries of before
        Element e[12][4]; Stream s[11]; Entry old[40]; std::memset(old, 0x77, sizeof old); std::memset(s, 0x11, sizeof s);
        for (int i = 0; i < 11; ++i) { for (int k = 0; k < 3; ++k) { e[i][k].Register = 5 + i * 3 + k; e[i][k].DataType = (seed + i * 3 + k) % 8; } s[i].StreamIndex = 40 + i; s[i].VTable = 0; s[i].Start = e[i]; s[i].Finish = e[i] + count[i % 3]; s[i].End = e[i + 1]; }
        Input in = { 0, s, s + 9, s + 11, before ? old : 0, before ? old + before : 0, before ? old + 35 : 0 }; g_fills = 0;
        Run(&in); CHECK(in.Last - in.First == 24 && g_fills == (before < 24 ? 1 : 0) && in.First == (before < 24 ? g_entries : old));
        unsigned long offset = 0; int at = 0;
        for (int i = 0; i < 9; ++i) for (int k = 0; k < count[i % 3]; ++k) {
            const Entry& d = in.First[at++]; unsigned long t = e[i][k].DataType;
            CHECK(d.Stream == i && d.Offset == offset && d.Type == g_types[t] && d.Method == 0 && d.Usage == 5 && d.UsageIndex == e[i][k].Register); offset += g_sizes[t];
        }
        CHECK(at == 15 && !std::memcmp(&in.First[15], end, 8));
        for (int k = 16; k < 24; ++k) CHECK(before < 24 ? !std::memcmp(&in.First[k], zero, 8) : in.First[k].Stream == 0x7777);
        CHECK(old[before < 24 ? 0 : 24].Stream == 0x7777);
    }
    for (unsigned long bad = 8; bad < 14; ++bad) {      // the types without a D3D type
        Element e[2] = { { 1, 2 }, { 2, bad } }; Stream s = { 0, 0, e, e + 2, e + 2 }; Entry old[8]; std::memset(old, 0x77, sizeof old); Input in = { 0, &s, &s + 1, &s + 1, old, old + 8, old + 8 };
        Run(&in); CHECK(in.First == old && in.Last == old);
    }
    Element extra[2] = { { 0, 1 }, { 1, 2 } }; Stream spare[2]; for (int i = 0; i < 2; ++i) { spare[i].Start = extra; spare[i].Finish = spare[i].End = extra + 2; } Entry one[1]; Input none = { 0, spare, spare, spare + 2, one, one, one }; g_fills = 0;
    Run(&none); CHECK(g_fills == 1 && none.First == one && none.Last == one && !std::memcmp(one, end, 8));      // no stream: the routine is asked for 0 entries, the list stays empty, and the end entry is written at its start all the same, as in Fable.exe
    Stream empty = { 0, 0, 0, 0, 0 }; none.Start = &empty; none.Finish = none.End = &empty + 1; Run(&none); CHECK(g_fills == 2 && none.Last - none.First == 1 && !std::memcmp(none.First, end, 8));
    std::printf("00ab3870_TEST PASS\n");
    return 0;
}
