// Behaviour test for 0x0046656F std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_allocate_and_copy(unsigned int, const CDialogueLayerDef*, const CDialogueLayerDef*), linked with the row object.
// The row is called through its linker name on raw storage; what it calls is a function of the test.
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// CDialogueLayerDef: 16 longs, class table first, the six floats at +0x28. The base part is copied by functions of the test, the floats by the object of the row.
struct SDef { const void* Table; long Base[9]; long Gain[6]; };
struct CEvent { char What; const void* Self; const void* Other; };
static CEvent g_events[32];
static int g_count = 0;
static void Log(char what, const void* self, const void* other) { CEvent e = { what, self, other }; if (g_count < 32) g_events[g_count] = e; ++g_count; }
static bool Is(int i, char what, const void* self, const void* other) { return i < g_count && g_events[i].What == what && g_events[i].Self == self && g_events[i].Other == other; }
extern "C" void* __fastcall CopyBase(SDef* self, void*, const SDef* other) { memcpy(self->Base, other->Base, sizeof self->Base); Log('C', self, other); return self; }
extern "C" void __cdecl Other() { printf("0046656f_TEST FAIL: a function was called that the row does not call\n"); exit(1); }   // what only the class tables name
extern "C" const long Table[];                                                      // ??_7CDialogueLayerDef
static void Fill(SDef* def, int n) { for (int i = 0; i < n; ++i) { def[i].Table = Table; for (int k = 0; k < 15; ++k) def[i].Base[k] = 0x3F800000 + 100 * i + k; } }
static bool Same(const SDef* a, const SDef* b, int n) { for (int i = 0; i < n; ++i) if (a[i].Table != Table || memcmp(a[i].Base, b[i].Base, 60) != 0) return false; return true; }
extern "C" SDef* __fastcall Row(void* self, void*, unsigned int count, const SDef* first, const SDef* last);
#pragma comment(linker, "/alternatename:_Table=??_7CDialogueLayerDef@NSpeechGainManager@@6B@")
#pragma comment(linker, "/alternatename:@Row@20=??$_M_allocate_and_copy@PBVCDialogueLayerDef@NSpeechGainManager@@@?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@IAEPAVCDialogueLayerDef@NSpeechGainManager@@IPBV23@0@Z")
#pragma comment(linker, "/alternatename:??0CDefClassBase@@QAE@ABV0@@Z=@CopyBase@12")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_Other")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_Other")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_Other")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_Other")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_Other")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_Other")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_Other")
#pragma comment(linker, "/alternatename:?UnloadResource@CResource@@UAE_NXZ=_Other")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Other")
#pragma comment(linker, "/alternatename:??1CResource@@UAE@XZ=_Other")
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_Other")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_Other")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CDefClassBase@@UAEXAAVCDataInputStream@@@Z=_Other")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_Other")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_Other")
#pragma comment(linker, "/alternatename:?IsParentDef@CDefClassBase@@UBE_NXZ=_Other")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CDefClassBase@@UAEPAVCSubDefInfo@1@ABVCCharString@@@Z=_Other")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CDefClassBase@@UBEPBVCSubDefInfo@1@ABVCCharString@@@Z=_Other")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CDefClassBase@@UAEXABVCCharString@@@Z=_Other")
#pragma comment(linker, "/alternatename:?AddSubDef@CDefClassBase@@UAEXABVCCharString@@JJ@Z=_Other")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CDefClassBase@@UAEXVCDefString@@@Z=_Other")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CDefClassBase@@UBE?AVCDefString@@XZ=_Other")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_Other")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CDialogueLayerDef@NSpeechGainManager@@UAEKXZ=_Other")
#pragma comment(linker, "/alternatename:?Copy@CDialogueLayerDef@NSpeechGainManager@@UAEXPBVCDefClassBase@@@Z=_Other")
#pragma comment(linker, "/alternatename:?Transfer@CDialogueLayerDef@NSpeechGainManager@@UAEXAAVCPersistContext@@@Z=_Other")

#define CHECK(x) if (!(x)) { printf("0046656f_TEST FAIL: %s\n", #x); return 1; }

int main()
{
    static SDef from[5];
    long vector[3] = { 0x55555555, 0x55555555, 0x55555555 };
    Fill(from, 5);
    SDef* made = Row(vector, 0, 7, from + 1, from + 4);                           // room for seven, three are copied
    CHECK(made != 0 && _msize(made) == 7 * 0x40);
    CHECK(g_count == 3 && Is(0, 'C', made, from + 1) && Is(1, 'C', made + 1, from + 2) && Is(2, 'C', made + 2, from + 3));
    CHECK(Same(made, from + 1, 3));
    CHECK(Row(vector, 0, 0, from, from) == 0 && g_count == 3);                    // nothing asked for: no block
    CHECK(vector[0] == 0x55555555 && vector[1] == 0x55555555 && vector[2] == 0x55555555);
    free(made);
    printf("0046656f_TEST PASS\n");
    return 0;
}
