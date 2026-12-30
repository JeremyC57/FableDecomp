// Behaviour test for 0x004585A1, the scalar deleting destructor of CArmourDef, linked with the row's own object: the destructor 0x004585BD runs on the object,
// then the object is freed when bit 0 of the flags is set, and the object itself comes back.
#pragma comment(linker, "/alternatename:@Row@12=??_GCArmourDef@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CArmourDef@@UAE@XZ=@Gone@4")
// Never called here: the rest of what the object names.
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteFloat@CDataOutputStream@@QAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GFSerialiseMapBinaryIn@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EObjectAugmentationType@@MU?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GFSerialiseMapBinaryIn@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EDamageAttribute@@MU?$less@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Transfer@CPersistContext@@QAEXAA_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Transfer@CPersistContext@@QAEXAAJ@Z=_Unexpected")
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
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=_Unexpected")
#include <stdio.h>
#include <stdlib.h>
static int g_gone = 0, g_freed = 0, g_line = 0;
static unsigned long g_mem[8];
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
extern "C" void __fastcall Gone(void* self) { ++g_gone; NEED(self == g_mem + 2 && g_freed == 0); }                 // 0x004585BD
void __cdecl operator delete(void* block) { ++g_freed; NEED(block == g_mem + 2 && g_gone == 1); }                    // 0x00BFE9BC
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
int main()
{
    static const unsigned int flags[6] = { 0, 1, 2, 3, 0x100, 0xFFFFFFFF }; int i, k;
    for (i = 0; i < 6; ++i) {
        g_gone = g_freed = 0; for (k = 0; k < 8; ++k) g_mem[k] = 0x5A5A5A5A;
        NEED(Row(g_mem + 2, 0, flags[i]) == g_mem + 2); NEED(g_gone == 1 && g_freed == (int)(flags[i] & 1));
        for (k = 0; k < 8; ++k) NEED(g_mem[k] == 0x5A5A5A5A);
    }
    if (g_line) { printf("FAIL line %d\n", g_line); return 1; }
    printf("AUTO_TINY_004585a1_TEST PASS\n"); return 0;
}
