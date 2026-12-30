// Behaviour test for 0x00461695 GFSerialiseMapBinaryOut<float, EObjectAugmentationType>(CDataOutputStream&, const map&), linked with the row's own object: the
// number of entries, then key and value of every entry in the order of the tree.
#pragma comment(linker, "/alternatename:@Row@8=??$GFSerialiseMapBinaryOut@MW4EObjectAugmentationType@@U?$less@W4EObjectAugmentationType@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EObjectAugmentationType@@MU?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@@Z")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteLong@12")
#pragma comment(linker, "/alternatename:?WriteFloat@CDataOutputStream@@QAEXM@Z=@WriteFloat@12")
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
#pragma comment(linker, "/alternatename:?GFSerialiseMapBinaryIn@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EObjectAugmentationType@@MU?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GFSerialiseMapBinaryIn@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EDamageAttribute@@MU?$less@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@@std@@@Z=_Unexpected")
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
struct SEntry { bool Black; SEntry* Parent; SEntry* Left; SEntry* Right; long Key; float Value; };
struct SMap { SEntry* Header; unsigned long Count; long Less; };
static char g_out[400]; static int g_stream;
static void Add(const char* form, double value) { char b[60]; sprintf(b, form, value); strcat(g_out, b); }
extern "C" void __fastcall WriteLong(void* self, int, long value) { NEED(self == &g_stream); Add("%.0f ", value); }       // 0x00993EB0
extern "C" void __fastcall WriteFloat(void* self, int, float value) { NEED(self == &g_stream); Add("%.2f; ", value); }    // 0x00993EE0
extern "C" void __fastcall Row(void* stream, const SMap* map);
static void Set(SEntry& e, SEntry* parent, SEntry* left, SEntry* right, long key, float value) { e.Parent = parent; e.Left = left; e.Right = right; e.Key = key; e.Value = value; }
int main()
{
    static SEntry h, a, b, c, d, e;
    SMap map = { &h, 5, 0 };
    Set(h, &c, &a, &d, -9, -9.0f); Set(c, &h, &a, &d, 7, 2.5f); Set(a, &c, 0, &b, 1, -0.25f); Set(b, &a, 0, &e, 4, 100.0f); Set(e, &b, 0, 0, 5, 8.0f); Set(d, &c, 0, 0, 9, 0.5f); h.Black = false; c.Black = true;
    Row(&g_stream, &map);
    NEED(strcmp(g_out, "5 1 -0.25; 4 100.00; 5 8.00; 7 2.50; 9 0.50; ") == 0);
    g_out[0] = 0; map.Count = 0; h.Parent = 0; h.Left = h.Right = &h;       // the empty tree
    Row(&g_stream, &map);
    NEED(strcmp(g_out, "0 ") == 0);
    return Done("00461695_TEST PASS");
}
