// CIndexBuffer::CIndexBuffer(unsigned long length, unsigned long usage, EIndexBufferFormat format, EIndexBufferPool pool, EPrimitiveType primitive_type) -- this class's vtable (0x0129EF2C), the buffer pointer (+4) and the word at +0x10 cleared, then the Direct3D index buffer created (device slot 27 via the system record @ 0x009A4EC0 -> +0x60 -> +0x58) with the length kept at +8 and the index count at +0xc
// Leaf: ??0CIndexBuffer@@QAE@KKW4EIndexBufferFormat@@W4EIndexBufferPool@@W4EPrimitiveType@@@Z
// NF543 (2026-11-30; item 2, NF542 screen: text definers of the new self, none in the compiled census): the self ??0CIndexBuffer@@QAE@KKJJJ@Z respelled to the Ego_r.pdb / FableWin.pdb spelling
//   ??0CIndexBuffer@@QAE@KKW4EIndexBufferFormat@@W4EIndexBufferPool@@W4EPrimitiveType@@@Z (the three global enums from engine/EIndexBufferFormat.h, EIndexBufferPool.h, EPrimitiveType.h: R489-3;
//   the device slot keeps its long parameters); engine/CIndexBuffer.h declares it so. Old spelling bound by this row only (tracker rec).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC2010, length 96 bytes.
// Shape: `&m_pBuffer` in edi before the vtable store, the length re-read into edi after that push, `mov eax,esi`, `ret 14h`.
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CINDEXBUFFER_PRIMITIVE_TYPE_PASS26
#include "engine/EIndexBufferFormat.h"
#include "engine/EIndexBufferPool.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/CIndexBuffer.h"

struct CIndexBufferDisplayView { unsigned char BeforeDevice[0x58]; IDirect3DDevice9* D3DDevice; };
class CSystemManager { public: unsigned char BeforeDisplay[0x60]; CIndexBufferDisplayView* PDisplayManager; };
CSystemManager* __fastcall GFGetSystemManager();                         // 0x009A4EC0

CIndexBuffer::CIndexBuffer(unsigned long length, unsigned long usage, EIndexBufferFormat format, EIndexBufferPool pool, EPrimitiveType primitiveType)
{
    PAllocatedBuffer = 0;
    PD3DIndexBuffer = 0;
    GFGetSystemManager()->PDisplayManager->D3DDevice->CreateIndexBuffer(length, usage, format, pool, &PD3DIndexBuffer, 0);
    ByteLength = length;
    PrimitiveType = primitiveType;
}
