// Behaviour test for 0x00A64360, CGenericVar::ReadFromParser(parser). It links the row's object.
// The type of the variable picks the reader: 1 SLONG, 2 ULONG, 3 float, 4 bool, 5 string; any other type reads nothing and gives false.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ReadFromParser@12=?ReadFromParser@CGenericVar@@QAE_NAAVCStringParser@@@Z")
#pragma comment(linker, "/alternatename:?ReadFromParserAsSLONG@CGenericVar@@IAE_NAAVCStringParser@@@Z=@ReadSigned@12")
#pragma comment(linker, "/alternatename:?ReadFromParserAsULONG@CGenericVar@@IAE_NAAVCStringParser@@@Z=@ReadUnsigned@12")
#pragma comment(linker, "/alternatename:?ReadFromParserAsFloat@CGenericVar@@IAE_NAAVCStringParser@@@Z=@ReadFloat@12")
#pragma comment(linker, "/alternatename:?ReadFromParserAsBool@CGenericVar@@IAE_NAAVCStringParser@@@Z=@ReadBool@12")
#pragma comment(linker, "/alternatename:?ReadNextItemAsQuotedString@CStringParser@@QAE_NAAVCCharString@@@Z=@ReadQuoted@12")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Var { void* Table; long Type; void* String; long Signed; unsigned long Unsigned; bool Bool; float Float; };
extern "C" bool __fastcall ReadFromParser(Var* var, int, void* parser);

static Var g_var;
static int g_parser, g_reader, g_calls, g_bad;
static bool g_result;
static bool Note(int reader, void* var, void* parser) { if (var != &g_var || parser != &g_parser) g_bad = 1; g_reader = reader; ++g_calls; return g_result; }
extern "C" bool __fastcall ReadSigned(void* var, int, void* parser) { return Note(1, var, parser); }
extern "C" bool __fastcall ReadUnsigned(void* var, int, void* parser) { return Note(2, var, parser); }
extern "C" bool __fastcall ReadFloat(void* var, int, void* parser) { return Note(3, var, parser); }
extern "C" bool __fastcall ReadBool(void* var, int, void* parser) { return Note(4, var, parser); }
extern "C" bool __fastcall ReadQuoted(void* parser, int, void** string) { if (string != &g_var.String) g_bad = 1; return Note(5, &g_var, parser); }

int main()
{
    static const long types[] = { 0, 1, 2, 3, 4, 5, 6, -1, 0x7FFFFFFF };
    for (int i = 0; i < 9; ++i) for (int r = 0; r < 2; ++r) {
        bool known = types[i] >= 1 && types[i] <= 5;
        std::memset(&g_var, 0xAB, sizeof g_var); g_var.Type = types[i]; g_result = r != 0; g_reader = g_calls = 0;
        bool got = ReadFromParser(&g_var, 0, &g_parser);
        if (g_bad || got != (known && g_result) || g_calls != (known ? 1 : 0) || g_reader != (known ? types[i] : 0) || g_var.Type != types[i]) { std::printf("00a64360_TEST FAIL type %ld\n", types[i]); return 1; }
    }
    std::printf("00a64360_TEST PASS\n");
    return 0;
}
