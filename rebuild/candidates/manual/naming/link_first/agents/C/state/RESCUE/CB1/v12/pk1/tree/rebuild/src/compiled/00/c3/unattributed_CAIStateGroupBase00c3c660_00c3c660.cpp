// CAIStateGroupBase_00c3c660::CAIStateGroupBase_00c3c660() -- EH-framed constructor: out-of-line base constructor (@ 0x00C3C3B0), own vtable, the member at +0x30 built out of line (@ 0x00C4D850)
// Leaf: ??0CSalBuffer@@QAE@XZ
// Naming (R1, 2026-12-24): the self was ??0CAIStateGroupBase_00c3c660@@QAE@XZ.
// Vendor naming wave V1 (one address, one name): 0x00C3C3B0 ??0CVtable_012b4f74@@QAE@XZ (was ??0CAIStateGroupRoot_00c3c660@@QAE@XZ); 0x00C4D850 ??0CSentinelPair_00c4d850@@QAE@XZ (was ??0CAIStateGroupMember_00c3c660@@QAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3C660, oracle length 74 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; call CBase::CBase ; lea ecx,[esi+30h] ; mov dword ptr [esp+10h],0 ; mov dword ptr [esi],offset vtable ; call CMember::CMember ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// The polymorphic base is constructed out of line on `this` (its destructor is non-trivial: EH
// state 0 once it exists), the derived vtable (0x012B4F84) is stored and the member at +0x30 is
// default-constructed out of line. `this` is kept in the frame for the unwind funclet. The class
// comes from the manifest label; the base and member are descriptive.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalBuffer.h"

CSalBuffer::CSalBuffer()
{
}
