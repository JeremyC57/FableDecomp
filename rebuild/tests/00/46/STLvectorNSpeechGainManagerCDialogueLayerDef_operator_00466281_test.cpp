// Behaviour test for 0x00466281 std::vector<NSpeechGainManager::CDialogueLayerDef>::operator=(const std::vector<CDialogueLayerDef>&), linked with the row object.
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
extern "C" void __cdecl Other() { printf("00466281_TEST FAIL: a function was called that the row does not call\n"); exit(1); }   // what only the class tables name
extern "C" const long Table[];                                                      // ??_7CDialogueLayerDef
static void Fill(SDef* def, int n) { for (int i = 0; i < n; ++i) { def[i].Table = Table; for (int k = 0; k < 15; ++k) def[i].Base[k] = 0x3F800000 + 100 * i + k; } }
static bool Same(const SDef* a, const SDef* b, int n) { for (int i = 0; i < n; ++i) if (a[i].Table != Table || memcmp(a[i].Base, b[i].Base, 60) != 0) return false; return true; }
extern "C" void* __fastcall AssignBase(SDef* self, void*, const SDef* other) { memcpy(self->Base, other->Base, sizeof self->Base); Log('A', self, other); return self; }
extern "C" void __fastcall Unresource(void* self) { Log('D', self, 0); }                   // the end of every destructor
extern "C" void __cdecl free(void* block) { Log('F', block, 0); }                         // writes down only
extern "C" long __fastcall Row(void* self, void*, const void* other);
#pragma comment(linker, "/alternatename:_Table=??_7CDialogueLayerDef@NSpeechGainManager@@6B@")
#pragma comment(linker, "/alternatename:@Row@12=??4?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAEAAV01@ABV01@@Z")
#pragma comment(linker, "/alternatename:??0CDefClassBase@@QAE@ABV0@@Z=@CopyBase@12")
#pragma comment(linker, "/alternatename:??4CDefClassBase@@QAEAAV0@ABV0@@Z=@AssignBase@12")
#pragma comment(linker, "/alternatename:??1CResource@@UAE@XZ=@Unresource@4")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_Other")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_Other")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_Other")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_Other")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_Other")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_Other")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_Other")
#pragma comment(linker, "/alternatename:?UnloadResource@CResource@@UAE_NXZ=_Other")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Other")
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

#define CHECK(x) if (!(x)) { printf("00466281_TEST FAIL: %s\n", #x); return 1; }

int main()
{
    static SDef from[5];
    SDef* a[3] = { 0, 0, 0 }; SDef* b[3] = { from, from + 3, from + 5 };
    int i;
    Fill(from, 5); g_count = 0;                                                   // the runtime frees something before main
    CHECK(Row(a, 0, b) == (long)a);                                               // empty <- 3: a new block
    CHECK(g_count == 3 && Is(0, 'C', a[0], from) && Is(1, 'C', a[0] + 1, from + 1) && Is(2, 'C', a[0] + 2, from + 2));
    CHECK(a[1] == a[0] + 3 && a[2] == a[0] + 3 && _msize(a[0]) == 3 * 0x40 && Same(a[0], from, 3));
    SDef* block = a[0];
    g_count = 0; CHECK(Row(a, 0, a) == (long)a && g_count == 0 && a[0] == block && a[1] == block + 3);     // itself

    for (i = 0; i < 5; ++i) from[i].Gain[2] += 0x1000;
    b[1] = from + 1; g_count = 0;
    CHECK(Row(a, 0, b) == (long)a);                                               // 3 <- 1: one assigned, two destroyed
    CHECK(g_count == 3 && Is(0, 'A', block, from) && Is(1, 'D', block + 1, 0) && Is(2, 'D', block + 2, 0));
    CHECK(a[0] == block && a[1] == block + 1 && a[2] == block + 3 && Same(block, from, 1));

    for (i = 0; i < 5; ++i) from[i].Gain[5] += 0x2000;
    b[1] = from + 3; g_count = 0;
    CHECK(Row(a, 0, b) == (long)a);                                               // 1 <- 3, the block is large enough: one assigned, two built
    CHECK(g_count == 3 && Is(0, 'A', block, from) && Is(1, 'C', block + 1, from + 1) && Is(2, 'C', block + 2, from + 2));
    CHECK(a[0] == block && a[1] == block + 3 && a[2] == block + 3 && Same(block, from, 3));

    b[1] = from + 5; g_count = 0;
    CHECK(Row(a, 0, b) == (long)a);                                               // 3 <- 5: five copied into a new block, then the old three destroyed and freed
    CHECK(g_count == 9 && a[0] != block && a[1] == a[0] + 5 && a[2] == a[0] + 5 && Same(a[0], from, 5));
    for (i = 0; i < 5; ++i) CHECK(Is(i, 'C', a[0] + i, from + i));
    for (i = 0; i < 3; ++i) CHECK(Is(5 + i, 'D', block + i, 0));
    CHECK(Is(8, 'F', block, 0));

    b[1] = from; g_count = 0; block = a[0];
    CHECK(Row(a, 0, b) == (long)a && g_count == 5 && a[0] == block && a[1] == block && a[2] == block + 5);     // 5 <- 0: all destroyed, the block stays
    printf("00466281_TEST PASS\n");
    return 0;
}
