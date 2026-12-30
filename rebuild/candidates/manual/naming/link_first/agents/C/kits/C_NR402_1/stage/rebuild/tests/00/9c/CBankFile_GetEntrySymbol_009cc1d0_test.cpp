// Behaviour test for 0x009CC1D0 CBankFile::GetEntrySymbol(unsigned long) const, linked with the row's own object: a copy of the symbol with that index, or
// "(Unknown)" when the bank has no symbols.
#pragma comment(linker, "/alternatename:@Row@16=?GetEntrySymbol@CBankFile@@QBE?AVCCharString@@K@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@Text@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")
// Never called here: the rest of what the object names.
#pragma comment(linker, "/alternatename:??ACPackedUIntArray@@QBEKK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@K@std@@@2@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?_M_upper_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@K@std@@@2@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindCharPos@CCharString@@QBEJD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsLowerCase@CCharString@@QBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ConvertPathToFilename@CBankFile@@ABE?AVCCharString@@ABV2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SplitPath@CAFile@@SIXABVCCharString@@PAV2@111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unexpected")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
struct SBank { void* Slots; long Size; void** Names; void** NamesEnd; };      // CBankFile: Symbols +0x08
extern "C" { char g_nullChar[2] = { 0, 0 }; }
static const char* g_text; static long g_length; static void* const* g_from; static int g_calls; static void** g_self;
extern "C" void** __fastcall Text(void** self, int, const char* text, long length) { ++g_calls; g_self = self; g_text = text; g_length = length; return self; }   // 0x0099EBF0
extern "C" void** __fastcall Copy(void** self, int, void* const* other) { ++g_calls; g_self = self; g_from = other; return self; }                                  // 0x0099EC30
extern "C" void** __fastcall Row(const SBank* self, int, void** result, unsigned long index);
int main()
{
    static void* names[5]; void* result = 0; SBank bank = { 0, 0, names, names + 5 };
    for (unsigned long i = 0; i < 5; ++i) { g_calls = 0; g_text = 0; g_from = 0; NEED(Row(&bank, 0, &result, i) == &result && g_calls == 1 && g_self == &result && g_from == &names[i] && g_text == 0); }
    bank.NamesEnd = names;                                                  // no symbols
    for (unsigned long k = 0; k < 3; k += 2) { g_calls = 0; g_text = 0; g_from = 0; NEED(Row(&bank, 0, &result, k) == &result && g_calls == 1 && g_self == &result && g_from == 0 && g_text != 0 && strcmp(g_text, "(Unknown)") == 0 && g_length == -1); }
    NEED(bank.Names == names && bank.Slots == 0);
    return Done("009cc1d0_TEST PASS");
}
