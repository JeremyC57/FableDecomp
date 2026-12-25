// CVtable_012b4f84::Close() -- when the object is live, the base shutdown runs, then the +0x30 member is released if the master object's +0x1d4 interface exists
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3C720, length 45 bytes.
// Leaf: ?Release@CSalBuffer@@UAEXXZ
// Naming (R1, 2026-12-24): the self was ?Close@CVtable_012b4f84@@UAEXXZ.
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C4D9B0 ?Destroy@CDeviceBuffer_00c3c7a0@@QAEXXZ (was ?Release@CResourceLink_00c4d9b0@@QAEXXZ)
// Retail bytes: push esi ; mov esi,ecx ; mov eax,[esi+2Ch] ; test eax,eax ; je E ; call base Close ; mov eax,[g_pMaster] ; test eax,eax ; je E ;
//               mov ecx,[eax+1D4h] ; test ecx,ecx ; je E ; lea ecx,[esi+30h] ; pop esi ; jmp Release ; E: pop esi ; ret
// Callees: the base class's Close @ 0x00C3C450 (slot 1 of vtable 0x012B4F74: frees the +0x28 block when flag 2 of +0x2c is
// set, notifies the master's +0x1d4 sink, clears +0x2c), the +0x30 member's release @ 0x00C4D9B0 (tail jump). Global: the
// module's master object @ 0x0143BC2C (its +0x1d4 interface pointer, as in the landed CreateMasterObject_00c4d340).
// The manifest label "CScriptDefinitionManager::CleanupAudioAndRender" is propagated: this is slot 1 of vtable 0x012B4F84
// (no-RTTI 0x00C3xxxx module), the override of 0x00C3C450 in the derived class whose destructor 0x00C331A0 calls it before
// the base destructor 0x00C33120; the classes are named by their vtables.
// Shape: the explicit base-class call is direct (qualified), the release is a sibling-call `jmp` with ecx = &member.
#define FABLE_RETAIL_CSALBUFFER_USE_PORT30
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalBuffer.h"
#include "engine/CSalPlatform.h"

void CSalBuffer::Release()
{
    if (m_ffStatus) {
        CSalBufferBase::Release();
        if (g_pSal && g_pSal->IsHwCreated())
            m_OALBuffer.Release();
    }
}
