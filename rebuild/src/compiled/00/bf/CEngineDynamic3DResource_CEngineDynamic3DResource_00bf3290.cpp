// Leaf: ??0?$CEngineDynamic3DResource@VCIndexBuffer@@$02@@QAE@XZ
// CEngineDynamic3DResource::CEngineDynamic3DResource() -- base CIndexBuffer(), this vtable, then 1 members zeroed
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF3290, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CIndexBuffer::CIndexBuffer ; mov dword ptr [esi],offset CEngineDynamic3DResource::`vftable' ; mov [esi+0x20],0 ; mov eax,esi ; pop esi ; ret
// Identity: slot 0 of the class table 0x012A81B8, whose type descriptor names CEngineDynamic3DResource<CIndexBuffer, 3>; the constructor's name is in
//   FableWin.pdb. It clears PoolNext at +0x20 behind Key[3]; the twin for CVertexBufferWin32 is 0x00BF3250.
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_BUILD_OWNER_PASS32
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#define FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_FINDNODE_INDEX
#define FABLE_RETAIL_CENGINEVERTEXBUFFERPOOL_INLINES
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_GETBUFFER_OWNER_PASS32
#include "engine/CIndexBuffer.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/EVertexType.h"
#include "engine/CEngineVertexBufferPool.h"

namespace {
void* MakeOne() { return new CEngineDynamic3DResource<CIndexBuffer,3>; }   // Fidelity: scaffolding, not retail: makes the unit write the constructor
}
