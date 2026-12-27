// Behaviour test for 0x00A63DB0, CGenericVarRef::ReadFromParserAsBool(parser). It links the row's object.
// The word true or false, in any letters, sets the bool and gives true; anything else leaves it alone and gives false.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ReadBool@12=?ReadFromParserAsBool@CGenericVarRef@@AAE_NAAVCStringParser@@@Z")
#pragma comment(linker, "/alternatename:?ReadNextItem@CStringParser@@QAE_NAAVCParsedItem@@@Z=@ReadNextItem@12")
#pragma comment(linker, "/alternatename:?GetString@CParsedItem@@QBEABVCCharString@@XZ=@ItemString@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@EmptyString@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; long Length; };
struct Item { long Type; long Value; Data* String; };
struct Var { long Type; bool* PBool; };
extern "C" bool __fastcall ReadBool(Var* var, int, void* parser);

static int g_live, g_bad, g_parser, g_reads;
static long g_type;
static bool g_read;
static Data g_word, g_made[2];
extern "C" const char g_nullChar = 0;
extern "C" bool __fastcall ReadNextItem(void* parser, int, Item* item)
{
    if (parser != &g_parser || item->String != 0) g_bad = 1;
    ++g_reads; item->Type = g_type; item->String = g_word.Chars ? &g_word : 0;
    return g_read;
}
extern "C" Data** __fastcall ItemString(Item* item) { return &item->String; }
extern "C" void* __fastcall EmptyString(Data** string) { ++g_live; *string = 0; return string; }
extern "C" void* __fastcall MakeString(Data** string, int, const char* chars, long length)
{
    if (length != -1 || g_live < 1 || g_live > 2) g_bad = 1;
    Data* d = &g_made[g_live++ & 1]; d->Chars = chars; *string = d; return string;
}
extern "C" void __fastcall StringDestructor(Data**) { --g_live; }

static bool Run(const char* word, long type, bool read, bool before, bool result, bool after)
{
    Var v[3];
    std::memset(v, 0xAB, sizeof v);
    bool value[3]; std::memset(value, 0xAB, sizeof value); value[1] = before; v[1].PBool = &value[1];
    g_word.Chars = word; g_type = type; g_read = read; g_live = g_reads = 0;
    bool got = ReadBool(&v[1], 0, &g_parser);
    if (g_bad || g_live != 0 || g_reads != 1 || got != result || value[1] != after) return false;
    if (v[1].PBool != &value[1] || *(unsigned char*)&value[0] != 0xAB || *(unsigned char*)&value[2] != 0xAB) return false;
    std::memset(&v[1].PBool, 0xAB, sizeof v[1].PBool);
    for (int i = 0; i < (int)sizeof v; ++i) if (((unsigned char*)v)[i] != 0xAB) return false;
    return true;
}

int main()
{
    bool ok = true;
    for (int before = 0; before < 2; ++before) {
        bool b = before != 0;
        ok = ok && Run("TRUE", 2, true, b, true, true) && Run("true", 2, true, b, true, true) && Run("True", 2, true, b, true, true);
        ok = ok && Run("FALSE", 2, true, b, true, false) && Run("false", 2, true, b, true, false);
        ok = ok && Run("truer", 2, true, b, false, b) && Run("1", 2, true, b, false, b) && Run("", 2, true, b, false, b) && Run(0, 2, true, b, false, b);
        ok = ok && Run("TRUE", 1, true, b, false, b) && Run("FALSE", 3, true, b, false, b) && Run("TRUE", 0, true, b, false, b) && Run("TRUE", 2, false, b, false, b);
    }
    std::printf(ok ? "00a63db0_TEST PASS\n" : "00a63db0_TEST FAIL\n");
    return ok ? 0 : 1;
}
