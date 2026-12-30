// Behaviour test for 0x00461660 CPersistContext::TransferMap<float, EObjectAugmentationType>(map&), linked with the row's own object: the check with the empty text first,
// then the reader in the mode "load, binary" (2) and the writer in the mode "save, binary" (3), nothing more in the other modes.
#pragma comment(linker, "/alternatename:@Row@12=??$TransferMap@MW4EObjectAugmentationType@@@CPersistContext@@QAEXAAV?$map@W4EObjectAugmentationType@@MU?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@@Z")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@Crc@12")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteLong@12")
#pragma comment(linker, "/alternatename:?WriteFloat@CDataOutputStream@@QAEXM@Z=@WriteFloat@12")
#pragma comment(linker, "/alternatename:?GFSerialiseMapBinaryIn@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EObjectAugmentationType@@MU?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@@Z=@ReadA@8")
#pragma comment(linker, "/alternatename:?GFSerialiseMapBinaryIn@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EDamageAttribute@@MU?$less@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@@std@@@Z=@ReadD@8")
// Never called here: the rest of what the object names.
#pragma comment(linker, "/alternatename:??1?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@M@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@U?$less@W4EDamageAttribute@@@3@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@@std@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CArmourDef@@UAEKXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Copy@CArmourDef@@UAEXPBVCDefClassBase@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsParentDef@CParentDefClassBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UAEPAVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AddSubDef@CParentDefClassBase@@UAEXABVCCharString@@JJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CParentDefClassBase@@UAEXVCDefString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CParentDefClassBase@@UBE?AVCDefString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCArmourDef@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CArmourDef@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Transfer@CPersistContext@@QAEXAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Transfer@CPersistContext@@QAEXAA_N@Z=_Unexpected")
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
static char g_out[600]; static void* g_base;
static void Add(const char* form, double value) { char b[60]; sprintf(b, form, value); strcat(g_out, b); }
static void Expect(const char* log, int line) { if (strcmp(g_out, log) != 0 && !g_line) { printf("log %s\nnot %s\n", g_out, log); g_line = line; } g_out[0] = 0; }
struct SContext { char Pad[0x18]; long Mode; char Pad1c[8]; void* Load; void* Save; };      // CPersistContext: mode +0x18, load stream +0x24, save stream +0x28
static SContext g_context; static int g_load, g_save;
extern "C" void __fastcall Crc(void* self, int, const char* text) { NEED(self == &g_context && text && !*text); Add("crc ", 0); }         // 0x00404500
extern "C" void __fastcall WriteLong(void* self, int, long value) { NEED(self == &g_save); Add("n%.0f ", value); }                        // 0x00993EB0
extern "C" void __fastcall WriteFloat(void* self, int, float value) { NEED(self == &g_save); Add("f%.2f ", value); }                      // 0x00993EE0
extern "C" void __fastcall ReadA(void* stream, void* map) { NEED(stream == &g_load); Add("inA%.0f ", (char*)map - (char*)g_base); }       // 0x004616D6
extern "C" void __fastcall ReadD(void* stream, void* map) { NEED(stream == &g_load); Add("inD%.0f ", (char*)map - (char*)g_base); }       // 0x0046190A
struct SEntry { bool Black; SEntry* Parent; SEntry* Left; SEntry* Right; long Key; float Value; };
struct SMap { SEntry* Header; unsigned long Count; long Less; };
extern "C" void __fastcall Row(SContext* self, int, SMap* map);
int main()
{
    static SEntry h, a; SMap map = { &h, 1, 0 }; int i; g_base = &map; g_context.Load = &g_load; g_context.Save = &g_save;
    h.Parent = h.Left = h.Right = &a; a.Black = true; a.Parent = &h; a.Key = 6; a.Value = -1.5f;
    g_context.Mode = 2; Row(&g_context, 0, &map); Expect("crc inA0 ", __LINE__);
    g_context.Mode = 3; Row(&g_context, 0, &map); Expect("crc n1 n6 f-1.50 ", __LINE__);
    for (i = 0; i < 5; ++i) if (i != 2 && i != 3) { g_context.Mode = i; Row(&g_context, 0, &map); Expect("crc ", __LINE__); }
    return Done("PASS_00461660");
}
