// Behaviour test for 0x009BADD0, CPersistContext::CPersistContext(CStringParser&, ...). It links the row's object.
// The five pointers and use_defaults go into the context, the mode is MODE_LOAD_TEXT and the three other flags are off;
// Binary, the string to save to and the two streams keep what they held.
// String, parser and context as fable_string.h, engine/CStringParser.h and engine/CPersistContext.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@32=??0CPersistContext@@QAE@AAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV2@@Z")
#pragma comment(linker, "/alternatename:?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCStringParser@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CStringParser@@QAEXPBDP6IXABVCCharString@@@Z1J@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?PersistError@CPersistContext@@QBEXABVCStringParser@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadAsString@CStringParser@@QAE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadAsSymbol@CStringParser@@QAE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SkipPastWholeString@CStringParser@@QAE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@PBDP6IXABVCCharString@@@Z1J@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?CheckUnknownSymbols@CPersistContext@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadAsStringUntilPastString@CStringParser@@QAE?AVCCharString@@ABV2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetStringPos@CStringParser@@QAEXK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Data { char* Letters; unsigned long Length, Room; long NoRefs; };
struct String { Data* PStringData; };
typedef void (__fastcall* Callback)(const String&);
struct Parser { void* Vptr; const char* Text; unsigned long BaseLineOffset; String Filename, TempCharString; void** Comments; Callback ErrorCallback; bool InQuotes; char Pad[3]; unsigned long StringPos, Line; };
struct Context { const void* Definitions; const void* Symbols; Parser* PParser; Callback ErrorCallback; String* PStringToClean; bool UseDefaults, UseCRCCheck, SingleTransfer, Finished; int Mode; bool Binary; char Pad[3]; void* Rest[3]; };
static void __fastcall OnContextError(const String&) { Unexpected(); }
static void __fastcall OnParserError(const String&) { Unexpected(); }
extern "C" Context* __fastcall Run(Context*, int, Parser* parser, Callback callback, bool use_defaults, const void* definitions, const void* symbols, String* clean);
static bool Sets(int filler, bool defaults, const void* definitions, const void* symbols, Parser* parser, Callback callback, String* clean)
{
    Context c, want; std::memset(&c, filler, sizeof c); std::memset(&want, filler, sizeof want);
    want.Definitions = definitions; want.Symbols = symbols; want.PParser = parser; want.ErrorCallback = callback; want.PStringToClean = clean;
    want.UseDefaults = defaults; want.UseCRCCheck = want.SingleTransfer = want.Finished = false; want.Mode = 0;
    Context* made = Run(&c, 0, parser, callback, defaults, definitions, symbols, clean);
    return made == &c && sizeof c == 0x2C && !std::memcmp(&c, &want, sizeof c);
}
#define CHECK(x) if (!(x)) { std::printf("009badd0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static int a, b; static Parser parser; static String clean;
    CHECK(Sets(0xCD, true, &a, &b, &parser, OnParserError, &clean));
    CHECK(Sets(0xCD, false, &b, &a, &parser, OnContextError, &clean));
    CHECK(Sets(0xFF, false, 0, 0, &parser, 0, 0) && Sets(0, true, &a, 0, &parser, 0, &clean));
    std::printf("009badd0_TEST PASS\n");
    return 0;
}
