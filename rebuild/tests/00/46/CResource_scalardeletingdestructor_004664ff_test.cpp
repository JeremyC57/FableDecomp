#include "rebuild_abi.h"
#include <stdio.h>
// NF529 (2026-11-30): the row is now the compiler's ??_GCResource@@UAEPAXI@Z for engine/CResource.h's class (vftable emitted by an
// implicit-copy-constructor harness). The test links the row object and checks the deleting-destructor contract: ~CResource runs (a
// fastcall stub under its PDB name; this in ecx, no stack arguments), operator delete runs only for flag bit 0, and `this` is returned.
// The ??_G is called through a fastcall alias (this in ecx, edx unused, the flags on the stack popped by the callee: the thiscall `ret 4`
// convention). The row's vftable slots and its harness's operator new are never called here: one shared stub resolves them.
static int g_dtor_calls = 0;
static int g_delete_calls = 0;
static void* g_dtor_this = 0;

extern "C" void __fastcall CResource_dtor_stub(void* thisptr) { g_dtor_this = thisptr; ++g_dtor_calls; }
#pragma comment(linker, "/alternatename:??1CResource@@UAE@XZ=@CResource_dtor_stub@4")
extern "C" void unused_slot_stub() { }
#pragma comment(linker, "/alternatename:??_GCIVCountedPointeeBase@@UAEPAXI@Z=_unused_slot_stub")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_unused_slot_stub")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_unused_slot_stub")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_unused_slot_stub")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_unused_slot_stub")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_unused_slot_stub")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_unused_slot_stub")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_unused_slot_stub")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_unused_slot_stub")
#pragma comment(linker, "/alternatename:?UnloadResource@CResource@@UAE_NXZ=_unused_slot_stub")
void* __cdecl operator new(unsigned int size) { static char block[0x100]; (void)size; return block; }
void __cdecl operator delete(void* p) { (void)p; ++g_delete_calls; }

extern "C" void* __fastcall CResource_sdd_alias(void* thisptr, int edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@CResource_sdd_alias@12=??_GCResource@@UAEPAXI@Z")

int main()
{
    void* storage[0x20] = { 0 };
    void* r1 = CResource_sdd_alias(storage, 0, 0);   // flags bit0 clear: dtor runs, no delete
    void* r2 = CResource_sdd_alias(storage, 0, 1);   // flags bit0 set: dtor runs, delete runs
    if (r1 == storage && r2 == storage && g_dtor_calls == 2 && g_dtor_this == storage && g_delete_calls == 1)
        printf("OK_004664ff\n");
    else
        printf("FAIL dtor=%d del=%d\n", g_dtor_calls, g_delete_calls);
    return 0;
}
