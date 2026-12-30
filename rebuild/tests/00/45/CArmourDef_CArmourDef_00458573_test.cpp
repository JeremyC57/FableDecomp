// Behaviour test for 0x00458573 CArmourDef::CArmourDef(), linked with the row's own object: the base first, then the class table, then three empty maps.
// The members behind the maps are left as they are. Slot 18 of the class table is Transfer, which is called through the table.
#pragma comment(linker, "/alternatename:@Row@4=??0CArmourDef@@QAE@XZ")
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@Crc@12")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteLong@12")
#pragma comment(linker, "/alternatename:?WriteFloat@CDataOutputStream@@QAEXM@Z=@WriteFloat@12")
#pragma comment(linker, "/alternatename:?GFSerialiseMapBinaryIn@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EObjectAugmentationType@@MU?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@@Z=@ReadA@8")
#pragma comment(linker, "/alternatename:?GFSerialiseMapBinaryIn@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EDamageAttribute@@MU?$less@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@@std@@@Z=@ReadD@8")
#pragma comment(linker, "/alternatename:?Transfer@CPersistContext@@QAEXAA_N@Z=@MoveBool@12")
#pragma comment(linker, "/alternatename:?Transfer@CPersistContext@@QAEXAAJ@Z=@MoveLong@12")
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
#pragma comment(linker, "/alternatename:??1CArmourDef@@UAE@XZ=_Unexpected")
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
extern "C" void __fastcall MoveBool(void* self, int, void* value) { NEED(self == &g_context); Add("b%.0f ", (char*)value - (char*)g_base); }   // 0x0043314A
extern "C" void __fastcall MoveLong(void* self, int, void* value) { NEED(self == &g_context); Add("l%.0f ", (char*)value - (char*)g_base); }   // 0x00431102
struct SMap { SNode* Header; unsigned long Count; unsigned char Less; char Pad[3]; };
struct SDef { void*** Table; char Pad4[0x38]; SMap Maps[3]; unsigned char Rest[12]; };      // CArmourDef, 0x6c bytes
static SDef g_def; static void* g_old[1]; static int g_bases;
extern "C" void* __fastcall Base(SDef* self) { ++g_bases; NEED(self == &g_def && self->Maps[0].Count == 0xcdcdcdcd); self->Table = (void***)g_old; return self; }
extern "C" void* __fastcall Row(SDef* self);
typedef void (__fastcall *FTransfer)(void*, int, SContext*);
int main()
{
    int i; memset(&g_def, 0xcd, sizeof(g_def)); NEED(sizeof(SDef) == 0x6c);
    static void* used[64]; for (i = 0; i < 64; ++i) { used[i] = malloc(0x18); memset(used[i], 0xcd, 0x18); } for (i = 0; i < 64; ++i) free(used[i]);   // the header nodes come from used memory
    NEED(Row(&g_def) == &g_def && g_bases == 1 && g_def.Table != (void***)g_old);
    for (i = 0; i < 3; ++i) {
        SNode* h = g_def.Maps[i].Header;
        NEED(h && h != g_def.Maps[(i + 1) % 3].Header && g_def.Maps[i].Count == 0 && !h->Black && h->Parent == 0 && h->Left == h && h->Right == h);
    }
    for (i = 0; i < 12; ++i) NEED(g_def.Rest[i] == 0xcd);
    if (g_line) return Done("");
    g_base = &g_def; g_context.Load = &g_load; g_context.Save = &g_save; g_context.Mode = 2;
    ((FTransfer)((void**)g_def.Table)[18])(&g_def, 0, &g_context); Expect("crc inA60 crc inD72 crc inD84 b96 b97 b98 l100 l104 ", __LINE__);
    return Done("00458573_TEST PASS");
}
