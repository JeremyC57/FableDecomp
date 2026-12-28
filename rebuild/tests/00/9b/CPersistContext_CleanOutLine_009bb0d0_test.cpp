// Behaviour test for 0x009BB0D0, CPersistContext::CleanOutLine(long, long). It links the row's object.
// The letters from start up to end of the string to clean become blanks, a line end stays; without a string to clean nothing happens.
// String, parser and context as fable_string.h, engine/CStringParser.h and engine/CPersistContext.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@16=?CleanOutLine@CPersistContext@@IAEXJJ@Z")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_NullLetter")
#pragma comment(linker, "/alternatename:?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z=_Unexpected")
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
extern "C" const char NullLetter = 0;
extern "C" void __fastcall Run(Context*, int, long start, long end);
#define CHECK(x) if (!(x)) { std::printf("009bb0d0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    char text[] = "ab\ncd;ef\ngh"; Data d; d.Letters = text; d.Length = d.Room = 11; d.NoRefs = 1;
    String s; s.PStringData = &d; Context c; std::memset(&c, 0xCD, sizeof c); c.PStringToClean = &s; Context before = c;
    Run(&c, 0, 1, 8); CHECK(!std::strcmp(text, "a \n     \ngh"));
    Run(&c, 0, 0, 0); Run(&c, 0, 5, 5); Run(&c, 0, 10, 3); CHECK(!std::strcmp(text, "a \n     \ngh"));      // nothing to blank
    Run(&c, 0, 10, 11); CHECK(!std::strcmp(text, "a \n     \ng ") && !text[11]);
    CHECK(s.PStringData == &d && d.Letters == text && d.Length == 11 && !std::memcmp(&c, &before, sizeof c));
    s.PStringData = 0; Run(&c, 0, 0, 0);
    c.PStringToClean = 0; Run(&c, 0, 0, 11); CHECK(!std::strcmp(text, "a \n     \ng "));
    std::printf("009bb0d0_TEST PASS\n");
    return 0;
}
