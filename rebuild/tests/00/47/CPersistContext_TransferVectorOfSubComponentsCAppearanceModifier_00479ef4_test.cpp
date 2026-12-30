// Behaviour test for 0x00479EF4 CPersistContext::TransferVectorOfSubComponents<CAppearanceModifierScalingDef>, linked with the row's object: with mode 2 at +0x18 it reads the count from the input
// (+0x24), fits the vector with a value made and destroyed on the stack and transfers every element (slot +0x48); otherwise it writes the count to the output (+0x28) and transfers
// every element. The read is done in place when four bytes are left in the piece, by the slow way otherwise.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CAppearanceModifierScalingDef@@UAEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Copy@CAppearanceModifierScalingDef@@UAEXPBVCDefClassBase@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Transfer@CAppearanceModifierScalingDef@@UAEXAAVCPersistContext@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsParentDef@CParentDefClassBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UAEPAVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddSubDef@CParentDefClassBase@@UAEXABVCCharString@@JJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CParentDefClassBase@@UAEXVCDefString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CParentDefClassBase@@UBE?AVCDefString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_input[0x40]; static long g_long; static bool g_split;                                       // the reader: +4 position, +0xc place in the piece, +0x14 bytes left in it
extern "C" void __fastcall ReadSplit(void* stream, int, void* to, long bytes) { Word(stream == g_input && bytes == 4 ? "split read; " : "split read?; "); memcpy(to, &g_long, 4); }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@ReadSplit@16")
enum { SIZE = 72 };
static char g_context[0x40], g_output[8], g_elements[SIZE * 6]; static char* g_vector[3]; static void* g_table[0x18]; static void* g_value;
extern "C" void __fastcall CheckName(void* context, int, const char* name) { Word(context == g_context && !*name ? "check; " : "check?; "); }
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@CheckName@12")
extern "C" void __fastcall WriteCount(void* output, int, long n) { Word(output == g_output ? "write " : "write? "); Number(n); Word("; "); }
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteCount@12")
extern "C" void* __fastcall MakeValue(void* self) { g_value = self; Put(self, 0, (void*)0x5a5a5a5a); Word("make; "); return self; }
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=@MakeValue@4")
extern "C" void __fastcall DestroyValue(void* self) { Word(self == g_value ? "destroy; " : "destroy?; "); }
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=@DestroyValue@4")
extern "C" const void* g_valueTable[];
#pragma comment(linker, "/alternatename:_g_valueTable=??_7CAppearanceModifierScalingDef@@6B@")
extern "C" void __fastcall Fill(char** vector, int, char* at, unsigned int n, const void* value)
{
    Word(vector == g_vector && at == vector[1] && value == g_value && AT(const void*, value, 0) == (const void*)g_valueTable ? "add " : "add? "); Number(n); Word("; ");
    for (; n; --n, vector[1] += SIZE) Put(vector[1], 0, (void*)g_table);
}
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@QAEXPAVCAppearanceModifierScalingDef@@IABV3@@Z=@Fill@20")
extern "C" char* __fastcall Erase(char** vector, int, char* first, char* last) { Word(vector == g_vector && last == vector[1] ? "keep " : "keep? "); Number((first - vector[0]) / SIZE); Word("; "); vector[1] = first; return first; }
#pragma comment(linker, "/alternatename:?erase@?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@QAEPAVCAppearanceModifierScalingDef@@PAV3@0@Z=@Erase@16")
static void __fastcall TransferElement(char* element, int, void* context) { Word(context == g_context ? "element " : "element? "); Number((element - g_elements) % SIZE ? -1 : (element - g_elements) / SIZE); Word("; "); }
extern "C" void __fastcall TransferAll(void* context, int, char** vector);
#pragma comment(linker, "/alternatename:@TransferAll@12=??$TransferVectorOfSubComponents@VCAppearanceModifierScalingDef@@@CPersistContext@@QAEXAAV?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@@Z")

static const char* Run(int mode, int held)
{
    memset(g_context, 0x5a, sizeof g_context); Put(g_context, 0x18, mode); Put(g_context, 0x24, g_input); Put(g_context, 0x28, g_output);
    memset(g_elements, 0x5a, sizeof g_elements); for (int i = 0; i < 6; ++i) Put(g_elements + i * SIZE, 0, (void*)g_table);
    g_vector[0] = g_elements; g_vector[1] = g_elements + held * SIZE; g_vector[2] = g_elements + 6 * SIZE; g_words[0] = 0; Dirty(); TransferAll(g_context, 0, g_vector); return g_words;
}
static void Input(unsigned long position, long left, long count) { memset(g_input, 0x5a, sizeof g_input); Put(g_input, 4, position); Put(g_input, 0xc, &g_long); Put(g_input, 0x14, left); g_long = count; }

int main()
{
    for (int i = 0; i < 0x18; ++i) g_table[i] = (void*)UnusedSlot;
    g_table[0x48 / 4] = (void*)TransferElement;
    CHECK(strcmp(Run(0, 3), "check; write 3; element 0; element 1; element 2; ") == 0);
    CHECK(strcmp(Run(1, 0), "check; write 0; ") == 0);
    CHECK(strcmp(Run(3, 1), "check; write 1; element 0; ") == 0);
    Input(100, 4, 3); CHECK(strcmp(Run(2, 1), "check; make; add 2; destroy; element 0; element 1; element 2; ") == 0);
    CHECK(AT(unsigned long, g_input, 4) == 104 && AT(long*, g_input, 0xc) == &g_long + 1 && AT(long, g_input, 0x14) == 0);
    CHECK(AT(long, g_input, 0) == 0x5a5a5a5a && AT(long, g_input, 8) == 0x5a5a5a5a && AT(long, g_input, 0x10) == 0x5a5a5a5a && AT(long, g_input, 0x18) == 0x5a5a5a5a);
    Input(100, 9, 2); CHECK(strcmp(Run(2, 5), "check; make; keep 2; destroy; element 0; element 1; ") == 0);
    CHECK(AT(unsigned long, g_input, 4) == 104 && AT(long, g_input, 0x14) == 5);
    Input(100, 3, 1); CHECK(strcmp(Run(2, 0), "check; split read; make; add 1; destroy; element 0; ") == 0);
    CHECK(AT(unsigned long, g_input, 4) == 100 && AT(long*, g_input, 0xc) == &g_long && AT(long, g_input, 0x14) == 3);
    Input(100, 4, 0); CHECK(strcmp(Run(2, 2), "check; make; keep 0; destroy; ") == 0);
    Input(0x7ffffffb, 4, 1); CHECK(strcmp(Run(2, 0), "check; make; add 1; destroy; element 0; ") == 0);
    CHECK(AT(unsigned long, g_input, 4) == 0x7fffffff);
    puts("00479ef4_TEST PASS");
    return 0;
}
